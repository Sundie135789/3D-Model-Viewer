#include "headers/renderer.hpp"
void Renderer::BeginRendering(VkCommandBuffer commandBuffer, VkExtent2D swapchainExtent, VkImageView imageView){
  if(commandBuffer != VK_NULL_HANDLE){
    VkRenderingAttachmentInfo colorAttachment = {
      .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
      .pNext = nullptr,
      .imageView = imageView,
      .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
      .resolveMode = VK_RESOLVE_MODE_NONE,
      .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
      .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
      .clearValue = {.color = {{0.0f, 0.0f, 0.0f, 1.0f}}},
    };
    VkRenderingInfo renderingInfo = {
      .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
      .pNext = nullptr,
      .flags = 0,
      .renderArea = {
        .offset = {0,0}, .extent = swapchainExtent
      },
      .layerCount = 1,
      .viewMask = 0,
      .colorAttachmentCount = 1,
      .pColorAttachments = &colorAttachment
    };
    vkCmdBeginRendering(commandBuffer, &renderingInfo);
  }
}
void Renderer::DrawMesh(VkCommandBuffer commandBuffer, VkPipeline pipeline, 
    VkPipelineBindPoint bindPoint, VkBuffer vertexBuffer, VkExtent2D swapchainExtent, int vertexCount){
  VkViewport viewport = {
    .x = 0.0f,
    .y = static_cast<float>(swapchainExtent.height),
    .width = static_cast<float>(swapchainExtent.width),
    .height = -static_cast<float>(swapchainExtent.height),
    .minDepth = 0.0f,
    .maxDepth = 1.0f
  };
  VkRect2D scissor = {
    .offset = {0,0},
    .extent = swapchainExtent
  };
  VkDeviceSize offset = 0;
  vkCmdBindPipeline(commandBuffer, bindPoint, pipeline);
  vkCmdSetViewport(commandBuffer, 0, 1, &viewport);
  vkCmdSetScissor(commandBuffer, 0, 1, &scissor);
  vkCmdBindVertexBuffers(commandBuffer, 0, 1, &vertexBuffer, &offset);
  vkCmdDraw(commandBuffer, static_cast<uint32_t>(vertexCount), 1, 0, 0);
}
void Renderer::SubmitQueue(VkCommandBuffer commandBuffer, 
    VkSemaphore imageAvailableSemaphore,
    VkSemaphore renderFinishedSemaphore,
    VkQueue queue,
    VkFence inFlightFence){
  VkPipelineStageFlags dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
  VkSubmitInfo submitInfo = {
    .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
    .pNext = nullptr,
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &imageAvailableSemaphore,
    .pWaitDstStageMask = &dstStageMask,
    .commandBufferCount = 1,
    .pCommandBuffers = &commandBuffer,
    .signalSemaphoreCount = 1,
    .pSignalSemaphores = &renderFinishedSemaphore 
  };
  vkQueueSubmit(queue, 1, &submitInfo, inFlightFence);
}
VkResult Renderer::PresentQueue(VkQueue queue, VkSemaphore renderFinishedSemaphore, VkSwapchainKHR swapchain, uint32_t imageIndex){
  VkPresentInfoKHR presentInfo = {
    .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
    .pNext = nullptr,
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &renderFinishedSemaphore,
    .swapchainCount = 1,
    .pSwapchains = &swapchain,
    .pImageIndices = &imageIndex,
    .pResults = nullptr
  };
  return vkQueuePresentKHR(queue, &presentInfo);
}
void Renderer::EndRendering(VkCommandBuffer commandBuffer){
  if(commandBuffer != VK_NULL_HANDLE)
    vkCmdEndRendering(commandBuffer);
}
