# PS4Arch

**PS4Arch is an open-source PlayStation 4 Linux manager project focused on making an existing, compatible Arch Linux environment easier to inspect, prepare, and launch.**

The purpose of this project is to bring useful parts of the PS4 Linux community ecosystem into one understandable application: hardware information, compatibility evidence, kernel and driver references, installation preparation, boot readiness checks, and a controller-friendly interface.

PS4Arch is intended to be an integration and management layer. It is **not** a new Linux distribution, a replacement for the PlayStation 4 system software, or a claim that every PS4 model can currently boot Linux.

> **Development status:** early foundation. The repository contains a host-side C++ core, a stable C ABI, six host-side language bindings, compatibility reporting, upstream metadata, documentation, and CI. A finished PS4 homebrew application, graphical frontend, installer, and verified Linux boot handoff have not been delivered yet.

---

## Project goals

PS4Arch aims to make the process of preparing and launching PS4 Linux less fragmented and less error-prone.

- **Identify hardware carefully.** Record the console model, firmware, southbridge family, and relevant device information. A model-family hint must not be presented as a confirmed hardware probe.
- **Show evidence, not guesses.** Compatibility results should distinguish confirmed, partial, experimental, untested, unknown, and incompatible states.
- **Reuse existing work responsibly.** Prefer maintained upstream kernels, distributions, driver packages, boot components, and tools rather than recreating them.
- **Track provenance.** Record the exact upstream repository, branch or commit, license findings, artifact version, checksum, and test evidence for every component considered for integration.
- **Keep launch checks conservative.** A matching filename is not proof that a kernel, initramfs, loader, or root filesystem belongs together.
- **Protect storage.** Make target-device identity visible and require explicit confirmation before any future write operation. The PS4 internal drive must never be selected by default.
- **Provide a polished TV experience.** The eventual interface should be 16:9, readable from a couch, consistent, responsive, and fully navigable with a controller.
- **Make failures diagnosable.** Provide useful status messages, logs, and recovery guidance instead of hiding errors behind a generic failure screen.

## Current repository contents

The default `main` branch contains the portable project foundation and the first integrated feature modules:

| Area | Current contents |
| --- | --- |
| Build system | CMake project using C++17 |
| Compatibility | Conservative host-side compatibility reporting |
| Hardware identification | CUH family reference lookup; not live console probing |
| Driver registry | Descriptive component catalog plus a download-only Arch graphics package cache; package installation remains disabled |
| Boot preflight | Pure fail-closed readiness evaluation; no payload or boot handoff |
| Controller navigation | Framework-independent screen-state reducer; no PS4 renderer yet |
| Storage safety | Non-destructive validation of proposed external targets; no disk I/O |
| CLI | `ps4arch-check` diagnostics and `ps4arch-driver-download` background package downloader |
| Configuration | Hardware profiles, upstream metadata, driver registry, and storage policy |
| Tests | Focused host-side tests for each portable core module |
| Language SDK | C ABI with C, Python, Rust, Go, C#, and TypeScript bindings |
| Automation | Core CI, multi-language tests, CodeQL analysis, and weekly Dependabot checks |
| Repository guidance | Contribution, security, issue, pull-request, and reuse policies |

The original feature branches remain available for focused history and independent development:

