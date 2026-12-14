cmake_minimum_required(VERSION 3.28)
project(Shapes2D LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# Собираем только модули SFML для окна и системных функций.
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_GRAPHICS OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "" FORCE)
FetchContent_Declare(sfml
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(sfml)

# Используем архив релиза GLEW с готовыми исходниками загрузчика.
FetchContent_Declare(glew
    URL https://github.com/nigels-com/glew/releases/download/glew-2.3.1/glew-2.3.1.tgz
    URL_HASH SHA256=b64790f94b926acd7e8f84c5d6000a86cb43967bd1e688b03089079799c9e889
)
FetchContent_MakeAvailable(glew)
# Собираем только статический загрузчик без утилит и ресурсов Windows для DLL.
find_package(OpenGL REQUIRED)
add_library(glew STATIC "${glew_SOURCE_DIR}/src/glew.c")
target_include_directories(glew SYSTEM PUBLIC "${glew_SOURCE_DIR}/include")
target_compile_definitions(glew PUBLIC GLEW_STATIC GLEW_NO_GLU)
target_link_libraries(glew PUBLIC OpenGL::GL)

add_executable(shapes_2d src/main.cpp src/shapes.hpp src/shaders.hpp)
target_link_libraries(shapes_2d PRIVATE SFML::Window glew)
if(MSVC)
    target_compile_options(shapes_2d PRIVATE /W4 /utf-8)
else()
    target_compile_options(shapes_2d PRIVATE -Wall -Wextra -Wpedantic)
endif()
