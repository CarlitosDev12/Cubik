cmake_minimum_required(VERSION 3.22.1)
project("cubik")

# 1. Quitamos android_native_app_glue.c y dejamos solo tus fuentes (ej. main.cpp)
add_library(
    cubik
    SHARED
    main.cpp
)

# Indicamos dónde encontrar los archivos de cabecera (.h)
target_include_directories(cubik PRIVATE
    .
    # Aquí añadirías la ruta a losinclude de SDL3 si los incluyes localmente
)

# Encontramos las librerías nativas del sistema de Android
find_library(log-lib log)
find_library(vulkan-lib vulkan)
find_library(android-lib android)

# (Opcional) Si importas SDL3 como un subdirectorio o dependencia de CMake:
# add_subdirectory(third-party/SDL) 

# Vinculamos las librerías del sistema y SDL3 con nuestra biblioteca cubik
target_link_libraries(
    cubik
    ${log-lib}
    ${vulkan-lib}
    ${android-lib}
    SDL3::SDL3
)
