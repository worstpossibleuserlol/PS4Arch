# Multi-language developer SDK

## Goal

PS4Arch's portable implementation remains a C++17 core. A stable C ABI now exposes selected read-only operations so external host tools can consume the same compatibility logic from multiple programming languages.

This is a developer SDK, not a request to ship unrelated interpreters inside the eventual PS4 homebrew frontend.

## Language support

| Language | Integration | Status |
| --- | --- | --- |
| C++ | Native project API | Core implementation |
| C | Public C header and shared library | Implemented |
| Python | Standard-library `ctypes` | Implemented and tested in CI |
| Rust | Safe wrapper over C ABI | Implemented and tested in CI |
| Go | `cgo` wrapper | Implemented and tested in CI |
| C# | .NET P/Invoke wrapper | Implemented and tested in CI |
| TypeScript | Node.js FFI using Koffi | Implemented and tested in CI |

The C API is the compatibility boundary. Language wrappers must not duplicate hardware compatibility policy or make their own launch-readiness decisions.

## Current native functions

- `ps4arch_query_compatibility`: calls the existing compatibility engine and returns status, launch-safety flag, and a fixed-size headline.
- `ps4arch_identify_model`: returns the existing model-family reference hint. It is not live hardware detection.
- `ps4arch_sdk_version`: returns the SDK version string.

The API uses fixed-width integer fields and bounded NUL-terminated text buffers. It does not transfer ownership of allocated strings or expose C++ objects across the ABI.

## Error handling

- `PS4ARCH_SDK_OK`: the query ran successfully.
- `PS4ARCH_SDK_ERROR_INVALID_ARGUMENT`: a required pointer was null.
- `PS4ARCH_SDK_ERROR_INTERNAL`: an unexpected native exception was caught at the ABI boundary.

A return code of success is not equivalent to compatibility confirmation. For example, CUH-1000A / Aeolia / firmware 14.00 returns an untested result and `safe_to_launch = 0`.

## Build and testing

Build the host library and native test suite:

```sh
cmake -S . -B build -DPS4ARCH_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Run the bindings using the commands in [the bindings guide](../bindings/README.md). CI builds the native shared library once and runs tests for all supported bindings.

## External dependency

The TypeScript wrapper uses [Koffi](https://github.com/Koromix/koffi), pinned to npm package version 3.3.8. Koffi is MIT-licensed and is maintained outside PS4Arch. It provides Node.js foreign-function calls into C libraries. Its supported host platforms do not establish PS4 Orbis compatibility. No Koffi source is copied or vendored into this repository.

## Platform boundary

The shared library and language wrappers are currently host-development tools. The future PS4 homebrew frontend can continue using the portable C++ core directly until a PS4-specific toolchain and linking strategy are selected. Do not assume that a host shared library can be loaded on Orbis.
