cmake_minimum_required(VERSION 4.3)
project(gb_emulator)

set(CMAKE_CXX_STANDARD 20)

include_directories(.)
include_directories(src)
include_directories(src/core)

add_executable(gb_emulator
        src/core/bus.hpp
        src/core/cpu.hpp
        src/core/main.cpp
        src/core/cpu.cpp
        src/core/bytes.hpp)
