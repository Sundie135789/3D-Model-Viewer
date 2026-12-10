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
// shader working, complete pipeline constructor, be cautious now. 
int main(){
  Window window(1600, 900, "Vulkan Learning");
  Instance instance("Learning-x64",true);
  Device device(instance.GetHandle());
  Surface surface(instance.GetHandle(), window.GetHandle());
  Swapchain swapchain(device.GetHandle(), device.GetPhysicalDevice(), surface.GetHandle());
  Pipeline pipeline(device.GetHandle());
  while(!window.ShouldClose()){
    window.PollEvents();
	}	
  pipeline.Destroy(device.GetHandle());
  swapchain.Destroy(device.GetHandle());
  surface.Destroy(instance.GetHandle());
  device.Destroy();
  instance.Destroy();
  window.Destroy();
	return 0;
}

