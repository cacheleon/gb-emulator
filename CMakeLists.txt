cmake_minimum_required(VERSION 4.3)
project(gb_emulator LANGUAGES CXX)

# C++20, no compiler-specific extensions (-std=c++20, not -std=gnu++20).
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Write build/<preset>/compile_commands.json: clangd and clang-tidy read it to
# know the exact flags each file is compiled with.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(GB_SANITIZE "Build with AddressSanitizer + UndefinedBehaviorSanitizer" OFF)
option(GB_WERROR "Treat compiler warnings as errors" OFF)

add_executable(gb_emulator
        src/core/main.cpp
        src/core/cpu.cpp)

# Prefer target_* commands over global include_directories(): they apply only
# to this target, and PRIVATE/PUBLIC says who else inherits them.
target_include_directories(gb_emulator PRIVATE src)

target_compile_options(gb_emulator PRIVATE
        -Wall -Wextra -Wpedantic
        -Wshadow                 # a local hides another variable
        -Wconversion             # implicit narrowing, e.g. int -> uint8_t
        -Wsign-conversion        # implicit signed <-> unsigned
        -Wold-style-cast         # (T)x instead of static_cast<T>(x)
        -Wcast-align
        -Wnon-virtual-dtor
        -Woverloaded-virtual
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
        -Wimplicit-fallthrough   # switch case falls through without [[fallthrough]]
        -Wmissing-declarations)

if(GB_WERROR)
  target_compile_options(gb_emulator PRIVATE -Werror)
endif()

if(GB_SANITIZE)
  target_compile_options(gb_emulator PRIVATE
          -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(gb_emulator PRIVATE -fsanitize=address,undefined)
endif()
