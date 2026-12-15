#include "vkEngine.hpp"
#include <vulkan/vulkan_core.h>

void vkInit(struct vkEngine* vkEng, SDL_Window* sdlWindow)
{
  uint32_t vkAppVersion = VK_MAKE_VERSION(1, 0, 0);
  uint32_t vkEngineVersion = VK_MAKE_VERSION(1, 0, 0);
  uint32_t sdlExtensionsCount = 0;

  const char* const* sdlExtensions = SDL_Vulkan_GetInstanceExtensions(&sdlExtensionsCount);

  if(!sdlExtensions || sdlExtensionsCount == 0)
  {
    SDL_Log("[error]: No se pudo leer las extensiones de Vulkan");
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "SDL Info", "[error]: No se pudo leer las extensiones de Vulkan", sdlWindow);
  }

  vk::ApplicationInfo vkAppInfo("Cubik", vkAppVersion, "vkEngine", vkEngineVersion, VK_API_VERSION_1_3);
  vk::InstanceCreateInfo vkInstanceCreateInfo({}, &vkAppInfo, 0, nullptr, sdlExtensionsCount, sdlExtensions);

  vkEng->vkInstance = vk::createInstance(vkInstanceCreateInfo);

  VkSurfaceKHR vkRawSurface = VK_NULL_HANDLE;

  if(!SDL_Vulkan_CreateSurface(sdlWindow, static_cast<VkInstance>(vkEng->vkInstance), nullptr, &vkRawSurface))
  {
    SDL_Log("[error]: No se pudo crear la superficie de Vulkan");
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "SDL Info", "[error]: No se pudo crear superficie de Vulkan", sdlWindow);
  }

  vkEng->vkSurface = vk::SurfaceKHR(vkRawSurface);

  std::vector<vk::PhysicalDevice> vkPhysicalDevices = vkEng->vkInstance.enumeratePhysicalDevices();

  if(vkPhysicalDevices.empty())
  {
    SDL_Log("[error]: Ocurrio un error desconocido relacionado con el conteo de dispositivos fisicos");
  }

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
    vkEng->vkCommandBuffer = vkEng->vkDevice.allocateCommandBuffers(vkCommandBufferAllocateInfo);
  }
  catch(...)
  {
    SDL_Log("[error]: No se pudo localizar los buferes de comandos");
  }
}

void vkClean(struct vkEngine* vkEng)
{
  if(vkEng->vkDevice)
  {
    vkEng->vkDevice.freeCommandBuffers(vkEng->vkCommandPool, vkEng->vkCommandBuffer);
    vkEng->vkDevice.destroyCommandPool(vkEng->vkCommandPool);
  }
  vkEng->vkDevice.destroy();
  if(vkEng->vkInstance)
  {
    vkEng->vkInstance.destroySurfaceKHR(vkEng->vkSurface);
  }
  vkEng->vkInstance.destroy();

  SDL_Log("[info]: Se limpio todos los residuos de Vulkan");
}
