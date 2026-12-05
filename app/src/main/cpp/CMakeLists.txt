cmake_minimum_required(VERSION 3.22.1)
project("cubik")

include(FetchContent)

# 1. Descargar SDL3 automáticamente
FetchContent_Declare(
    SDL3
    URL https://github.com/libsdl-org/SDL/releases/download/release-3.2.0/SDL3-3.2.0.tar.gz
)
FetchContent_MakeAvailable(SDL3)

# 2. Descargar Vulkan-Headers para obtener vulkan/vulkan.hpp
FetchContent_Declare(
    VulkanHeaders
    URL https://github.com/KhronosGroup/Vulkan-Headers/archive/refs/tags/v1.3.280.tar.gz
)
FetchContent_MakeAvailable(VulkanHeaders)

add_library(
    cubik
    SHARED
    main.cpp
    vkEngine.cpp
)

target_include_directories(cubik PRIVATE
    .
    ${vulkanheaders_SOURCE_DIR}/include
)

# Librerías nativas de Android
find_library(log-lib log)
find_library(vulkan-lib vulkan)
find_library(android-lib android)

target_link_libraries(
    cubik
    ${log-lib}
    ${vulkan-lib}
    ${android-lib}
    SDL3::SDL3
)
# Build fix timestamp: Sat Dec  5 09:04:13 -03 2026
# Rebuild trigger: Sat Dec  5 09:38:52 -03 2026
