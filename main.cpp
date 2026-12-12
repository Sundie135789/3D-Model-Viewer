#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>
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
// fences and semaphores
int main(){
  Window window(1600, 900, "Vulkan Learning");
  Instance instance("Learning-x64",true);
  Device device(instance.GetHandle());
  Surface surface(instance.GetHandle(), window.GetHandle());
  Swapchain swapchain(device.GetHandle(), device.GetPhysicalDevice(), surface.GetHandle());
  Pipeline pipeline(device.GetHandle(), swapchain.GetSurfaceCapabilities());
  CommandPool pool(device.GetHandle(), device.GetQueueFamilyIndex());
  CommandBuffer commandBuffer(device.GetHandle(), pool.GetHandle());
  Fence fence(device.GetHandle());
  while(!window.ShouldClose()){
    window.PollEvents();
	}	
  device.WaitIdle();
  fence.Destroy(device.GetHandle());
  pool.Destroy(device.GetHandle());
  pipeline.Destroy(device.GetHandle());
  swapchain.Destroy(device.GetHandle());
  surface.Destroy(instance.GetHandle());
  device.Destroy();
  instance.Destroy();
  window.Destroy();
	return 0;
}

