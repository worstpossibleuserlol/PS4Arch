# Contributing to PS4Arch

Thanks for helping improve PS4Arch. The project is an early-stage manager/integration layer for existing PS4 Linux components, not a new Linux distribution.

## Good contributions

Useful work includes portable core improvements, focused tests, reproducible compatibility evidence, documentation corrections, upstream metadata, language-binding improvements, UI navigation work, and safety reviews.

Avoid speculative compatibility claims, unrelated rewrites, copied upstream code without permission, and features that cannot be tested or clearly documented.

## Development workflow

1. Read [the architecture overview](docs/ARCHITECTURE.md) and [reuse policy](docs/REUSE_POLICY.md).
2. Work in a focused branch. Keep changes small enough to review.
3. Preserve existing module boundaries and public interfaces unless the change requires an explicitly documented update.
4. Add or update tests for changed behavior.
5. Run the checks listed below before opening a pull request.
6. Explain what was tested and what remains untested.

## Host-side checks

```sh
cmake -S . -B build -DPS4ARCH_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
python3 tools/validate_upstreams.py
```

The metadata validation command applies when the tool is present in the checked-out branch. Do not report a command as passed if it was not run. When changing the C ABI, update the C test and the affected language wrappers. Each binding must preserve the native status values and must never turn an untested profile into a launchable one.

## Hardware and compatibility evidence

Host CI is not PS4 hardware testing. A hardware claim must include the exact CUH model, board/southbridge family when known, firmware, boot environment, kernel/initramfs/rootfs versions, artifact hashes, peripherals, observed result, and relevant logs. Distinguish confirmed, partial, experimental, untested, unknown, and incompatible states.

Do not infer support from a filename, a neighboring CUH model, or a test performed on another firmware.

## Third-party material

Before adding external code, binaries, images, fonts, or package recipes, verify the exact source revision and the license that applies to the exact material. Preserve required notices and record modifications. See [the reuse policy](docs/REUSE_POLICY.md). Public availability is not permission to copy.

## Pull requests

Use the pull request template. Include a concise summary, test commands and results, compatibility impact, license/provenance notes, and screenshots for visual changes. Never claim a PS4 feature works unless it was tested on the stated hardware.
