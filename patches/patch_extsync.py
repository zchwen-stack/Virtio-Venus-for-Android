p = "src/virtio/vulkan/vn_renderer_vtest.c"
s = open(p).read()
old = "   info->has_external_sync = false;"
new = "   info->has_external_sync = true;"
assert old in s
s = s.replace(old, new, 1)
open(p, "w").write(s)
print("has_external_sync = true")

p = "src/virtio/vulkan/vn_physical_device.c"
s = open(p).read()
old = """#ifdef VK_USE_PLATFORM_ANDROID_KHR
   if (physical_dev->external_memory.renderer_handle_type &&
       renderer_exts->EXT_image_drm_format_modifier &&
       renderer_exts->EXT_queue_family_foreign) {
      exts->ANDROID_external_memory_android_hardware_buffer = true;
      exts->ANDROID_native_buffer = true;
   }
#else  /* VK_USE_PLATFORM_ANDROID_KHR */
   if (physical_dev->external_memory.renderer_handle_type) {
#if !DETECT_OS_WINDOWS
      exts->KHR_external_memory_fd = true;
      exts->EXT_external_memory_dma_buf = true;
#endif /* !DETECT_OS_WINDOWS */
   }
#endif /* VK_USE_PLATFORM_ANDROID_KHR */"""
new = """#ifdef VK_USE_PLATFORM_ANDROID_KHR
   if (physical_dev->external_memory.renderer_handle_type &&
       renderer_exts->EXT_image_drm_format_modifier &&
       renderer_exts->EXT_queue_family_foreign) {
      exts->ANDROID_external_memory_android_hardware_buffer = true;
      exts->ANDROID_native_buffer = true;
   }
#endif /* VK_USE_PLATFORM_ANDROID_KHR */
   if (physical_dev->external_memory.renderer_handle_type) {
#if !DETECT_OS_WINDOWS
      exts->KHR_external_memory_fd = true;
      exts->EXT_external_memory_dma_buf = true;
#endif /* !DETECT_OS_WINDOWS */
   }"""
assert old in s
s = s.replace(old, new, 1)
open(p, "w").write(s)
print("external memory fd extensions enabled")
