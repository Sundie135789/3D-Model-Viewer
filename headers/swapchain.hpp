#pragma once
#include <vulkan/vulkan.h>
#include <vector>
class Swapchain{
  public:
    Swapchain(VkDevice device, VkPhysicalDevice physicalDevice, VkSurfaceKHR surface);
    VkSwapchainKHR GetHandle();
    VkSurfaceCapabilitiesKHR GetSurfaceCapabilities();
    VkImage GetImage(size_t imageIndex);
    void AcquireNextImage(VkDevice device, VkSemaphore imageAvailableSemaphore);
    void Destroy(VkDevice device);
  private:
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkSurfaceCapabilitiesKHR surfaceCapabilities;
    std::vector<VkImageView> swapchainImageViews;
    std::vector<VkImage> swapchainImages;
};
