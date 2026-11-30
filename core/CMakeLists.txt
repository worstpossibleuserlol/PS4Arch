add_library(ps4arch_core
    src/compatibility.cpp
    src/model_catalog.cpp
    src/driver_catalog.cpp
    src/boot_preflight.cpp
    src/ui_navigation.cpp
    src/storage_preflight.cpp
)

target_include_directories(ps4arch_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(ps4arch_core PUBLIC cxx_std_17)

if(PS4ARCH_BUILD_TESTS)
    function(ps4arch_add_test test_name source_file)
        set(target_name "ps4arch_${test_name}")
        add_executable(${target_name} "${source_file}")
        target_link_libraries(${target_name} PRIVATE ps4arch_core)
        add_test(NAME "${test_name}" COMMAND ${target_name})
    endfunction()

    ps4arch_add_test(compatibility_tests ../tests/compatibility_tests.cpp)
    ps4arch_add_test(model_catalog_tests ../tests/model_catalog_tests.cpp)
    ps4arch_add_test(driver_catalog_tests ../tests/driver_catalog_tests.cpp)
    ps4arch_add_test(boot_preflight_tests ../tests/boot_preflight_tests.cpp)
    ps4arch_add_test(ui_navigation_tests ../tests/ui_navigation_tests.cpp)
    ps4arch_add_test(storage_preflight_tests ../tests/storage_preflight_tests.cpp)
endif()
