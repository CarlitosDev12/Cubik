#include <SDL3/SDL.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_vulkan.h>
#include <SDL3/SDL_main.h>
#include "vkEngine.hpp"

int main(int argc, char* argv[])
{
  if(SDL_Init(SDL_INIT_VIDEO))
  {
    return -1;
  }

  SDL_Window* sdlWindow = SDL_CreateWindow("Cubik", 800, 600, SDL_WINDOW_VULKAN);

  if(!sdlWindow)
  {
    SDL_Quit();
    return -1;
  }

  int sdlWindowHeigth = 0;
  int sdlWindowWeight = 0;

  SDL_GetWindowSizeInPixels(sdlWindow, &sdlWindowHeigth, &sdlWindowWeight);

  SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "SDL Info", "La ventana inicio correctamente!", sdlWindow);

  struct vkEngine vkEng{};
  try
  {
    vkInit(&vkEng);
  }
  catch(...)
  {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "SDL Info", "ERROR: No se pudo iniciar el motor vulkan", sdlWindow);
  }

  bool sdlRuntime = true;
  SDL_Event sdlEvent;

  while(sdlRuntime)
  {
    while(SDL_PollEvent(&sdlEvent))
    {
      switch(sdlEvent.type)
      {
        case SDL_EVENT_QUIT:
          sdlRuntime = false;
          break;
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
          break;
        default:
          break;
      }
    }

    SDL_Delay(16);
  }

  try
  {
    vkClean(&vkEng);
  }
  catch(...)
  {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "SDL Info", "ERROR: No se pudo limpiar residuos de vulkan", sdlWindow);
  }

  SDL_DestroyWindow(sdlWindow);
  SDL_Quit();
}

