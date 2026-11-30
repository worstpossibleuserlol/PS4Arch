# Tests

This directory contains automated host-side tests for the portable C++ modules.

## Run

From the repository root:

```sh
cmake -S . -B build -DPS4ARCH_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Run the upstream metadata validator when it exists in the checked-out branch:

```sh
python3 tools/validate_upstreams.py
```

## Test expectations

- Test normal, boundary, malformed, and missing-input cases.
- Test refusal paths as deliberately as success paths.
- Keep tests deterministic and independent of a connected PS4.
- Do not depend on actual disks, device nodes, payloads, or network services.
- When behavior changes, update the tests and the relevant module documentation.

## What a passing test means

A passing host test verifies only the behavior exercised by that test. It does not validate a PS4 executable, hardware detection on a console, driver operation, Linux boot, or real storage-device handling.
