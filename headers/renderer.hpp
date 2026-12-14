#pragma once
#include <vulkan/vulkan.h>
class Renderer{
  public :
    static void BeginRendering(VkCommandBuffer commandBuffer, VkExtent2D swapchainExtent, VkImageView imageView);
    static void EndRendering(VkCommandBuffer commandBuffer);
};
