#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include "../vk_mem_alloc.h"
class Buffer{
  public:
    Buffer(VmaAllocator allocator, std::vector<float> &vertices);
    void Destroy(VmaAllocator allocator);
    VkBuffer GetHandle();
  private:
    VkBuffer buffer = VK_NULL_HANDLE;
    VmaAllocation allocation = VK_NULL_HANDLE;
};
