cmake_minimum_required(VERSION 3.22.1)
project("cubik")

# Descargar e integrar SDL3 automáticamente desde GitHub
include(FetchContent)
FetchContent_Declare(
    SDL3
    URL https://github.com/libsdl-org/SDL/releases/download/release-3.2.0/SDL3-3.2.0.tar.gz
)
FetchContent_MakeAvailable(SDL3)

# Tu librería principal
add_library(
    cubik
    SHARED
    main.cpp
)

target_include_directories(cubik PRIVATE
    .
)

# Librerías nativas de Android
find_library(log-lib log)
find_library(vulkan-lib vulkan)
find_library(android-lib android)

# Vincular todo correctamente
target_link_libraries(
    cubik
    ${log-lib}
    ${vulkan-lib}
    ${android-lib}
    SDL3::SDL3
)
