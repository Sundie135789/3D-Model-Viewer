#pragma once
#include <vulkan/vulkan.h>
#include <vector>
class Swapchain{
  public:
    Swapchain(VkDevice device, VkPhysicalDevice physicalDevice, VkSurfaceKHR surface,VkExtent2D framebufferExtent);
    VkSwapchainKHR GetHandle();
    VkSurfaceCapabilitiesKHR GetSurfaceCapabilities();
    VkImage GetImage(size_t imageIndex);
    VkImageView GetImageView(size_t imageIndex);
    VkExtent2D GetExtent();
    void RecreateSwapchain(VkDevice device, VkPhysicalDevice physicalDevice, VkSurfaceKHR surface);
    uint32_t GetImageCount();
    uint32_t AcquireNextImage(VkDevice device, VkSemaphore imageAvailableSemaphore);
    void Destroy(VkDevice device);
  private:
    uint32_t imageCount;
    VkExtent2D swapchainExtent;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkSurfaceCapabilitiesKHR surfaceCapabilities;
    std::vector<VkImageView> swapchainImageViews;
    std::vector<VkImage> swapchainImages;
};
