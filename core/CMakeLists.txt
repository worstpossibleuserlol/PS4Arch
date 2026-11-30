add_library(ps4arch_core
    src/compatibility.cpp
    src/storage_preflight.cpp
)

target_include_directories(ps4arch_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(ps4arch_core PUBLIC cxx_std_17)

if(PS4ARCH_BUILD_TESTS)
    add_executable(ps4arch_compatibility_tests ../tests/compatibility_tests.cpp)
    target_link_libraries(ps4arch_compatibility_tests PRIVATE ps4arch_core)
    add_test(NAME compatibility_tests COMMAND ps4arch_compatibility_tests)

    add_executable(ps4arch_storage_preflight_tests ../tests/storage_preflight_tests.cpp)
    target_link_libraries(ps4arch_storage_preflight_tests PRIVATE ps4arch_core)
    add_test(NAME storage_preflight_tests COMMAND ps4arch_storage_preflight_tests)
endif()
