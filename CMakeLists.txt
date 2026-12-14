cmake_minimum_required(VERSION 3.20)
project(Shapes2D LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(glfw)

# Файлы загрузчика OpenGL 3.3 уже включены в проект, генератор GLAD не нужен.
add_library(glad STATIC third_party/glad/src/gl.c)
target_include_directories(glad PUBLIC third_party/glad/include)

add_executable(shapes_2d src/main.cpp src/shapes.hpp src/shaders.hpp)
target_link_libraries(shapes_2d PRIVATE glfw glad)
target_compile_definitions(shapes_2d PRIVATE GLFW_INCLUDE_NONE)
if(MSVC)
    target_compile_options(shapes_2d PRIVATE /W4 /utf-8)
else()
    target_compile_options(shapes_2d PRIVATE -Wall -Wextra -Wpedantic)
endif()
