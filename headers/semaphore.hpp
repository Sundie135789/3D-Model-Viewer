#pragma once
#include <vulkan/vulkan.h>
class Semaphore{
  public:
    Semaphore(VkDevice device);
    uint32_t AcquireNextImage(VkDevice device, VkSemaphore imageAvailableSemaphore);
    void Destroy(VkDevice device);
    VkSemaphore GetHandle();
  private:
    VkSemaphore semaphore = VK_NULL_HANDLE;
};
