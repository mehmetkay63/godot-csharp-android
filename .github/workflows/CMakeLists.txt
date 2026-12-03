cmake_minimum_required(VERSION 3.20)

project(Nova2D LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 REQUIRED CONFIG)

add_executable(Nova2D
    main.cpp
    Engine/Core/Engine.cpp
    Engine/Graphics/Renderer.cpp
)

target_include_directories(Nova2D PRIVATE
    Engine/Core
    Engine/Graphics
)

target_link_libraries(Nova2D PRIVATE SDL3::SDL3)
