cmake_minimum_required(VERSION 3.16)
project(PS4Arch VERSION 0.3.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(PS4ARCH_BUILD_TESTS "Build PS4Arch host-side tests" ON)
option(PS4ARCH_BUILD_DRIVER_DOWNLOADER "Build the host-side background Arch graphics package downloader" ON)

if(PS4ARCH_BUILD_TESTS)
    enable_testing()
endif()

add_subdirectory(core)

add_executable(ps4arch-check apps/cli/main.cpp)
target_link_libraries(ps4arch-check PRIVATE ps4arch_core)

if(PS4ARCH_BUILD_DRIVER_DOWNLOADER)
    find_package(CURL REQUIRED)
    find_package(OpenSSL REQUIRED COMPONENTS Crypto)
    find_package(Threads REQUIRED)

    add_library(ps4arch_driver_downloader
        core/src/background_driver_download.cpp
    )
    target_include_directories(ps4arch_driver_downloader
        PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}/core/include
    )
    target_compile_features(ps4arch_driver_downloader PUBLIC cxx_std_17)
    target_link_libraries(ps4arch_driver_downloader
        PUBLIC
            CURL::libcurl
            OpenSSL::Crypto
            Threads::Threads
    )

    add_executable(ps4arch-driver-download
        apps/cli/driver_download_main.cpp
    )
    target_link_libraries(ps4arch-driver-download
        PRIVATE ps4arch_driver_downloader
    )

    if(PS4ARCH_BUILD_TESTS)
        add_executable(ps4arch_background_driver_download_tests
            tests/background_driver_download_tests.cpp
        )
        target_link_libraries(ps4arch_background_driver_download_tests
            PRIVATE ps4arch_driver_downloader
        )
        add_test(
            NAME background_driver_download_tests
            COMMAND ps4arch_background_driver_download_tests
        )
    endif()
endif()
