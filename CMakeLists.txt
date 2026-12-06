cmake_minimum_required(VERSION 3.23)

project(chip8_emulator C)

find_package(SDL2 REQUIRED)

add_executable(Chip chip8.c)

target_link_libraries(Chip SDL2::SDL2)

