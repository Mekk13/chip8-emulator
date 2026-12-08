cmake_minimum_required(VERSION 3.23)

project(chip8_emulator C)

find_package(SDL2 REQUIRED)

add_executable(Chip main.c chip8.c config.c platform.c)

target_link_libraries(Chip SDL2::SDL2)

