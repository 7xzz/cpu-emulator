cmake_minimum_required(VERSION 3.10)
project(cpu_emulator VERSION 0.1.0 LANGUAGES CXX C)

add_executable(cpu_emu 
  src/main.c
  src/cpu.c
  src/mem.c
  src/clock.c
  src/asmb.c)

target_include_directories(cpu_emu PRIVATE include)
