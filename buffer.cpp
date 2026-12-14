#include <iostream>
#include <vector>
#include <cstring>
#include "headers/buffer.hpp"
Buffer::Buffer(VmaAllocator allocator){
  std::vector<float> vertices = {
    -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f
  };
  VkBufferCreateInfo bufferInfo = {
    .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
    .size = vertices.size() * sizeof(float),
    .usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
  };
  VmaAllocationCreateInfo allocCreateInfo = {
    .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | 
      VMA_ALLOCATION_CREATE_MAPPED_BIT,
    .usage = VMA_MEMORY_USAGE_AUTO
  };
  VmaAllocationInfo allocInfo{};
  vmaCreateBuffer(allocator, &bufferInfo, &allocCreateInfo, &buffer, &allocation, &allocInfo);
  std::memcpy(allocInfo.pMappedData, vertices.data(), bufferInfo.size);
  std::cout << "Created Vertex Buffer\n";
}
VkBuffer Buffer::GetHandle(){
  return this->buffer;
}
void Buffer::Destroy(VmaAllocator allocator){
  if(buffer != VK_NULL_HANDLE){
    vmaDestroyBuffer(allocator, buffer, allocation);
    std::cout << "Destroyed Vertex Buffer\n";
  }
}

