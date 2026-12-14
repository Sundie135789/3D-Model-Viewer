#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "headers/instance.hpp"
#include "headers/window.hpp"
#include "headers/device.hpp"
#include "headers/surface.hpp"
#include "headers/swapchain.hpp"
#include "headers/pipeline.hpp"
#include "headers/shader.hpp"
#include "headers/commandpool.hpp"
#include "headers/commandbuffer.hpp"
#include "headers/fence.hpp"
#include "headers/semaphore.hpp"
#include "headers/buffer.hpp"
#include "headers/pipelinebarrier.hpp"
#include "headers/renderer.hpp"
// recreate swapchain, modify internals in-place
int main(){
  Window window(1600, 900, "Vulkan Learning");
  Instance instance("Learning-x64",true);
  Device device(instance.GetHandle());
  Surface surface(instance.GetHandle(), window.GetHandle());
  Swapchain swapchain(device.GetHandle(), device.GetPhysicalDevice(), surface.GetHandle(), window.GetFramebufferExtent());
  Pipeline pipeline(device.GetHandle(), swapchain.GetExtent());
  CommandPool pool(device.GetHandle(), device.GetQueueFamilyIndex());
  CommandBuffer commandBuffer(device.GetHandle(), pool.GetHandle());
  Fence inFlightFence(device.GetHandle());
  Semaphore imageAvailableSemaphore(device.GetHandle());
  std::vector<Semaphore> renderFinishedSemaphores = Semaphore::CreateSemaphores(device.GetHandle(), swapchain.GetImageCount());
  std::vector<float> vertices = {
    0.0f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
    0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f
  };
  Buffer buffer(device.GetAllocator(), vertices);
  window.ShowWindow();
  while(!window.ShouldClose()){
    window.PollEvents();
    inFlightFence.Wait(device.GetHandle());
    inFlightFence.Reset(device.GetHandle());
    uint32_t imageIndex = swapchain.AcquireNextImage(device.GetHandle(), imageAvailableSemaphore.GetHandle());
    if(imageIndex == UINT32_MAX){
      device.WaitIdle();
      swapchain.RecreateSwapchain(device.GetHandle(), device.GetPhysicalDevice(), surface.GetHandle());
      continue;
    }
    VkSemaphore renderFinishedSemaphore = renderFinishedSemaphores[imageIndex].GetHandle();
    commandBuffer.Reset();
    commandBuffer.Begin();
    PipelineBarrier::TransitionImageLayout(commandBuffer.GetHandle(),
        swapchain.GetImage(imageIndex), // this image is VK_NULL_HANDLE. swapchain messing up fr ts pmo 😭😭✌️✌️✌️ PS: RESOLVED
        VK_IMAGE_LAYOUT_UNDEFINED,
        VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    Renderer::BeginRendering(commandBuffer.GetHandle(), swapchain.GetExtent(), swapchain.GetImageView(imageIndex));
    Renderer::DrawMesh(commandBuffer.GetHandle(),pipeline.GetHandle(), pipeline.GetBindPoint(),buffer.GetHandle(), swapchain.GetExtent(), 3);
    Renderer::EndRendering(commandBuffer.GetHandle());
    PipelineBarrier::TransitionImageLayout(commandBuffer.GetHandle(),
        swapchain.GetImage(imageIndex),
        VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
        VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
    commandBuffer.End();
    Renderer::SubmitQueue(commandBuffer.GetHandle(),
        imageAvailableSemaphore.GetHandle(),
        renderFinishedSemaphore,
        device.GetGraphicsQueue(),
        inFlightFence.GetHandle());
    if(Renderer::PresentQueue(device.GetGraphicsQueue(),
        renderFinishedSemaphore,
        swapchain.GetHandle(),
        imageIndex) != VK_SUCCESS){
      device.WaitIdle();
      swapchain.RecreateSwapchain(device.GetHandle(), device.GetPhysicalDevice(), surface.GetHandle());
    }
	}	
  device.WaitIdle();
  buffer.Destroy(device.GetAllocator());
  imageAvailableSemaphore.Destroy(device.GetHandle());
  Semaphore::DestroySemaphores(device.GetHandle(), renderFinishedSemaphores);
  inFlightFence.Destroy(device.GetHandle());
  pool.Destroy(device.GetHandle());
  pipeline.Destroy(device.GetHandle());
  swapchain.Destroy(device.GetHandle());
  surface.Destroy(instance.GetHandle());
  device.Destroy();
  instance.Destroy();
  window.Destroy();
	return 0;
}

