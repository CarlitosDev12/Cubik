#include "vkEngine.hpp"

void vkInit(struct vkEngine* vkEng)
{
  uint32_t vkAppVersion = VK_MAKE_VERSION(1, 0, 0);
  uint32_t vkEngineVersion = VK_MAKE_VERSION(1, 0, 0);

  vk::ApplicationInfo vkAppInfo("Cubik", vkAppVersion, "vkEngine", vkEngineVersion, VK_API_VERSION_1_3);
  vk::InstanceCreateInfo vkInstanceCreateInfo({}, &vkAppInfo, 0, nullptr, 0, nullptr);

  vkEng->vkInstance = vk::createInstance(vkInstanceCreateInfo);

  std::vector<vk::PhysicalDevice> vkPhysicalDevices = vkEng->vkInstance.enumeratePhysicalDevices();

  vkEng->vkPhysicalDevice = vkPhysicalDevices[0];

  float vkDeviceQueuePriority = 1.0f;
  vk::DeviceQueueCreateInfo vkDeviceQueueCreateInfo({}, 0, 1, &vkDeviceQueuePriority);
  vk::DeviceCreateInfo vkDeviceCreateInfo({}, 1, &vkDeviceQueueCreateInfo, 0, nullptr, 0, nullptr);

  vkEng->vkDevice = vkEng->vkPhysicalDevice.createDevice(vkDeviceCreateInfo);

  vkEng->vkQueue = vkEng->vkDevice.getQueue(0, 0);

  vk::CommandPoolCreateInfo vkCommandPoolCreateInfo(vk::CommandPoolCreateFlagBits::eResetCommandBuffer, 1);

  vkEng->vkCommandPool = vkEng->vkDevice.createCommandPool(vkCommandPoolCreateInfo);

  vk::CommandBufferAllocateInfo vkCommandBufferAllocateInfo(vkEng->vkCommandPool, vk::CommandBufferLevel::ePrimary, 0);
   
  try
  {
    std::vector<vk::CommandBuffer> vkCommandBuffers = vkEng->vkDevice.allocateCommandBuffers(vkCommandBufferAllocateInfo);
  }
  catch(...)
  {
    //
  }
}

void vkClean(struct vkEngine* vkEng)
{
  if(vkEng->vkDevice)
  {
    vkEng->vkDevice.waitIdle();
    vkEng->vkDevice.freeCommandBuffers(vkEng->vkCommandPool, 1, &vkEng->vkCommandBuffer);
    vkEng->vkDevice.destroyCommandPool(vkEng->vkCommandPool);
  }
  vkEng->vkDevice.destroy();
  vkEng->vkInstance.destroy();
}
