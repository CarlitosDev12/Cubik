#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <SDL3/SDL_main.h>
#include "vkEngine.hpp"

int main(int argc, char* argv[])
{
  if (!SDL_Init(SDL_INIT_VIDEO))
  {
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error al iniciar SDL: %s", SDL_GetError());
    return -1;
  }

  SDL_Window* sdlWindow = SDL_CreateWindow("Cubik", 800, 600, SDL_WINDOW_VULKAN);
  if (!sdlWindow)
  {
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error al crear ventana: %s", SDL_GetError());
    SDL_Quit();
    return -1;
  }

  SDL_Log("Cubik: SDL3 y ventana Vulkan creados correctamente");
  SDL_ShowSimpleMessageBox(
      SDL_MESSAGEBOX_INFORMATION,
      "Cubik",
      "SDL3 listo en Android",
      sdlWindow
  );

  struct vkEngine vkEng{};

  try
  {
    SDL_Log("Cubik: iniciando vkInit...");
    vkInit(&vkEng);
    SDL_Log("Cubik: vkInit finalizado");
  }
  catch (...)
  {
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error al inicializar Vulkan");
    SDL_ShowSimpleMessageBox(
        SDL_MESSAGEBOX_ERROR,
        "Cubik",
        "Error al inicializar Vulkan",
        sdlWindow
    );
  }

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

  try
  {
    vkClean(&vkEng);
  }
  catch (...)
  {
  }

  SDL_DestroyWindow(sdlWindow);
  SDL_Quit();

  return 0;
}
