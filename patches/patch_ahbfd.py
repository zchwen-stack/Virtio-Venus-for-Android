p = "vtest/vtest_renderer.c"
s = open(p).read()

old_struct = """struct vtest_ahb_slot {
   uint32_t res_id;
   AHardwareBuffer *ahb;
   void *ptr;
};"""
new_struct = """struct vtest_ahb_slot {
   uint32_t res_id;
   AHardwareBuffer *ahb;
   void *ptr;
   int fd;
};"""
assert old_struct in s
s = s.replace(old_struct, new_struct, 1)

old_find = """void
vtest_ahb_register(uint32_t res_id, void *ahb, void *ptr)
{
   pthread_mutex_lock(&vtest_ahb_mutex);
   for (int i = 0; i < VTEST_AHB_SLOT_COUNT; i++) {
      if (!vtest_ahb_slots[i].res_id) {
         vtest_ahb_slots[i].res_id = res_id;
         vtest_ahb_slots[i].ahb = ahb;
         vtest_ahb_slots[i].ptr = ptr;
         break;
      }
   }
   pthread_mutex_unlock(&vtest_ahb_mutex);
}"""
new_find = """/* Find the dma-buf fd among the native handle's fds: the handle can carry
 * several fds and only one of them answers DMA_BUF_IOCTL_SYNC.
 */
static int
vtest_ahb_find_dmabuf_fd(const AHardwareBuffer *ahb)
{
   const struct vtest_native_handle *nh = AHardwareBuffer_getNativeHandle(ahb);
   if (!nh)
      return -1;

   for (int i = 0; i < nh->numFds && i < 8; i++) {
      const int fd = nh->data[i];
      if (fd < 0)
         continue;
      struct dma_buf_sync sync = {
         .flags = DMA_BUF_SYNC_START | DMA_BUF_SYNC_RW,
      };
      if (ioctl(fd, DMA_BUF_IOCTL_SYNC, &sync) == 0)
         return fd;
   }
   return -1;
}

void
vtest_ahb_register(uint32_t res_id, void *ahb, void *ptr)
{
   const int fd = vtest_ahb_find_dmabuf_fd(ahb);
   if (fd < 0)
      virgl_error("ahb: no dma-buf fd for res %u\\n", res_id);

   pthread_mutex_lock(&vtest_ahb_mutex);
   for (int i = 0; i < VTEST_AHB_SLOT_COUNT; i++) {
      if (!vtest_ahb_slots[i].res_id) {
         vtest_ahb_slots[i].res_id = res_id;
         vtest_ahb_slots[i].ahb = ahb;
         vtest_ahb_slots[i].ptr = ptr;
         vtest_ahb_slots[i].fd = fd;
         break;
      }
   }
   pthread_mutex_unlock(&vtest_ahb_mutex);
}"""
assert old_find in s
s = s.replace(old_find, new_find, 1)

old_flush = """      const struct vtest_native_handle *nh =
         AHardwareBuffer_getNativeHandle(vtest_ahb_slots[i].ahb);
      int fd = (nh && nh->numFds > 0) ? nh->data[0] : -1;
      struct dma_buf_sync sync = { .flags = DMA_BUF_SYNC_END | DMA_BUF_SYNC_RW };
      if (fd >= 0) {
         errno = 0;
         const int rc = ioctl(fd, DMA_BUF_IOCTL_SYNC, &sync);
         if (rc == 0) {
            sync.flags = DMA_BUF_SYNC_START | DMA_BUF_SYNC_RW;
            ioctl(fd, DMA_BUF_IOCTL_SYNC, &sync);
            continue;
         }
         static int logged;
         if (!logged) {
            logged = 1;
            virgl_error(
               "ahb: sync ioctl failed res=%u fd=%d numFds=%d numInts=%d "
               "flags=0x%lx errno=%d (%s)\\n",
               vtest_ahb_slots[i].res_id, fd, nh->numFds, nh->numInts,
               (unsigned long)DMA_BUF_IOCTL_SYNC, errno, strerror(errno));
         }
      } else {
         static int logged_nofd;
         if (!logged_nofd) {
            logged_nofd = 1;
            virgl_error("ahb: no fd for res %u nh=%p\\n",
                        vtest_ahb_slots[i].res_id, (const void *)nh);
         }
      }
"""
new_flush = """      const int fd = vtest_ahb_slots[i].fd;
      if (fd >= 0) {
         struct dma_buf_sync sync = {
            .flags = DMA_BUF_SYNC_END | DMA_BUF_SYNC_RW,
         };
         if (ioctl(fd, DMA_BUF_IOCTL_SYNC, &sync) == 0) {
            sync.flags = DMA_BUF_SYNC_START | DMA_BUF_SYNC_RW;
            ioctl(fd, DMA_BUF_IOCTL_SYNC, &sync);
            continue;
         }
      }
"""
assert old_flush in s
s = s.replace(old_flush, new_flush, 1)
open(p, "w").write(s)
print("ahb dmabuf fd detection patched")
