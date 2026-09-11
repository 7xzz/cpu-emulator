cmake_minimum_required(VERSION 3.15)

project(CPU-EmulatorV2 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(cpu-emulatorV2 src/main.c src/memory.c src/cpu.c)

target_include_directories(cpu-emulatorV2 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src)

