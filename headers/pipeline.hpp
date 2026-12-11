#pragma once
#include <vulkan/vulkan.h>

class Pipeline{
  public:
    Pipeline(VkDevice device, VkSurfaceCapabilitiesKHR surfaceCapabilities);
    VkPipeline GetHandle();
    void Destroy(VkDevice device);
  private:
    VkPipeline pipeline = VK_NULL_HANDLE;
    VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
};
