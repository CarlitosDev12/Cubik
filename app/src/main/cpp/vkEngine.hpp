#pragma once

#include <vulkan/vulkan.hpp>
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <vector>
#include <cstdint>
#include <memory>

struct vkEngine
{
  vk::Instance vkInstance;
  vk::SurfaceKHR vkSurface;
  vk::PhysicalDevice vkPhysicalDevice;
  vk::Device vkDevice;
  vk::Queue vkQueue;
  vk::CommandPool vkCommandPool;
  std::vector<vk::CommandBuffer> vkCommandBuffer;
};

void vkInit(struct vkEngine* vkEng, SDL_Window* sdlWindow);
void vkClean(struct vkEngine* vkEng);
