#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <vulkan/vulkan.hpp>
#include <iostream>
#include <vector>
#include <cstdint>
#include <vulkan/vulkan_core.h>

struct vkEngine
{
  vk::Instance vkInstance;
  vk::PhysicalDevice vkPhysicalDevice;
  vk::Device vkDevice;
  vk::Queue vkQueue;
  vk::CommandPool vkCommandPool;
  vk::CommandBuffer vkCommandBuffer;
};

void vkInit(struct vkEngine* vkEng)
{
  uint32_t vkAppVersion = VK_MAKE_VERSION(1, 0, 0);
  uint32_t vkEngineVersion = VK_MAKE_VERSION(1, 0, 0);

  vk::ApplicationInfo vkAppInfo("Cubik", vkAppVersion, "vkEgnine", vkEngineVersion, VK_API_VERSION_1_3);
  vk::InstanceCreateInfo vkInstanceCreateInfo({}, &vkAppInfo, 0, nullptr, 0, nullptr);

  vkEng->vkInstance = vk::createInstance(vkInstanceCreateInfo);

  auto vkPhysicalDevices = vkEng->vkInstance.enumeratePhysicalDevices();
  vkEng->vkPhysicalDevice = vkPhysicalDevices[0];

  float vkDeviceQueuePriority = 1.0f;
  vk::DeviceQueueCreateInfo vkDeviceQueueCreateInfo({}, 0, 1, &vkDeviceQueuePriority);
  vk::DeviceCreateInfo vkDeviceCreateInfo({}, 1, &vkDeviceQueueCreateInfo, 0, nullptr, 0, nullptr);

  vkEng->vkDevice = vkEng->vkPhysicalDevice.createDevice(vkDeviceCreateInfo);

  vkEng->vkQueue = vkEng->vkDevice.getQueue(0, 0);

  vk::CommandPoolCreateInfo vkCommandPoolCreateInfo(vk::CommandPoolCreateFlagBits::eResetCommandBuffer, 0);

  vkEng->vkCommandPool = vkEng->vkDevice.createCommandPool(vkCommandPoolCreateInfo);

  vk::CommandBufferAllocateInfo vkCommandBufferAllocateInfo(vkEng->vkCommandPool, vk::CommandBufferLevel::ePrimary, 1);

  try
  {
    std::vector<vk::CommandBuffer> vkCommandBuffers = vkEng->vkDevice.allocateCommandBuffers(vkCommandBufferAllocateInfo);
    vkEng->vkCommandBuffer = vkCommandBuffers[0];
  }
  catch(...)
  {
    std::cerr << "Error: No se pudo localizar el buffer de commandos\n";
  };
}

void vkClean(struct vkEngine* vkEng)
{
  vkEng->vkDevice.waitIdle();
  vkEng->vkDevice.freeCommandBuffers(vkEng->vkCommandPool, 1, &vkEng->vkCommandBuffer);
  vkEng->vkDevice.destroyCommandPool(vkEng->vkCommandPool);
  vkEng->vkDevice.destroy();
  vkEng->vkInstance.destroy();

  std::cout << "Info: Limpieza de memoria completada\n";
}

int main(int argc, char* argv[])
{
  if(!SDL_Init(SDL_INIT_VIDEO))
  {
    std::cerr << "Error: " << SDL_GetError() << std::endl;
    return -1;
  }

  SDL_Window* sdlWindow = SDL_CreateWindow("Cubik", 800, 600, SDL_WINDOW_VULKAN);
  if(!sdlWindow)
  {
    std::cerr << "Error: " << SDL_GetError() << std::endl;
    return -1;
  }

  struct vkEngine vkEng{};

  try
  {
    vkInit(&vkEng);
    vkClean(&vkEng);
  }
  catch(...)
  {
    //
  }

  SDL_DestroyWindow(sdlWindow);
  SDL_Quit();

  return 0;
}
