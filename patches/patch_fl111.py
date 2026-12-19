p = "src/virtio/vulkan/vn_physical_device.c"
s = open(p).read()

old = """   /* Enable features for extensions natively implemented in Venus driver.
    * See vn_physical_device_get_native_extensions.
    */
   feats->deviceMemoryReport = true;
"""
new = """   /* Enable features for extensions natively implemented in Venus driver.
    * See vn_physical_device_get_native_extensions.
    */
   feats->deviceMemoryReport = true;

   /* D3D11 feature level 11_1 requires these; the wrapper does not fake
    * them.  They are stripped again before the host device is created.
    */
   feats->logicOp = true;
   feats->variableMultisampleRate = true;
"""
assert old in s
s = s.replace(old, new, 1)
open(p, "w").write(s)
print("features patched")

p = "src/virtio/vulkan/vn_device.c"
s = open(p).read()
old = """   /* extra_exts and block_exts must not overlap */
   const char *extra_exts[16];
   const char *block_exts[32];
   uint32_t extra_count = 0;
   uint32_t block_count = 0;
"""
new = """   /* extra_exts and block_exts must not overlap */
   const char *extra_exts[16];
   const char *block_exts[32];
   uint32_t extra_count = 0;
   uint32_t block_count = 0;

   /* logicOp and variableMultisampleRate are advertised for D3D11 feature
    * level 11_1 compatibility, but the host driver does not support them.
    */
   VkPhysicalDeviceFeatures2 *fake_feats2 = vk_find_struct(
      (void *)dev_info->pNext, PHYSICAL_DEVICE_FEATURES_2);
   if (fake_feats2) {
      fake_feats2->features.logicOp = VK_FALSE;
      fake_feats2->features.variableMultisampleRate = VK_FALSE;
   }
   if (dev_info->pEnabledFeatures) {
      VkPhysicalDeviceFeatures *fake_feats =
         (VkPhysicalDeviceFeatures *)dev_info->pEnabledFeatures;
      fake_feats->logicOp = VK_FALSE;
      fake_feats->variableMultisampleRate = VK_FALSE;
   }
"""
assert old in s
s = s.replace(old, new, 1)
open(p, "w").write(s)
print("device fixup patched")
