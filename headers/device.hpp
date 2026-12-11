#pragma once

#include "instance.hpp"
class Device{
  public:
    Device(VkInstance instance);
    VkDevice GetHandle();
    VkPhysicalDevice GetPhysicalDevice();
    void WaitIdle();
    void Destroy();
  private:
    VkDevice device = VK_NULL_HANDLE;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    uint32_t queueFamilyIndex = 0;
};
