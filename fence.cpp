#include "headers/fence.hpp"
#include <iostream>
Fence::Fence(VkDevice device){
  VkFenceCreateInfo fenceCreateInfo{
    .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
    .pNext = nullptr,
    .flags = VK_FENCE_CREATE_SIGNALED_BIT
  };
  if(vkCreateFence(device, &fenceCreateInfo, nullptr, &this->fence) == VK_SUCCESS)
    std::cout << "Created Fence\n";
  else
    std::cout << "Could not create Fence\n";
}
VkFence Fence::GetHandle(){
  return this->fence;
}
void Fence::Destroy(VkDevice device){
  if(fence != VK_NULL_HANDLE){
    vkDestroyFence(device, this->fence, nullptr);
    fence = VK_NULL_HANDLE;
    std::cout << "Destroyed Fence\n";
  }
}
