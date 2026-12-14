#pragma once
#include <vulkan/vulkan.h>
class Renderer{
  public :
    static void BeginRendering(VkCommandBuffer commandBuffer, VkExtent2D swapchainExtent, VkImageView imageView);
    static void DrawMesh(VkCommandBuffer commandBuffer,VkPipeline pipeline,
        VkPipelineBindPoint bindPoint, VkBuffer vertexBuffer, VkExtent2D swapchainExtent, int vertexCount);
    static void SubmitQueue(VkCommandBuffer commandBuffer, VkSemaphore imageAvailableSemaphore, VkSemaphore renderFinishedSemaphore,
        VkQueue queue, VkFence inFlightFence);
    static VkResult PresentQueue(VkQueue queue, VkSemaphore renderFinishedSemaphore, VkSwapchainKHR swapchain, uint32_t imageIndex);
    static void EndRendering(VkCommandBuffer commandBuffer);
};
