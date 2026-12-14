#pragma once
#include <vulkan/vulkan.h>

class Pipeline{
  public:
    Pipeline(VkDevice device, VkExtent2D swapchainExtent);
    VkPipeline GetHandle();
    void Destroy(VkDevice device);
  private:
    VkPipeline pipeline = VK_NULL_HANDLE;
    VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
};
