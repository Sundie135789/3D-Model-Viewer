#pragma once
#include <vulkan/vulkan.h>
class Fence{
  public:
    Fence(VkDevice device);
    VkFence GetHandle();
    
    void Wait();
    void Reset();

    void Destroy(VkDevice device);
  private:
    VkFence fence = VK_NULL_HANDLE;
};
