#include "headers/pipeline.hpp"
#include "headers/shader.hpp"
#include <iostream>
Pipeline::Pipeline(VkDevice device){
  Shader vertex(device, "vertex.spv");
  Shader fragment(device, "fragment.spv");
/*
  VkGraphicsPipelineCreateInfo graphicsPipelineCreateInfo{
    .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
    .pNext = nullptr,
    .flags= 0,
    .stageCount = 2
  };
  if(vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, (uint32_t)1, &graphicsPipelineCreateInfo, nullptr, &this->pipeline) == VK_SUCCESS)
    std::cout << "Created Graphics Pipeline\n";
  else
    std::cout << "Could not create Graphics Pipeline\n";
    */
  vertex.Destroy(device);
  fragment.Destroy(device);
}
VkPipeline Pipeline::GetHandle(){
  return this->pipeline;
}
void Pipeline::Destroy(VkDevice device){
  if(pipeline != VK_NULL_HANDLE){
    vkDestroyPipeline(device, pipeline, nullptr);
    pipeline = VK_NULL_HANDLE;
    std::cout << "Destroyed Graphics Pipeline\n";
  }
}
