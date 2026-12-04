#pragma once

#include <vulkan/vulkan.hpp>
#include <vector>
#include <cstdint>

struct vkEngine
{
  vk::Instance vkInstance;
  vk::PhysicalDevice vkPhysicalDevice;
  vk::Device vkDevice;
  vk::Queue vkQueue;
  vk::CommandPool vkCommandPool;
  vk::CommandBuffer vkCommandBuffer;
};

void vkInit(struct vkEngine* vkEng);
void vkClean(struct vkEngine* vkEng);
