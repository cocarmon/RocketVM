cmake_minimum_required(VERSION 3.5)
project(RocketVM
        VERSION 0.0.1
        DESCRIPTION "A virtual machine built using the lc-3 isa"
        LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)

add_executable(RocketVM main.cpp
                src/engine/engine.cpp
                src/engine/registers.cpp
                src/engine/windows_platform.cpp
                src/engine/util/bit_manipulation.cpp
                src/engine/util/memory_access.cpp)

target_include_directories(RocketVM PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)