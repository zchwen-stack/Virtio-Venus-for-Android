p = "src/virtio/vulkan/vn_android.c"
s = open(p).read()

add = '''

VKAPI_ATTR VkResult VKAPI_CALL
vn_GetSwapchainGrallocUsageANDROID(VkDevice device, VkFormat format,
                                   VkImageUsageFlags imageUsage,
                                   int *grallocUsage)
{
   VkResult result = vk_common_GetSwapchainGrallocUsageANDROID(
      device, format, imageUsage, grallocUsage);
   VN_VTEST_LOG("vn_GetSwapchainGrallocUsageANDROID -> 0x%x", result);
   return result;
}

VKAPI_ATTR VkResult VKAPI_CALL
vn_GetSwapchainGrallocUsage2ANDROID(
   VkDevice device, VkFormat format, VkImageUsageFlags imageUsage,
   VkSwapchainImageUsageFlagsANDROID swapchainImageUsage,
   uint64_t *grallocConsumerUsage, uint64_t *grallocProducerUsage)
{
   VkResult result = vk_common_GetSwapchainGrallocUsage2ANDROID(
      device, format, imageUsage, swapchainImageUsage, grallocConsumerUsage,
      grallocProducerUsage);
   VN_VTEST_LOG("vn_GetSwapchainGrallocUsage2ANDROID -> 0x%x", result);
   return result;
}

VKAPI_ATTR VkResult VKAPI_CALL
vn_AcquireImageANDROID(VkDevice device, VkImage image, int nativeFenceFd,
                       VkSemaphore semaphore, VkFence fence)
{
   VkResult result = vk_common_AcquireImageANDROID(device, image, nativeFenceFd,
                                                   semaphore, fence);
   VN_VTEST_LOG("vn_AcquireImageANDROID -> 0x%x", result);
   return result;
}

VKAPI_ATTR VkResult VKAPI_CALL
vn_QueueSignalReleaseImageANDROID(VkQueue queue, uint32_t waitSemaphoreCount,
                                  const VkSemaphore *pWaitSemaphores,
                                  VkImage image, int *pNativeFenceFd)
{
   VkResult result = vk_common_QueueSignalReleaseImageANDROID(
      queue, waitSemaphoreCount, pWaitSemaphores, image, pNativeFenceFd);
   VN_VTEST_LOG("vn_QueueSignalReleaseImageANDROID -> 0x%x", result);
   return result;
}
'''

if "vn_GetSwapchainGrallocUsageANDROID" not in s:
    s = s.rstrip() + add
    open(p, "w").write(s)
    print("anb entrypoints added")
else:
    print("already added")
