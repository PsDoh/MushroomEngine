cmake_minimum_required(VERSION 3.21)
project(MushroomEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image CONFIG REQUIRED)

add_executable(MushroomEngine
    src/main.cpp
    src/engine/Engine.cpp
    src/engine/Texture.cpp
    src/game/Player.cpp
    src/game/World.cpp
)

target_include_directories(MushroomEngine PRIVATE src)
target_link_libraries(MushroomEngine PRIVATE
    SDL2::SDL2
    SDL2::SDL2main
    SDL2_image::SDL2_image
)

if(WIN32)
    target_compile_definitions(MushroomEngine PRIVATE SDL_MAIN_HANDLED)
endif()

if(MSVC)
    target_compile_options(MushroomEngine PRIVATE /W4 /permissive-)
else()
    target_compile_options(MushroomEngine PRIVATE -Wall -Wextra -Wpedantic)
endif()
