p = "vtest/vtest_renderer.c"
s = open(p).read()

old_inc = """#ifdef __ANDROID__
#include <pthread.h>
#include <android/hardware_buffer.h>"""
new_inc = """#ifdef __ANDROID__
#include <pthread.h>
#include <sys/ioctl.h>
#include <linux/dma-buf.h>
#include <android/hardware_buffer.h>

struct vtest_native_handle {
   int version;
   int numFds;
   int numInts;
   int data[];
};
extern const struct vtest_native_handle *
AHardwareBuffer_getNativeHandle(const AHardwareBuffer *buffer);"""
assert old_inc in s
s = s.replace(old_inc, new_inc, 1)

old = """   pthread_mutex_lock(&vtest_ahb_mutex);
   for (int i = 0; i < VTEST_AHB_SLOT_COUNT; i++) {
      if (!vtest_ahb_slots[i].res_id)
         continue;
      AHardwareBuffer_unlock(vtest_ahb_slots[i].ahb, NULL);
      void *ptr = NULL;
      if (AHardwareBuffer_lock(vtest_ahb_slots[i].ahb,
                               AHARDWAREBUFFER_USAGE_CPU_READ_OFTEN |
                                  AHARDWAREBUFFER_USAGE_CPU_WRITE_OFTEN,
                               -1, NULL, &ptr) != 0) {
         virgl_error("ahb: relock failed for res %u\\n",
                     vtest_ahb_slots[i].res_id);
         vtest_ahb_slots[i].ptr = NULL;
         continue;
      }
      if (ptr != vtest_ahb_slots[i].ptr)
         virgl_error("ahb: res %u ptr moved %p -> %p\\n",
                     vtest_ahb_slots[i].res_id, vtest_ahb_slots[i].ptr, ptr);
      vtest_ahb_slots[i].ptr = ptr;
   }
   pthread_mutex_unlock(&vtest_ahb_mutex);"""
new = """   pthread_mutex_lock(&vtest_ahb_mutex);
   for (int i = 0; i < VTEST_AHB_SLOT_COUNT; i++) {
      if (!vtest_ahb_slots[i].res_id)
         continue;

      const struct vtest_native_handle *nh =
         AHardwareBuffer_getNativeHandle(vtest_ahb_slots[i].ahb);
      int fd = (nh && nh->numFds > 0) ? nh->data[0] : -1;
      struct dma_buf_sync sync = { .flags = DMA_BUF_SYNC_END | DMA_BUF_SYNC_RW };
      if (fd >= 0 && ioctl(fd, DMA_BUF_IOCTL_SYNC, &sync) == 0) {
         sync.flags = DMA_BUF_SYNC_START | DMA_BUF_SYNC_RW;
         ioctl(fd, DMA_BUF_IOCTL_SYNC, &sync);
         continue;
      }

      /* Fallback: gralloc unlock/lock performs the same cache maintenance. */
      AHardwareBuffer_unlock(vtest_ahb_slots[i].ahb, NULL);
      void *ptr = NULL;
      if (AHardwareBuffer_lock(vtest_ahb_slots[i].ahb,
                               AHARDWAREBUFFER_USAGE_CPU_READ_OFTEN |
                                  AHARDWAREBUFFER_USAGE_CPU_WRITE_OFTEN,
                               -1, NULL, &ptr) != 0) {
         virgl_error("ahb: relock failed for res %u\\n",
                     vtest_ahb_slots[i].res_id);
         vtest_ahb_slots[i].ptr = NULL;
         continue;
      }
      if (ptr != vtest_ahb_slots[i].ptr)
         virgl_error("ahb: res %u ptr moved %p -> %p\\n",
                     vtest_ahb_slots[i].res_id, vtest_ahb_slots[i].ptr, ptr);
      vtest_ahb_slots[i].ptr = ptr;
   }
   pthread_mutex_unlock(&vtest_ahb_mutex);"""
assert old in s
s = s.replace(old, new, 1)
open(p, "w").write(s)
print("ahb flush ioctl patched")

p = "vtest/vtest_server.c"
s = open(p).read()
old = """   static unsigned cmd_count;
   if ((++cmd_count & 0x3f) == 0)
      VTEST_LOG("dispatch heartbeat: %u cmds, last=%s len=%u", cmd_count,
                cmd->name, header[0]);
   else
      VTEST_LOG("cmd %s len=%u", cmd->name, header[0]);"""
new = """   static int trace_cmds = -1;
   if (trace_cmds < 0)
      trace_cmds = getenv("VTEST_TRACE_CMDS") != NULL;
   if (trace_cmds)
      VTEST_LOG("cmd %s len=%u", cmd->name, header[0]);"""
assert old in s
s = s.replace(old, new, 1)
open(p, "w").write(s)
print("vtest_server logging gated")
