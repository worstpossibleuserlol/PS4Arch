# PS4Arch

**PS4Arch** is a PlayStation 4 Linux manager project focused on making an existing, compatible Arch Linux environment easier to inspect, prepare, and launch.

The project is being built as an integration layer around established community work—not as a new Linux distribution or a replacement for the PS4 system software.

## Current state

- Project skeleton and host-side compatibility core are being established.
- Upstream projects are recorded in [the source audit](docs/UPSTREAM_AUDIT.md).
- Reuse is limited to sources with verified permission and compatible terms.
- The exact **CUH-1000A / Aeolia / firmware 14.00** combination is **not verified**.
- There is no PS4-ready executable or confirmed boot path in this repository yet.

## Project goals

1. Identify the console model and relevant hardware accurately.
2. Report driver, kernel, loader, and image compatibility without guessing.
3. Keep upstream components replaceable and track their provenance.
4. Provide a clear, controller-friendly PS4 application UI.
5. Run a non-destructive preflight before any Linux launch or storage operation.
6. Make failures understandable through logs and recovery guidance.

## Architecture

- **Frontend:** a PS4 homebrew UI adapter (toolchain/framework selection is still open).
- **Core:** portable C++ compatibility reporting and readiness checks, developed on dedicated feature branches.
- **Upstream registry:** pinned source references, license findings, and integration status.
- **Adapters:** separate interfaces for hardware information, boot handoff, and installation.
- **Linux payloads:** externally sourced artifacts; never assumed compatible just because they exist.

## Build the host-side core

Requirements: CMake 3.16+ and a C++17 compiler.

```sh
cmake -S . -B build -DPS4ARCH_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
python3 tools/validate_upstreams.py
```

Run the compatibility report for the known test profile:

```sh
./build/ps4arch-check --model CUH-1000A --firmware 14.00 --southbridge aeolia
```

This command is a host-side planning/diagnostic utility. It does not detect or modify a real PS4.

## Important compatibility warning

The current upstream evidence does not establish a working Linux boot path for CUH-1000A on firmware 14.00. The recent Linux psX project marks Aeolia as untested in its PS4 status table. The X-F1REBALL-X distribution guide also marks CUH-10xx/Aeolia as untested and documents a loader range ending at firmware 13.52. See [the compatibility notes](docs/HARDWARE_COMPATIBILITY.md).

**Do not treat a candidate kernel, image, or payload as safe to launch until the exact model, firmware, southbridge, and matching artifacts have been tested and recorded.**

## Development branches

The work is split into focused branches so changes can be reviewed independently:

- [Hardware detection](../../tree/feature/hardware-detection) — conservative CUH model-family lookup.
- [Driver registry](../../tree/feature/driver-registry) — PS4 driver inventory and evidence states; no automatic driver installation.
- [Boot preflight](../../tree/feature/boot-preflight) — fail-closed readiness checks for compatibility, matched artifacts, checksums, storage, and user confirmation.
- [Controller UI](../../tree/feature/controller-ui) — framework-independent navigation state and TV/controller UI contract.
- [Storage safety](../../tree/feature/storage-safety) — non-destructive checks for explicit external storage selection.

These feature branches are separate from `main`; they have not been merged into it.

## Reuse and attribution

See:
- [Upstream source audit](docs/UPSTREAM_AUDIT.md)
- [Reuse and license policy](docs/REUSE_POLICY.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Testing plan](docs/TESTING.md)

No external repository has been copied wholesale into PS4Arch. References are not vendored code. A missing repository license is not permission to copy.

## Project license

PS4Arch's own outbound license has not been selected yet. Until one is added, do not assume third parties have permission to redistribute this repository's code.
