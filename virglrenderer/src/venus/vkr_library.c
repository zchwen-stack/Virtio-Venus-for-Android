/*
 * Copyright 2021 Google LLC
 * SPDX-License-Identifier: MIT
 */

#include "vkr_common.h"

#include <dlfcn.h>

#include "vkr_library.h"

void
vkr_library_preload_icd(void)
{
#ifdef ENABLE_VULKAN_PRELOAD
   struct vulkan_library lib = { 0 };

   if (!vkr_library_load(&lib))
      return;

   /* Get vkGetInstanceProcAddr from libvulkan */
   PFN_vkGetInstanceProcAddr get_proc_addr = lib.GetInstanceProcAddr;

   PFN_vkEnumerateInstanceExtensionProperties enumerate_inst_ext_props =
      (PFN_vkEnumerateInstanceExtensionProperties)get_proc_addr(
         VK_NULL_HANDLE, "vkEnumerateInstanceExtensionProperties");
   if (enumerate_inst_ext_props) {
      /* this makes the Vulkan loader loads ICDs */
      uint32_t unused_count;
      enumerate_inst_ext_props(NULL, &unused_count, NULL);
   }

   vkr_library_unload(&lib);
#endif
}

#if defined(ENABLE_VULKAN_DLOAD)

#ifdef __ANDROID__
#include <android/dlext.h>
#include <elf.h>
#include <fcntl.h>
#include <limits.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

/* Minimal hw_module_t / hw_device_t mirroring bionic's hardware/libhardware.h,
 * which the NDK does not ship.  vulkan.mali.so is a HAL module whose only
 * exported entry point is the HMI symbol.
 */
struct hw_module_t;
struct hw_device_t;

struct hw_module_methods_t {
   int (*open)(const struct hw_module_t *module, const char *id,
               struct hw_device_t **device);
};

struct hw_module_t {
   uint32_t tag;
   uint16_t module_api_version;
   uint16_t hal_api_version;
   const char *id;
   const char *name;
   const char *author;
   struct hw_module_methods_t *methods;
   void *dso;
   uint64_t reserved[32 - 7];
};

struct hw_device_t {
   uint32_t tag;
   uint32_t version;
   struct hw_module_t *module;
   uint64_t reserved[12];
   int (*close)(struct hw_device_t *device);
};

#define HMI_SYM "HMI"

typedef struct android_namespace_t *(*PFN_get_exported_namespace)(const char *);

/* Not declared in the NDK headers; the linker exports it at runtime only.
 * RTLD_DEFAULT searches just this private namespace, where the symbol is
 * hidden, so fall back to resolving it through libdl's own handle.
 */
static PFN_get_exported_namespace
lookup_exported_namespace_fn(void)
{
   static PFN_get_exported_namespace fn;
   static bool tried;

   if (!tried) {
      tried = true;
      fn = (PFN_get_exported_namespace)dlsym(RTLD_DEFAULT,
                                             "android_get_exported_namespace");
      if (!fn) {
         void *libdl = dlopen("libdl.so", RTLD_NOW | RTLD_LOCAL);
         if (libdl)
            fn = (PFN_get_exported_namespace)dlsym(
               libdl, "android_get_exported_namespace");
      }
      if (!fn)
         vkr_log("android_get_exported_namespace unavailable");
   }

   return fn;
}

/* The replacement driver is loaded into a private linker namespace that
 * exposes nothing outside its own directory, so a plain dlopen of a
 * /vendor path fails with "is not accessible for the namespace".  Resolve
 * the vendor HAL through the namespace the platform already exported for
 * it, and never fall back to libvulkan.so: that name resolves to this very
 * driver, and loading the platform loader inside this process aborts.
 */
static void *
android_dlopen_vendor_library(const char *path)
{
   static const char *const vendor_namespaces[] = {
      "vndksupport",
      "sphal",
      NULL,
   };

   PFN_get_exported_namespace get_ns = lookup_exported_namespace_fn();
   if (!get_ns)
      return NULL;

   for (int i = 0; vendor_namespaces[i]; i++) {
      struct android_namespace_t *ns = get_ns(vendor_namespaces[i]);
      if (!ns)
         continue;

      android_dlextinfo info = {
         .flags = ANDROID_DLEXT_USE_NAMESPACE,
         .library_namespace = ns,
      };

      void *handle = android_dlopen_ext(path, RTLD_NOW | RTLD_LOCAL, &info);
      if (handle) {
         vkr_log("loaded host driver %s via namespace %s", path,
                 vendor_namespaces[i]);
         return handle;
      }
      vkr_log("android_dlopen_ext %s in namespace %s failed: %s", path,
              vendor_namespaces[i], dlerror());
   }

   return NULL;
}

