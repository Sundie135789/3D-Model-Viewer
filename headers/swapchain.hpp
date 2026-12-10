#pragma once
#include <vulkan/vulkan.h>
#include <vector>
class Swapchain{
  public:
    Swapchain(VkDevice device, VkPhysicalDevice physicalDevice, VkSurfaceKHR surface);
    VkSwapchainKHR GetHandle();
    void Destroy(VkDevice device);
  private:
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    std::vector<VkImageView> swapchainImageViews;
};
