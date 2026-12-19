p = "vtest/vtest_renderer.c"
s = open(p).read()

old = """      const struct vtest_native_handle *nh =
         AHardwareBuffer_getNativeHandle(vtest_ahb_slots[i].ahb);
      int fd = (nh && nh->numFds > 0) ? nh->data[0] : -1;
      struct dma_buf_sync sync = { .flags = DMA_BUF_SYNC_END | DMA_BUF_SYNC_RW };
      if (fd >= 0 && ioctl(fd, DMA_BUF_IOCTL_SYNC, &sync) == 0) {
         sync.flags = DMA_BUF_SYNC_START | DMA_BUF_SYNC_RW;
         ioctl(fd, DMA_BUF_IOCTL_SYNC, &sync);
         continue;
      }
"""
new = """      const struct vtest_native_handle *nh =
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
assert old in s
s = s.replace(old, new, 1)
open(p, "w").write(s)
print("ack flush diagnostics added")
