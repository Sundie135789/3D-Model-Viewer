#include "headers/commandbuffer.hpp"
#include <iostream>
CommandBuffer::CommandBuffer(VkDevice device, VkCommandPool commandPool){
  VkCommandBufferAllocateInfo allocateInfo = {
    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
    .pNext = nullptr,
    .commandPool = commandPool,
    .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
    .commandBufferCount = 1
  };
  if(vkAllocateCommandBuffers(device, &allocateInfo, &this->commandBuffer) == VK_SUCCESS)
    std::cout << "Allocated Command Buffer\n";
  else
    std::cout << "Could not Allocate Command Buffer\n";
}
VkCommandBuffer CommandBuffer::GetHandle(){
  return this->commandBuffer;
}
