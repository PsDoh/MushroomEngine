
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

# SDL2 target
if(TARGET SDL2::SDL2)
    set(SDL2_TARGET SDL2::SDL2)
elseif(TARGET SDL2::SDL2-static)
    set(SDL2_TARGET SDL2::SDL2-static)
else()
    message(FATAL_ERROR "SDL2 target not found")
endif()

# SDL2main target (optional)
if(TARGET SDL2::SDL2main)
    target_link_libraries(MushroomEngine PRIVATE SDL2::SDL2main)
endif()

# SDL2_image target
if(TARGET SDL2_image::SDL2_image)
    set(SDL2_IMAGE_TARGET SDL2_image::SDL2_image)
elseif(TARGET SDL2_image::SDL2_image-static)
    set(SDL2_IMAGE_TARGET SDL2_image::SDL2_image-static)
elseif(TARGET SDL2_image)
    set(SDL2_IMAGE_TARGET SDL2_image)
else()
    message(FATAL_ERROR "SDL2_image target not found. Check vcpkg installation.")
endif()

target_link_libraries(MushroomEngine PRIVATE
    ${SDL2_TARGET}
    ${SDL2_IMAGE_TARGET}
)

if(WIN32)
    target_compile_definitions(MushroomEngine PRIVATE SDL_MAIN_HANDLED)
endif()

if(MSVC)
    target_compile_options(MushroomEngine PRIVATE /W4 /permissive-)
else()
    target_compile_options(MushroomEngine PRIVATE -Wall -Wextra -Wpedantic)
endif()
