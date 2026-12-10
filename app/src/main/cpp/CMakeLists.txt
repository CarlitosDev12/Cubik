cmake_minimum_required(VERSION 3.22.1)
project("cubik")

include(FetchContent)

# 1. Descargar SDL3 3.4.14 automáticamente
FetchContent_Declare(
    SDL3
    URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.14/SDL3-3.4.14.tar.gz
)
FetchContent_MakeAvailable(SDL3)

# 2. Descargar Vulkan-Headers para obtener vulkan/vulkan.hpp
FetchContent_Declare(
    VulkanHeaders
    URL https://github.com/KhronosGroup/Vulkan-Headers/archive/refs/tags/v1.3.280.tar.gz
)
FetchContent_MakeAvailable(VulkanHeaders)

# 3. Compilar libmain.so con main.cpp y vkEngine.cpp
add_library(
    main
    SHARED
    main.cpp
    vkEngine.cpp
)

target_include_directories(main PRIVATE
    .
    ${vulkanheaders_SOURCE_DIR}/include
)

# Librerías nativas de Android
find_library(log-lib log)
find_library(vulkan-lib vulkan)
find_library(android-lib android)

target_link_libraries(
    main
    ${log-lib}
    ${vulkan-lib}
    ${android-lib}
    SDL3::SDL3
)
