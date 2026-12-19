p = "src/virtio/vulkan/vn_renderer_vtest.c"
s = open(p).read()

old = '''static VkResult
vtest_bo_create_from_dma_buf(struct vn_renderer *renderer,
                             VkDeviceSize size,
                             int fd,
                             VkMemoryPropertyFlags flags,
                             struct vn_renderer_bo **out_bo)
{
   struct vtest *vtest = (struct vtest *)renderer;
   uint32_t vtest_hdr[VTEST_HDR_SIZE];
   uint32_t vcmd[VCMD_RES_IMPORT_FD_SIZE];

   vtest_hdr[VTEST_CMD_LEN] = VCMD_RES_IMPORT_FD_SIZE;
   vtest_hdr[VTEST_CMD_ID] = VCMD_RESOURCE_IMPORT_FD;
   vcmd[VCMD_RES_IMPORT_FD_SIZE_LO] = (uint32_t)size;
   vcmd[VCMD_RES_IMPORT_FD_SIZE_HI] = (uint32_t)(size >> 32);
;
   mtx_lock(&vtest->sock_mutex);'''
new = '''static _Thread_local uintptr_t vtest_ahb_hint;

void
vn_vtest_set_ahb_hint(void *ahb)
{
   vtest_ahb_hint = (uintptr_t)ahb;
}

static VkResult
vtest_bo_create_from_dma_buf(struct vn_renderer *renderer,
                             VkDeviceSize size,
                             int fd,
                             VkMemoryPropertyFlags flags,
                             struct vn_renderer_bo **out_bo)
{
   struct vtest *vtest = (struct vtest *)renderer;
   uint32_t vtest_hdr[VTEST_HDR_SIZE];
   uint32_t vcmd[VCMD_RES_IMPORT_FD_SIZE];

   vtest_hdr[VTEST_CMD_LEN] = VCMD_RES_IMPORT_FD_SIZE;
   vtest_hdr[VTEST_CMD_ID] = VCMD_RESOURCE_IMPORT_FD;
   vcmd[VCMD_RES_IMPORT_FD_SIZE_LO] = (uint32_t)size;
   vcmd[VCMD_RES_IMPORT_FD_SIZE_HI] = (uint32_t)(size >> 32);
   vcmd[VCMD_RES_IMPORT_FD_AHB_LO] = (uint32_t)vtest_ahb_hint;
   vcmd[VCMD_RES_IMPORT_FD_AHB_HI] = (uint32_t)(vtest_ahb_hint >> 32);

   mtx_lock(&vtest->sock_mutex);'''
assert old in s
s = s.replace(old, new, 1)
open(p, "w").write(s)
print("vn_renderer_vtest.c patched")

p = "src/virtio/vulkan/vn_android.c"
s = open(p).read()

old = '''      } else {
         /* The image was not created with the AHB external handle type, so
          * there is no deferred create info to rebuild it with.  Use the
          * generic path.
          */
         mem_reqs.size = alloc_info->allocationSize;
         mem_reqs.memoryTypeBits = mem_type_bits;
      }'''
new = '''      } else {
         /* The image was not created with the AHB external handle type, so
          * there is no deferred create info to rebuild it with.  Use the
          * image's existing requirements; the app-provided allocationSize
          * may be VK_WHOLE_SIZE here.
          */
         mem_reqs = img->requirements[0].memory.memoryRequirements;
         mem_reqs.memoryTypeBits &= mem_type_bits;
      }'''
assert old in s
s = s.replace(old, new, 1)

old = '''   result =
      vn_device_memory_import_dma_buf(dev, mem, &local_alloc_info, dup_fd);
   if (result != VK_SUCCESS) {'''
new = '''   vn_vtest_set_ahb_hint(mem_vk->ahardware_buffer);
   result =
      vn_device_memory_import_dma_buf(dev, mem, &local_alloc_info, dup_fd);
   vn_vtest_set_ahb_hint(NULL);
   if (result != VK_SUCCESS) {'''
assert old in s
s = s.replace(old, new, 1)

idx = s.index("VkResult\nvn_android_device_import_ahb")
decl = "/* Defined in vn_renderer_vtest.c */\nextern void vn_vtest_set_ahb_hint(void *ahb);\n\n"
s = s[:idx] + decl + s[idx:]
open(p, "w").write(s)
print("vn_android.c patched")
