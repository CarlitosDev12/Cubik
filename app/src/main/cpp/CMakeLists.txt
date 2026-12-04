cmake_minimum_required(VERSION 3.22.1)
project("cubik")

# 1. Compilar SDL3 como subdirectorio (asegúrate de que la carpeta SDL esté aquí)
add_subdirectory(SDL)

add_library(
    cubik
    SHARED
    main.cpp
)

target_include_directories(cubik PRIVATE
    .
    SDL/include
)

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
