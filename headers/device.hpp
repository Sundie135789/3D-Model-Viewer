#pragma once

#include "instance.hpp"
#include "../vk_mem_alloc.h"
class Device{
  public:
    Device(VkInstance instance);
    VkDevice GetHandle();
    VkPhysicalDevice GetPhysicalDevice();
    VmaAllocator GetAllocator();
    uint32_t GetQueueFamilyIndex();
    void WaitIdle();
    void Destroy();
  private:
    VkDevice device = VK_NULL_HANDLE;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    uint32_t queueFamilyIndex = 0;
    VmaAllocator allocator;
};