/* Last route around the namespace search paths: hand the linker an already
 * open descriptor.  The namespace gate applies to resolving a path, not to
 * mapping a file the process is allowed to read.
 */
static void *
android_dlopen_by_fd(const char *path)
{
   int fd = open(path, O_RDONLY | O_CLOEXEC);
   if (fd < 0) {
      vkr_log("open %s failed: %s", path, strerror(errno));
      return NULL;
   }

   android_dlextinfo info = {
      .flags = ANDROID_DLEXT_USE_LIBRARY_FD,
      .library_fd = fd,
   };

   void *handle = android_dlopen_ext(path, RTLD_NOW | RTLD_LOCAL, &info);
   int err = errno;
   close(fd);

   if (handle)
      vkr_log("loaded host driver %s via fd", path);
   else
      vkr_log("android_dlopen_ext fd %s failed: %s", path, strerror(err));

   return handle;
}

/* Copies of the vendor library and its private dependencies, loaded in
 * dependency order, so the linker can satisfy DT_NEEDED by SONAME from the
 * driver's own (namespace-visible) directory.
 */
#define COPY_MAX 32
static void *copied_handles[COPY_MAX];
static int copied_count;

#define COPY_PATH_MAX 64
static char copied_paths[COPY_PATH_MAX][PATH_MAX];
static int copied_path_count;

static void
copy_record_path(const char *path)
{
   if (copied_path_count < COPY_PATH_MAX)
      snprintf(copied_paths[copied_path_count++], PATH_MAX, "%s", path);
}

/* The launcher fingerprints the driver directory around its GPU probe and
 * aborts the launch when the contents change between the probe and the real
 * run.  Everything staged for the host driver is therefore dropped once the
 * mappings exist -- an unlinked mapping keeps working, and the directory is
 * left exactly as the launcher found it.
 */
static void
copy_drop_staged_files(void)
{
   for (int i = 0; i < copied_path_count; i++) {
      if (unlink(copied_paths[i]) != 0)
         vkr_log("unlink %s failed: %s", copied_paths[i], strerror(errno));
   }
   copied_path_count = 0;
}

static const char *copy_search_dirs[] = {
   "/vendor/lib64",
   "/vendor/lib64/egl",
   "/vendor/lib64/egl/mt6893",
   "/vendor/lib64/hw",
   "/vendor/lib64/hw/mt6893",
   "/system/vendor/lib64",
   "/system/vendor/lib64/egl",
   "/system/vendor/lib64/egl/mt6893",
   "/odm/lib64",
   NULL,
};

static const char *
copy_dir_of_self(void)
{
   static char dir[PATH_MAX];
   static bool done;

   if (!done) {
      done = true;
      Dl_info info;
      if (!dladdr((void *)vkr_library_load, &info) || !info.dli_fname) {
         dir[0] = '\0';
         return NULL;
      }
      const char *slash = strrchr(info.dli_fname, '/');
      if (!slash)
         return NULL;
      const size_t len = slash - info.dli_fname;
      if (len >= sizeof(dir))
         return NULL;
      memcpy(dir, info.dli_fname, len);
      dir[len] = '\0';
   }

   return dir[0] ? dir : NULL;
}

