#include "headers/semaphore.hpp"
#include <iostream>
Semaphore::Semaphore(VkDevice device){
  VkSemaphoreCreateInfo createInfo{
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0
  };
  if(vkCreateSemaphore(device, &createInfo, nullptr, &this->semaphore) == VK_SUCCESS)
    std::cout << "Created Semaphore\n";
  else
    std::cout << "Could not create Semaphore\n";
}
void Semaphore::Destroy(VkDevice device){
  if(semaphore != VK_NULL_HANDLE){
    vkDestroySemaphore(device, semaphore, nullptr);
    semaphore = VK_NULL_HANDLE;
    std::cout << "Destroyed Semaphore\n";
  }
}
VkSemaphore Semaphore::GetHandle(){
  return this->semaphore;
}
