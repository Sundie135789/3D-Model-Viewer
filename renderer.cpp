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
void Renderer::EndRendering(VkCommandBuffer commandBuffer){
  if(commandBuffer != VK_NULL_HANDLE)
    vkCmdEndRendering(commandBuffer);
}
