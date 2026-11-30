cmake_minimum_required(VERSION 3.16)
project(PS4Arch VERSION 0.2.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(PS4ARCH_BUILD_TESTS "Build PS4Arch host-side tests" ON)

if(PS4ARCH_BUILD_TESTS)
    enable_testing()
endif()

add_subdirectory(core)

add_executable(ps4arch-check apps/cli/main.cpp)
target_link_libraries(ps4arch-check PRIVATE ps4arch_core)
