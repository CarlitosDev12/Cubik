#include <SDL3/SDL.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_vulkan.h>
#include <SDL3/SDL_main.h>
#include "vkEngine.hpp"
#include <string>

int main(int argc, char* argv[])
{
  int sdlErrorsCount = 0;
  int vkErrorsCount = 0;
  
  if(!SDL_Init(SDL_INIT_VIDEO))
  {
    SDL_Log("[error]: No se pudo iniciar SDL");
    sdlErrorsCount += 1;
    return -1;
  }
  else
  {
    SDL_Log("[info]: SDL Inicio correctamente");
  }

  SDL_Window* sdlWindow = SDL_CreateWindow("Cubik", 800, 600, SDL_WINDOW_VULKAN);

  if(!sdlWindow)
  {
    SDL_Log("[error]: No se pudo crear la ventana SDL");
    sdlErrorsCount += 1;
    SDL_Quit();
    return -1;
  }
  else
  {
    SDL_Log("[info]: La ventana SDL se creo correctamente");
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "SDL Info", "La ventana se creo correctamente", sdlWindow);
  }

  int sdlWindowHeight = 0;
  int sdlWindowWidth = 0;

  SDL_GetWindowSizeInPixels(sdlWindow, &sdlWindowWidth, &sdlWindowHeight);

  SDL_Log("[info]: La ventana inicio correctamente");
  SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "SDL Info", "La ventana inicio correctamente!", sdlWindow);

  struct vkEngine vkEng{};
  try
  {
    vkInit(&vkEng, sdlWindow);
  }
  catch(...)
  {
    SDL_Log("[error]: No se pudo iniciar el motor de Vulkan");
    vkErrorsCount += 1;
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "SDL Info", "ERROR: No se pudo iniciar el motor Vulkan", sdlWindow);
  }

  std::string sdlErrorsCountMessage01 = "No hubo errores por ahora\n\nSDL Errors: " + std::to_string(sdlErrorsCount) + "Vulkan Errors: " + std::to_string(vkErrorsCount) + "\n\nRevisa el log para ver mas errores";
  std::string sdlErrorsCountMessage02 = "Hay errores presentes en el programa\n\nSDL Errors: " + std::to_string(sdlErrorsCount) + "Vulkan Errors: " + std::to_string(vkErrorsCount) + "\n\nRevisa el log para ver mas errores";
  if(sdlErrorsCount == 0 && vkErrorsCount == 0)
  {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "SDL Info", sdlErrorsCountMessage01.c_str(), sdlWindow);
  }
  else
  {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "SDL Info", sdlErrorsCountMessage02.c_str(), sdlWindow);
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
    SDL_Log("[error]: No se pudo eliminar residuos de Vulkan");
    vkErrorsCount += 1;
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "SDL Info", "ERROR: No se pudo limpiar residuos de vulkan", sdlWindow);
  }

  SDL_DestroyWindow(sdlWindow);
  SDL_Quit();
}

