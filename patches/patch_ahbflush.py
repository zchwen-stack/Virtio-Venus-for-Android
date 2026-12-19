p = "vtest/vtest_renderer.c"
s = open(p).read()

old = "int vtest_submit_cmd2(uint32_t length_dw)"
assert old in s
decl = """#ifdef __ANDROID__
void vtest_ahb_flush(void);
#endif

int vtest_submit_cmd2(uint32_t length_dw)"""
s = s.replace(old, decl, 1)

old2 = """   batch_count = submit_cmd2_buf[VCMD_SUBMIT_CMD2_BATCH_COUNT];
   if (length_dw < VCMD_SUBMIT_CMD2_BATCH_RING_IDX(batch_count - 1)) {
      free(submit_cmd2_buf);
      return -EINVAL;
   }
"""
new2 = """   batch_count = submit_cmd2_buf[VCMD_SUBMIT_CMD2_BATCH_COUNT];
   if (length_dw < VCMD_SUBMIT_CMD2_BATCH_RING_IDX(batch_count - 1)) {
      free(submit_cmd2_buf);
      return -EINVAL;
   }

#ifdef __ANDROID__
   /* AHardwareBuffer_lock is held for the lifetime of each host-visible
    * resource; unlock/relock before submitting so gralloc performs the
    * CPU->GPU cache clean (and GPU->CPU invalidate) on the shared AHB.
    */
   vtest_ahb_flush();
#endif
"""
assert old2 in s
s = s.replace(old2, new2, 1)

old3 = """void
vtest_ahb_unregister(uint32_t res_id)
{"""
assert old3 in s
new3 = """void
vtest_ahb_flush(void)
{
   pthread_mutex_lock(&vtest_ahb_mutex);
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
   pthread_mutex_unlock(&vtest_ahb_mutex);
}

void
vtest_ahb_unregister(uint32_t res_id)
{"""
s = s.replace(old3, new3, 1)
open(p, "w").write(s)
print("ahb flush added")