static bool
copy_file(const char *src, const char *dst)
{
   struct stat src_st;
   if (stat(src, &src_st) != 0)
      return false;

   /* Always rewrite: a leftover from an earlier run has to be replaced, not
    * reused, because it would keep the launcher's directory fingerprint
    * dirty even after this process exits.
    */
   int in = open(src, O_RDONLY | O_CLOEXEC);
   if (in < 0)
      return false;
   int out = open(dst, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
   if (out < 0) {
      close(in);
      return false;
   }

   char buf[65536];
   ssize_t n;
   bool ok = true;
   while ((n = read(in, buf, sizeof(buf))) > 0) {
      for (ssize_t off = 0; off < n;) {
         const ssize_t w = write(out, buf + off, n - off);
         if (w <= 0) {
            ok = false;
            break;
         }
         off += w;
      }
      if (!ok)
         break;
   }
   if (n < 0)
      ok = false;

   close(in);
   close(out);

   if (!ok)
      remove(dst);

   return ok;
}

/* Locates a versioned or plain SONAME in the vendor directories. */
static bool
find_vendor_library(const char *name, char *out, size_t out_size)
{
   for (int i = 0; copy_search_dirs[i]; i++) {
      const int n = snprintf(out, out_size, "%s/%s", copy_search_dirs[i], name);
      if (n > 0 && (size_t)n < out_size && access(out, R_OK) == 0)
         return true;
   }
   return false;
}

static bool copy_vendor_tree(const char *path, const char *dir, int depth);

/* Loads src's DT_NEEDED entries that are not already resolvable, then hands
 * the copied file to the linker.  Vendor libraries name each other by bare
 * SONAME, so each dependency has to be mapped before its dependent.
 */
static void *
copy_and_load_vendor_library(const char *path, int depth)
{
   const char *dir = copy_dir_of_self();
   if (!dir) {
      vkr_log("copy: cannot determine own directory");
      return NULL;
   }

   if (!copy_vendor_tree(path, dir, depth))
      return NULL;

   char dst[PATH_MAX];
   const char *base = strrchr(path, '/');
   base = base ? base + 1 : path;
   const int len = snprintf(dst, sizeof(dst), "%s/%s", dir, base);
   if (len < 0 || (size_t)len >= sizeof(dst))
      return NULL;

   void *handle = dlopen(dst, RTLD_NOW | RTLD_LOCAL);
   if (handle) {
      vkr_log("loaded host driver %s (copy)", dst);
   } else {
      vkr_log("dlopen copy %s failed: %s", dst, dlerror());
   }

   /* Drop the staged files either way: on failure they are useless leftovers
    * that would still trip the launcher's fingerprint check.
    */
   copy_drop_staged_files();

   return handle;
}

/* Reads the ELF dynamic section to enumerate DT_NEEDED without libelf. */
static bool
copy_vendor_tree(const char *path, const char *dir, int depth)
{
   if (depth > 8) {
      vkr_log("copy: %s nesting too deep", path);
      return false;
   }

   const char *base = strrchr(path, '/');
   base = base ? base + 1 : path;

   char dst[PATH_MAX];
   const int dst_len = snprintf(dst, sizeof(dst), "%s/%s", dir, base);
   if (dst_len < 0 || (size_t)dst_len >= sizeof(dst))
      return false;

   if (!copy_file(path, dst)) {
      vkr_log("copy: %s -> %s failed: %s", path, dst, strerror(errno));
      return false;
   }
   copy_record_path(dst);

   int fd = open(path, O_RDONLY | O_CLOEXEC);
   if (fd < 0)
      return true;

   struct stat st;
   if (fstat(fd, &st) != 0 || st.st_size < (off_t)sizeof(Elf64_Ehdr)) {
      close(fd);
      return true;
   }

   void *map = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
   close(fd);
   if (map == MAP_FAILED)
      return true;

   const Elf64_Ehdr *eh = map;
   const Elf64_Phdr *ph = (const Elf64_Phdr *)((const char *)map + eh->e_phoff);

   const Elf64_Dyn *dyn = NULL;
   for (int i = 0; i < eh->e_phnum; i++) {
      if (ph[i].p_type == PT_DYNAMIC) {
         dyn = (const Elf64_Dyn *)((const char *)map + ph[i].p_offset);
         break;
      }
   }

   /* DT_STRTAB holds a link-time virtual address for PIE images, so it has to
    * be translated through PT_LOAD before it can index the file.
    */
   const char *strtab = NULL;
   size_t strsz = 0;
   if (dyn) {
      Elf64_Addr strtab_va = 0;
      for (const Elf64_Dyn *d = dyn; d->d_tag != DT_NULL; d++) {
         if (d->d_tag == DT_STRTAB)
            strtab_va = d->d_un.d_ptr;
         else if (d->d_tag == DT_STRSZ)
            strsz = d->d_un.d_val;
      }

      if (strtab_va) {
         for (int i = 0; i < eh->e_phnum; i++) {
            if (ph[i].p_type != PT_LOAD)
               continue;
            if (strtab_va >= ph[i].p_vaddr &&
                strtab_va < ph[i].p_vaddr + ph[i].p_filesz) {
               const size_t off = ph[i].p_offset + (strtab_va - ph[i].p_vaddr);
               if (off < (size_t)st.st_size) {
                  strtab = (const char *)map + off;
                  if (!strsz || off + strsz > (size_t)st.st_size)
                     strsz = (size_t)st.st_size - off;
               }
               break;
            }
         }
      }
   }

   if (dyn && strtab) {
      for (const Elf64_Dyn *d = dyn; d->d_tag != DT_NULL; d++) {
         if (d->d_tag != DT_NEEDED)
            continue;
         const size_t off = d->d_un.d_val;
         if (off >= strsz)
            continue;
         const char *name = strtab + off;

         /* Already mapped by the platform? Then the linker will find it. */
         void *existing = dlopen(name, RTLD_NOW | RTLD_NOLOAD);
         if (existing) {
            dlclose(existing);
            continue;
         }

         char dep_path[PATH_MAX];
         if (!find_vendor_library(name, dep_path, sizeof(dep_path))) {
            vkr_log("copy: dependency %s of %s not found", name, base);
            continue;
         }

         if (!copy_vendor_tree(dep_path, dir, depth + 1)) {
            vkr_log("copy: failed to stage dependency %s", dep_path);
            continue;
         }

         if (copied_count >= COPY_MAX)
            continue;

         char dep_dst[PATH_MAX];
         snprintf(dep_dst, sizeof(dep_dst), "%s/%s", dir, name);
         void *h = dlopen(dep_dst, RTLD_NOW | RTLD_LOCAL);
         if (h) {
            copied_handles[copied_count++] = h;
            vkr_log("staged dependency %s", name);
         } else {
            vkr_log("staging %s failed: %s", name, dlerror());
         }
      }
   }

   munmap(map, st.st_size);
   return true;
}

static void *
android_dlopen_copied(const char *path)
{
   return copy_and_load_vendor_library(path, 0);
}
#endif

/* vulkan.mali.so is an Android HAL module, not an ICD: its only exported
 * entry point is hw_module_t HMI, and the Vulkan dispatch table arrives
 * through hwvulkan_device_t after calling hw_module_methods_t::open.  The
 * structure below mirrors AOSP's hwvulkan.h exactly -- there is no
 * api_version field, so GetInstanceProcAddr sits right after hw_device_t.
 */
struct hwvulkan_device_t {
   struct hw_device_t common;
   PFN_vkEnumerateInstanceExtensionProperties
      EnumerateInstanceExtensionProperties;
   PFN_vkCreateInstance CreateInstance;
   PFN_vkGetInstanceProcAddr GetInstanceProcAddr;
};

#define HWVULKAN_HARDWARE_MODULE_ID "vulkan"

/* open() takes the device name, not the module id; hwvulkan exposes exactly
 * one device and rejects every other id with ENOENT.
 */
#define HWVULKAN_DEVICE_0 "vk0"
static PFN_vkGetInstanceProcAddr
vkr_dlsym_instance_proc_addr(void *handle)
{
   PFN_vkGetInstanceProcAddr fn =
      (PFN_vkGetInstanceProcAddr)dlsym(handle, "vkGetInstanceProcAddr");
   if (fn)
      return fn;

   dlerror();
   fn = (PFN_vkGetInstanceProcAddr)dlsym(handle, "vk_icdGetInstanceProcAddr");
   if (fn) {
      vkr_log("using vk_icdGetInstanceProcAddr");
      return fn;
   }

   dlerror();
   struct hw_module_t *module = dlsym(handle, HMI_SYM);
   if (!module || !module->methods || !module->methods->open) {
      vkr_log("no HAL module info in %p", handle);
      return NULL;
   }

   static const char *const device_ids[] = { HWVULKAN_DEVICE_0, NULL };
   struct hw_device_t *device = NULL;
   int err = -1;
   for (int i = 0; device_ids[i]; i++) {
      err = module->methods->open(module, device_ids[i], &device);
      if (err == 0 && device)
         break;
      vkr_log("HMI open(id=%s) failed: %d", device_ids[i], err);
   }

   if (err != 0 || !device) {
      vkr_log("HMI open failed: %d", err);
      return NULL;
   }

   fn = ((struct hwvulkan_device_t *)device)->GetInstanceProcAddr;
   if (fn)
      vkr_log("using hwvulkan HAL device");
   else
      vkr_log("HAL device has no GetInstanceProcAddr");

   return fn;
}

bool
vkr_library_load(struct vulkan_library *lib)
{
   if (lib->handle)
      return true;

#ifdef __APPLE__
   lib->handle = dlopen("libvulkan.dylib", RTLD_NOW | RTLD_LOCAL);
   if (lib->handle == NULL)
      lib->handle = dlopen("libvulkan.1.dylib", RTLD_NOW | RTLD_LOCAL);
   if (lib->handle == NULL)
      lib->handle = dlopen("libMoltenVK.dylib", RTLD_NOW | RTLD_LOCAL);
#else
   /* Prefer the stock Mali Vulkan HAL directly.  Loading "libvulkan.so"
    * would resolve to the replacement driver in this process once
    * adrenotools has swapped the driver path in, which would make the
    * server render through itself.
    */
   static const char *const host_drivers[] = {
      "/vendor/lib64/hw/mt6893/vulkan.mali.so",
      "/vendor/lib64/hw/vulkan.mali.so",
      "/system/vendor/lib64/hw/vulkan.mali.so",
      "/vendor/lib64/egl/mt6893/libGLES_mali.so",
      "/vendor/lib64/egl/libGLES_mali.so",
      "/system/vendor/lib64/egl/libGLES_mali.so",
      NULL,
   };
   for (int i = 0; host_drivers[i]; i++) {
#ifdef __ANDROID__
      lib->handle = android_dlopen_vendor_library(host_drivers[i]);
      if (!lib->handle)
         lib->handle = android_dlopen_by_fd(host_drivers[i]);
      if (!lib->handle)
         lib->handle = android_dlopen_copied(host_drivers[i]);
#else
      lib->handle = dlopen(host_drivers[i], RTLD_NOW | RTLD_LOCAL);
#endif
      if (lib->handle) {
         lib->GetInstanceProcAddr = vkr_dlsym_instance_proc_addr(lib->handle);
         if (lib->GetInstanceProcAddr) {
            vkr_log("opened host driver %s", host_drivers[i]);
            break;
         }
         vkr_log("%s has no Vulkan entry point", host_drivers[i]);
         dlclose(lib->handle);
         lib->handle = NULL;
      }
      vkr_log("could not open host driver %s", host_drivers[i]);
   }

   /* If the game already has the Mali HAL mapped, the handle is reachable
    * by its SONAME from this namespace.  This is the only route left when
    * the linker refuses to hand out a vendor namespace to this process.
    */
   if (lib->handle == NULL) {
      static const char *const loaded_names[] = {
         "vulkan.mali.so",
         "libGLES_mali.so",
         NULL,
      };
      for (int i = 0; loaded_names[i]; i++) {
         void *handle = dlopen(loaded_names[i], RTLD_NOW | RTLD_LOCAL);
         if (!handle)
            continue;

         lib->GetInstanceProcAddr = vkr_dlsym_instance_proc_addr(handle);
         if (lib->GetInstanceProcAddr) {
            lib->handle = handle;
            vkr_log("reused already-loaded %s", loaded_names[i]);
            break;
         }

         dlclose(handle);
      }
   }

   /* libvulkan.so is deliberately not a fallback: in this process it names
    * the replacement driver, so resolving it again would either recurse
    * into the Venus client or load the platform loader behind its back.
    */
#endif
   if (lib->handle == NULL) {
      vkr_log("no host Vulkan driver available");
      return false;
   }

   return true;

fail:
   dlclose(lib->handle);
   lib->handle = NULL;
   return false;
}

void
vkr_library_unload(struct vulkan_library *lib)
{
   if (lib->handle) {
      dlclose(lib->handle);
      lib->GetInstanceProcAddr = NULL;
      lib->handle = NULL;
   }
}

#endif /* ENABLE_VULKAN_DLOAD */

bool
vkr_library_has_portability_enumeration(
   PFN_vkEnumerateInstanceExtensionProperties enum_inst_ext_props)
{
   uint32_t property_count = 0;
   VkExtensionProperties *properties;
   bool has_portability_enumeration = false;

   VkResult ret = enum_inst_ext_props(NULL, &property_count, NULL);
   if (ret != VK_SUCCESS)
      return false;

   properties = calloc(property_count, sizeof(*properties));
   if (!properties)
      return false;

   ret = enum_inst_ext_props(NULL, &property_count, properties);
   if (ret != VK_SUCCESS) {
      free(properties);
      return false;
   }

   for (uint32_t i = 0; i < property_count; i++) {
      if (!strcmp(properties[i].extensionName,
                  VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME)) {
         has_portability_enumeration = true;
         break;
      }
   }
   free(properties);
   return has_portability_enumeration;
}
