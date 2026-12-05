#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <SDL3/SDL_main.h>
#include <iostream>
#include "vkEngine.hpp"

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
    SDL_Quit();
    return -1;
  }

  struct vkEngine vkEng{};

  try
  {
    vkInit(&vkEng);
  }
  catch(...)
  {
    std::cerr << "Error al inicializar Vulkan\n";
  }

  // Bucle principal para mantener la ventana abierta
  bool running = true;
  SDL_Event event;
  while (running)
  {
    while (SDL_PollEvent(&event))
    {
      if (event.type == SDL_EVENT_QUIT)
      {
        running = false;
      }
    }
  }
  //
  // Limpieza al cerrar
  try
  {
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
