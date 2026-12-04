# C SDK workspace

This folder is the C-language workspace for the PS4Arch host SDK.

The stable public C interface is declared in [`core/include/ps4arch/ps4arch_c.h`](../../core/include/ps4arch/ps4arch_c.h) and implemented at [`core/src/c_api.cpp`](../../core/src/c_api.cpp). The implementation file is compiled as C++ so it can safely call the C++ core while exposing a C-compatible ABI. The C ABI test is [`tests/c_api_tests.c`](../../tests/c_api_tests.c).

## Build and test

From the repository root:

```sh
cmake -S . -B build -DPS4ARCH_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The shared library is named `ps4arch_sdk`. The C interface currently exposes read-only compatibility queries, model-family reference lookup, and the SDK version. It does not install drivers, write storage, execute commands, or boot Linux.

The dedicated development branch is `language/c`. See [the language branch layout](../../docs/SDK_BRANCHING.md).
