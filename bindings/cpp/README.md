# C++ core workspace

This folder documents the native C++ implementation workspace used by PS4Arch.

The portable core lives in [`core/`](../../core/) and remains the canonical implementation of compatibility rules, model-family reference lookup, and the native C ABI bridge. Keep shared behavior in the core instead of duplicating policy in the language wrappers.

## Build and test

From the repository root:

```sh
cmake -S . -B build -DPS4ARCH_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The dedicated development branch is `language/cpp`. Changes to core types or behavior can affect every binding and must be coordinated through the SDK integration branch. See [the language branch layout](../../docs/SDK_BRANCHING.md).
