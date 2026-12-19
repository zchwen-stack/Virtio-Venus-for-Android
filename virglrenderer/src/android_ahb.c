/*
 * Copyright 2026 Mesa Vulkan virtio driver
 * SPDX-License-Identifier: MIT
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#ifdef __ANDROID__

#include <dlfcn.h>

#include "android_ahb.h"
#include "virgl_util.h"

typedef int (*ahb_send_handle_fn)(const AHardwareBuffer *buf, int socket_fd);
typedef int (*ahb_recv_handle_fn)(int socket_fd, AHardwareBuffer **buf);

static void *
ahb_lookup(const char *name)
{
   static void *libandroid;
   static bool tried;

   if (!tried) {
      tried = true;
      /* dlopen() rather than a DT_NEEDED entry: the GPU driver namespace
       * Android builds for replacement drivers does not expose libandroid.so.
       */
      libandroid = dlopen("libnativewindow.so", RTLD_NOW | RTLD_LOCAL);
      if (!libandroid)
         libandroid = dlopen("libandroid.so", RTLD_NOW | RTLD_LOCAL);
   }

   return libandroid ? dlsym(libandroid, name) : NULL;
}

int
virgl_ahb_send_to_socket(const AHardwareBuffer *buf, int socket_fd)
{
   ahb_send_handle_fn fn = (ahb_send_handle_fn)ahb_lookup(
      "AHardwareBuffer_sendHandleToUnixSocket");

   if (!fn)
      return -1;

   return fn(buf, socket_fd);
}

int
virgl_ahb_recv_from_socket(int socket_fd, AHardwareBuffer **buf)
{
   ahb_recv_handle_fn fn = (ahb_recv_handle_fn)ahb_lookup(
      "AHardwareBuffer_recvHandleFromUnixSocket");

   if (!fn)
      return -1;

   return fn(socket_fd, buf);
}

#endif /* __ANDROID__ */
