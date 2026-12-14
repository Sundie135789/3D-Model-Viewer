#include "headers/swapchain.hpp"
#include "headers/window.hpp"
#include <vector>
#include <iostream>
Swapchain::Swapchain(VkDevice device, VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VkExtent2D framebufferExtent){
  vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface, &surfaceCapabilities);
  swapchainExtent = framebufferExtent;
  VkSwapchainCreateInfoKHR swapchainCreateInfo{
    .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
      .pNext = nullptr,
      .flags = 0,
      .surface = surface,
      .minImageCount = surfaceCapabilities.minImageCount + 1,
      .imageFormat = VK_FORMAT_B8G8R8A8_SRGB,
      .imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,
      .imageExtent = swapchainExtent,
      .imageArrayLayers = (uint32_t)1,
      .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
      .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
      .queueFamilyIndexCount = 0,
      .pQueueFamilyIndices = nullptr,
      .preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
      .compositeAlpha =VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
      .presentMode = VK_PRESENT_MODE_FIFO_KHR,
      .clipped = VK_TRUE,
      .oldSwapchain = VK_NULL_HANDLE
  };
  if(vkCreateSwapchainKHR(device, &swapchainCreateInfo, nullptr, &this->swapchain) == VK_SUCCESS)
    std::cout << "Created Swapchain\n";
  else
    std::cout << "Could not create Swapchain\n";
  uint32_t imageCount = 0;
  vkGetSwapchainImagesKHR(device, swapchain, &imageCount, nullptr);
  swapchainImages.resize(imageCount);
  vkGetSwapchainImagesKHR(device, swapchain, &imageCount, swapchainImages.data());
  //std::cout << "After Creating Swapchain images, no. of images: " << swapchainImage.size() << "\n";
  swapchainImageViews.resize(imageCount);
  for(size_t i=0;i<imageCount;i++){
    VkImage image = swapchainImages[i];
    VkImageViewCreateInfo imageViewCreateInfo{
      .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
      .image = image,
      .viewType = VK_IMAGE_VIEW_TYPE_2D,
      .format = VK_FORMAT_B8G8R8A8_SRGB,
      .components = {
        VK_COMPONENT_SWIZZLE_IDENTITY,
        VK_COMPONENT_SWIZZLE_IDENTITY,
        VK_COMPONENT_SWIZZLE_IDENTITY
      },
      .subresourceRange = {
        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .baseMipLevel = 0,
        .levelCount = 1,
        .baseArrayLayer = 0,
        .layerCount = 1
      }
    };
    if(vkCreateImageView(device, &imageViewCreateInfo, nullptr, &swapchainImageViews[i])==VK_SUCCESS)
      std::cout << "Created Image View: " << i << "\n";
    else
      std::cout << "Could not create Image View " << i << "\n";
  }
  // created imageviews
}
uint32_t Swapchain::AcquireNextImage(VkDevice device, VkSemaphore imageAvailableSemaphore){
  if(swapchain != VK_NULL_HANDLE && device != VK_NULL_HANDLE){
    uint32_t imageIndex;
    vkAcquireNextImageKHR(device, this->swapchain, UINT64_MAX, imageAvailableSemaphore, VK_NULL_HANDLE, &imageIndex);
    return imageIndex;
  }
  return -1;
}
VkSwapchainKHR Swapchain::GetHandle(){
  return this->swapchain;
}
VkSurfaceCapabilitiesKHR Swapchain::GetSurfaceCapabilities(){
  return this->surfaceCapabilities;
}
VkImage Swapchain::GetImage(size_t imageIndex){
  if(imageIndex < swapchainImages.size())
    return swapchainImages[imageIndex];
  return VK_NULL_HANDLE;
}
VkImageView Swapchain::GetImageView(size_t imageIndex){
  if(imageIndex < swapchainImageViews.size())
    return swapchainImageViews[imageIndex];
  return VK_NULL_HANDLE;
}
uint32_t Swapchain::GetImageCount(){
  return this->swapchainImages.size();
}
VkExtent2D Swapchain::GetExtent(){
  return this->swapchainExtent;
}
void Swapchain::Destroy(VkDevice device){
  for(size_t i=0;i<swapchainImageViews.size();i++){
    if(swapchainImageViews[i] != VK_NULL_HANDLE){
      vkDestroyImageView(device, swapchainImageViews[i], nullptr);
      swapchainImageViews[i] = VK_NULL_HANDLE;
      std::cout << "Destroyed Image View: " << i << "\n";
    }
  }
  if(swapchain != VK_NULL_HANDLE){
    vkDeviceWaitIdle(device);
    vkDestroySwapchainKHR(device, swapchain, nullptr);
    swapchain = VK_NULL_HANDLE;
    std::cout << "Destroyed Swapchain\n";
  }
}
