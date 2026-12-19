/*
 * Copyright 2026 Mesa Vulkan virtio driver
 * SPDX-License-Identifier: MIT
 */

#ifndef ANDROID_AHB_H
#define ANDROID_AHB_H

#ifdef __ANDROID__

#include <android/hardware_buffer.h>

/* libandroid.so is not reachable from the isolated linker namespace that
 * Android GPU driver loaders create, so linking it directly makes the driver
 * fail to load there.  Resolve the two socket helpers at runtime instead and
 * fail the resource transfer when they are unavailable.
 */
int virgl_ahb_send_to_socket(const AHardwareBuffer *buf, int socket_fd);
int virgl_ahb_recv_from_socket(int socket_fd, AHardwareBuffer **buf);

#endif /* __ANDROID__ */

#endif /* ANDROID_AHB_H */