- [Hardware detection](https://github.com/worstpossibleuserlol/PS4Arch/tree/feature/hardware-detection)
- [Driver registry](https://github.com/worstpossibleuserlol/PS4Arch/tree/feature/driver-registry)
- [Boot preflight](https://github.com/worstpossibleuserlol/PS4Arch/tree/feature/boot-preflight)
- [Controller UI](https://github.com/worstpossibleuserlol/PS4Arch/tree/feature/controller-ui)
- [Storage safety](https://github.com/worstpossibleuserlol/PS4Arch/tree/feature/storage-safety)

The integrated modules are still host-side foundations. The background downloader caches selected PS4-patched Arch graphics packages but does not install them. This does not provide a native PS4 application, live hardware detection, disk operations, or a Linux boot handoff.

## Multi-language developer SDK

PS4Arch now exposes selected read-only core functionality through a stable C ABI. Developers can use the same native compatibility logic from **C, Python, Rust, Go, C#, and TypeScript**. The core itself remains C++.

These are host-side developer bindings. They do not bundle six interpreters into the PS4 application and do not imply that a host shared library can be loaded on PS4 Orbis.

The C ABI provides compatibility queries, conservative model-family identification, and an SDK version string. It does not install drivers, inspect or write disks, execute shell commands, send payloads, or launch Linux.

See [the SDK guide](docs/MULTILANGUAGE_SDK.md) and [binding examples](bindings/README.md) for build and test instructions.

## Background Arch graphics downloads

PS4Arch has one focused new feature: a background worker that fetches a fixed set of PS4-patched Arch Linux userspace graphics packages for the Liverpool/Neo x86_64 GPU family. It reports package progress, downloads to temporary files, checks expected sizes and pinned Git blob object IDs, and places only verified artifacts in a cache. It does not run pacman, install packages, modify a root filesystem, or write to a console drive.

Build the host-side downloader with libcurl and OpenSSL development files:

```sh
sudo apt-get install -y libcurl4-openssl-dev libssl-dev
cmake -S . -B build -DPS4ARCH_BUILD_TESTS=ON -DPS4ARCH_BUILD_DRIVER_DOWNLOADER=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Start a background download:

```sh
./build/ps4arch-driver-download --profile ps4-fat-liverpool --output ./PS4Arch-DriverCache
```

This profile selects the Liverpool/Neo graphics package family only. It is not proof that every PS4 Fat revision or its kernel/southbridge/boot chain works. See [the downloader documentation](docs/BACKGROUND_DRIVER_DOWNLOAD.md).

## Hardware and compatibility notes

The initial hardware profile used for development is:

| Field | Known value |
| --- | --- |
| Console | PlayStation 4 Fat |
| Model | CUH-1000A |
| Southbridge family | Aeolia |
| Firmware | 14.00 |
| PS4Arch Linux boot status | **Untested / not launch-ready** |

The reviewed community evidence does not establish a confirmed Linux boot combination for this exact model and firmware.

The current Linux psX project describes PS4 Linux 7.2.11 work tested on one Baikal B1 PS4 Slim and marks Aeolia results as untested in its compatibility table. The X-F1REBALL-X Arch Linux distribution guide also marks CUH-10xx/Aeolia as untested and documents its loader support through firmware 13.52. Another kernel fork lists some Aeolia models as candidates, but that is not proof for CUH-1000A on firmware 14.00.

For that reason, **PS4Arch must not label this console profile as supported or launch-ready**. A future confirmed result must include the exact console model and board revision, firmware, boot method, loader, kernel build, matching initramfs, root filesystem, checksums, and real-device test results.

See [Hardware Compatibility](docs/HARDWARE_COMPATIBILITY.md) and [the upstream audit](docs/UPSTREAM_AUDIT.md) for the recorded evidence and limitations.

## Planned architecture

The project is organized into separate layers so that one upstream component can be changed without rewriting the rest of the application.

1. **Frontend:** the eventual PS4 homebrew interface. It will present hardware status, components, compatibility, logs, settings, and launch readiness.
2. **Application controller:** coordinates navigation and requests to core services.
3. **Portable core:** contains compatibility rules, metadata validation, and safe preflight logic that can be unit-tested on a normal computer.
4. **Platform adapters:** future integrations for PS4 hardware information, input, process handoff, and platform-specific logs.
5. **Upstream component registry:** records candidate kernels, initramfs files, root filesystems, graphics packages, and boot tools.
6. **Artifact verification:** checks pinned versions and cryptographic hashes before an artifact can be used.
7. **Boot handoff:** a future platform-specific adapter. It is not implemented by the current host-side CLI.

The core must not invoke shell commands by concatenating user input. Platform-specific actions should be isolated behind small interfaces and tested separately from the UI.

## Build the host-side project

The current portable code is intended to build on a development computer. It is **not** a PS4 ELF, a Linux boot payload, or an installable PS4 PKG.

### Requirements

- CMake 3.16 or newer
- A C11 compiler and a C++17 compiler
- libcurl and OpenSSL Crypto development files to build the background downloader
- Python 3 for upstream metadata validation
- For all binding tests: a Rust toolchain, Go, .NET 10, and Node.js 24/npm

### Configure and build

```sh
cmake -S . -B build -DPS4ARCH_BUILD_TESTS=ON
cmake --build build --parallel
```

### Run automated tests

```sh
ctest --test-dir build --output-on-failure
```

### Validate the source registry

```sh
python3 tools/validate_upstreams.py
```

### Run a compatibility report

```sh
./build/ps4arch-check --model CUH-1000A --firmware 14.00 --southbridge aeolia
```

The example should report the profile as untested and deny launch readiness. A non-zero result for an unverified profile is intentional; it is not evidence that the build is broken.

GitHub Actions runs the host-side configure, build, test, and metadata-validation steps. Passing CI does **not** prove that PS4Arch boots on a console.

## Upstream projects and reuse

PS4Arch is built around the idea of reusing community work where appropriate. The project registry currently records research references for:

- [X-F1REBALL-X/PS4-Linux](https://github.com/X-F1REBALL-X/PS4-Linux) — an Arch Linux and KDE Plasma distribution reference.
- [meerzulee/linux-psx](https://github.com/meerzulee/linux-psx) — PS4 kernel work, graphics integration, diagnostics, and hardware test records.
- [danyboy666/ps4-linux-12xx](https://github.com/danyboy666/ps4-linux-12xx) — kernel fork and model-specific fixes.
- [7coil/archlinux-on-ps4](https://github.com/7coil/archlinux-on-ps4) — Arch root filesystem generation reference.
- [Hakkuraifu/PS4Linux-Documentation](https://github.com/Hakkuraifu/PS4Linux-Documentation) — historical PS4 Linux documentation.
- [Hakkuraifu/PS4Linux-ArchDrivers](https://github.com/Hakkuraifu/PS4Linux-ArchDrivers) — historical Arch driver package reference.
- [DionKill/ps4-video-archlinux](https://github.com/DionKill/ps4-video-archlinux) — PS4-patched Arch graphics package recipes.
- [Koromix/koffi](https://github.com/Koromix/koffi) — MIT-licensed Node.js C FFI dependency used by the TypeScript binding.

These repositories are **references, not bundled dependencies**. No complete upstream repository, kernel, driver binary, firmware blob, root filesystem image, or payload is included simply because it is publicly visible on GitHub.

Before importing any component, check the exact files and revision, applicable license, copyright notices, dependencies, build process, security, hardware support, and redistribution conditions. A repository with no applicable license is not automatically available for copying. See [Reuse Policy](docs/REUSE_POLICY.md).

## Design requirements

The future PS4 interface should follow these principles:

- Native 16:9 landscape layout with safe margins for television overscan.
- Clear typography readable at normal television viewing distance.
- Controller-first navigation with visible focus states.
- Consistent spacing, icons, labels, dialogs, and back navigation.
- Minimal, purposeful animation; no sluggish transitions.
- Clear distinction between detected, installed, working, failed, untested, unknown, and unavailable.
- No fake progress bars, fabricated hardware readings, or success indicators for unverified operations.
- Destructive actions must show the exact target and require a separate confirmation.

The UI should feel like a carefully designed console application, not a desktop control panel squeezed onto a television.

## Safety and reliability

PS4Arch is intended to reduce risk, not encourage blind experimentation.

- Do not assume a kernel is correct because its filename mentions Aeolia, Belize, or Baikal.
- Do not mix a kernel and initramfs unless their pairing is documented and tested.
- Do not treat a successful test on one CUH revision or firmware as proof for another.
- Do not write to the console's internal storage by default.
- Do not automatically select a drive based on a fixed device path.
- Do not bundle binaries without checking their source, checksum, and redistribution permissions.
- Keep unverified boot actions disabled until the exact compatibility requirements are met.

The requested future PS4 package filename is `PS4Arch_ArchLinux.pkg`; it is not generated yet because the repository does not have a PS4-native frontend, selected PS4 SDK/toolchain, or validated PKG packaging pipeline. See [the packaging status](packaging/README.md).

The project does not provide a warranty that any Linux image or payload will work with a particular console.

## Contributing

Useful contributions include reproducible hardware test reports, corrections to upstream references, license findings, build-system improvements, compatibility tests, documentation fixes, and small independently testable core changes.

When submitting hardware evidence, include the exact CUH model, board or southbridge revision when known, firmware, kernel and initramfs versions, artifact hashes, connected peripherals, observed result, and relevant logs. Clearly label failed, partial, and untested results. Do not turn an unverified report into a general compatibility claim.

## Project status

PS4Arch is an early-stage project. The host-side foundation and research registry are available, but the finished PS4 homebrew application, native controller UI, hardware adapters, artifact installer, and confirmed Linux boot workflow remain future work.

**The next engineering goal is to turn the separate core modules into a coherent, testable application architecture while continuing to verify upstream compatibility.**

## License

Original PS4Arch code and documentation are released under the [MIT License](LICENSE).

This license applies only to material authored for this repository. Third-party projects, packages, drivers, kernels, firmware, payloads, images, and other assets remain under their own licenses and copyright terms. Their permissions must be checked individually before redistribution.
