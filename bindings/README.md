# Multi-language developer bindings

PS4Arch keeps its portable implementation in the C++ core and exposes a small, stable C ABI for host-side integrations.

## Supported languages and development branches

| Language | Binding approach | Folder / source | Development branch |
| --- | --- | --- | --- |
| C++ | Native project API | `core/`, `bindings/cpp/` | `language/cpp` |
| C | Native C header and shared SDK | `bindings/c/`, `core/include/ps4arch/ps4arch_c.h` | `language/c` |
| Python | Standard-library `ctypes` | `bindings/python` | `language/python` |
| Rust | Safe wrapper around the C ABI | `bindings/rust` | `language/rust` |
| Go | Standard `cgo` | `bindings/go` | `language/go` |
| C# | .NET P/Invoke | `bindings/csharp` | `language/csharp` |
| TypeScript | Node.js FFI through Koffi | `bindings/typescript` | `language/typescript` |

The `language/*` branches are dedicated development workspaces created from `feature/multilanguage-sdk`. Keep language-specific work in its matching folder and open pull requests back to the SDK integration branch. Shared C ABI, C++ core, CMake, and CI changes must be coordinated because they affect multiple languages. See [the branch workflow](../docs/SDK_BRANCHING.md).

These are host-side SDK bindings. They do not bundle six language runtimes into the PS4 homebrew application and do not imply that every binding can be compiled with a PS4 toolchain.

## Build the native library

From the repository root:

```sh
cmake -S . -B build -DPS4ARCH_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The shared SDK library is emitted under `build/core` (for example, `build/core/libps4arch_sdk.so` on Linux).

## Run the bindings

All bindings use the same C ABI and report the same native compatibility result. The CI workflow builds the library first and then runs each language's tests.

### Python

```sh
PS4ARCH_SDK_LIBRARY="$PWD/build/core/libps4arch_sdk.so" \
PYTHONPATH=bindings/python \
python3 -m unittest discover -s bindings/python -v
```

### Rust

```sh
PS4ARCH_SDK_LIBRARY_DIR="$PWD/build/core" \
LD_LIBRARY_PATH="$PWD/build/core" \
cargo test --manifest-path bindings/rust/Cargo.toml
```

### Go

```sh
LD_LIBRARY_PATH="$PWD/build/core" \
go test ./bindings/go/...
```

### C#

```sh
LD_LIBRARY_PATH="$PWD/build/core" \
dotnet run --project bindings/csharp/PS4Arch.Binding.csproj --configuration Release
```

### TypeScript

```sh
cd bindings/typescript
npm install
PS4ARCH_SDK_LIBRARY="$PWD/../../build/core/libps4arch_sdk.so" npm test
```

The TypeScript binding uses the MIT-licensed [Koffi](https://github.com/Koromix/koffi) package for C foreign-function calls. Koffi is an external package dependency, not vendored source.

## ABI and safety rules

- The C ABI uses fixed-width integers and fixed-size, NUL-terminated text buffers.
- Callers own all input strings. The native library owns no caller memory and returns no heap-allocated pointers.
- The SDK catches C++ exceptions before they can cross the C ABI boundary.
- The compatibility query is read-only. It does not load drivers, inspect disks, run commands, send payloads, or launch Linux.
- A successful API call means the query ran; it does not mean the console is compatible.
- The model-family identification result is a reference hint, not live hardware detection.
- The CUH-1000A / Aeolia / firmware 14.00 profile remains untested and not launch-ready.

See [the multi-language SDK design](../docs/MULTILANGUAGE_SDK.md) for details and limitations.
