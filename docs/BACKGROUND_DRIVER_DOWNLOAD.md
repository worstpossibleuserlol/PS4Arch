# Background Arch graphics package downloader

## Feature

PS4Arch can queue a fixed set of PS4-patched Arch Linux graphics packages and download them on a background worker. The host-side downloader reports per-package progress, writes to temporary `.part` files, checks the exact expected byte size and GitHub Git-blob SHA-1, then atomically moves verified files into a cache directory.

It downloads directly from a pinned upstream revision. No package source or binary is copied into this repository, mirrored, or republished.

## Upstream source and pinned artifacts

Source: [DionKill/ps4-video-archlinux](https://github.com/DionKill/ps4-video-archlinux)

Pinned commit: `051e0e5e0e4cf53a3806d7fb5c57e43111a1fbf4`

The upstream README describes PS4-patched Mesa, libdrm, and X.Org AMDGPU packages for the PS4/Pro Liverpool/Neo GPU family. The downloaded package set is x86_64 and contains:

| Package | Purpose |
| --- | --- |
| `libdrm-ps4` | userspace DRM library |
| `mesa-ps4` | Mesa userspace graphics stack |
| `xf86-video-amdgpu-ps4` | X.Org AMDGPU userspace display driver |
| `lib32-libdrm-ps4` | 32-bit libdrm compatibility |
| `lib32-mesa-ps4` | 32-bit Mesa compatibility |

The manifest pins each file name, byte count, and Git blob object ID. These IDs are used as integrity checks against the pinned GitHub repository tree. They are **not** PGP signatures and do not authenticate the upstream publisher. The checked upstream commit is unsigned.

The upstream repository has no root license file on the checked revision. PS4Arch therefore downloads the existing public package artifacts directly and does not copy or re-host the upstream package recipes, patches, or binaries. Check upstream package notices and redistribution terms before mirroring or redistributing anything.

## Build requirements

The downloader is a host-side C++17 target and requires:

- CMake 3.16 or newer
- C11 and C++17 compilers
- libcurl development files
- OpenSSL Crypto development files
- Threads support

On Ubuntu/Debian:

```sh
sudo apt-get install -y libcurl4-openssl-dev libssl-dev
cmake -S . -B build -DPS4ARCH_BUILD_TESTS=ON -DPS4ARCH_BUILD_DRIVER_DOWNLOADER=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Run

```sh
./build/ps4arch-driver-download \
  --profile ps4-fat-liverpool \
  --output ./PS4Arch-DriverCache
```

The download runs in a background worker while the CLI reports status. The files are cached only. The program does not call pacman, install packages, execute shell commands, alter an Arch root filesystem, or write to a console drive.

The C++ API is in `core/include/ps4arch/background_driver_download.hpp`. It is intended to be called by a future frontend so that downloads can continue without blocking UI input. The repository currently has no PS4-native frontend or PS4 SDK build target, so this is a host-side reference/validation implementation, not a PS4-native background service.

## Hardware compatibility boundary

The profile name `ps4-fat-liverpool` selects the x86_64 Liverpool/Neo **userspace graphics package family only**. It does not certify every PS4 Fat motherboard or southbridge.

- PS4 Fat CUH-10xx / CUH-11xx Aeolia remains untested in the reviewed upstream compatibility tables.
- PS4 Fat CUH-12xx Belize is also not generally validated by the cited distribution table.
- The current Linux psX status evidence identifies a Baikal B1 PS4 Slim as its tested target and leaves Aeolia untested.
- The user's CUH-1000A / Aeolia / firmware 14.00 combination has no confirmed boot test in the reviewed evidence.

A matching GPU family and userspace package set is not a verified kernel module, kernel configuration, firmware, bootloader, initramfs, root filesystem, HDMI path, or working Linux boot. The package downloader deliberately does not change PS4Arch's fail-closed launch compatibility result.

## Safety and behavior

- HTTPS only, with certificate and host verification enabled.
- Redirects are restricted to HTTPS and the final URL must equal the pinned upstream URL.
- Each artifact is written to a temporary file and rejected on a size or Git-blob hash mismatch.
- A partially downloaded or checksum-failing artifact is removed.
- Existing cache files are reused only after their size and Git-blob hash are checked again.
- No installation, root filesystem modification, firmware operation, disk write, kernel selection, or boot handoff is performed.
- Upstream's optional package-signature configuration is not adopted by PS4Arch. A Git blob hash is an integrity comparison, not a publisher signature.

## PS4 package status

The requested future package filename is `PS4Arch_ArchLinux.pkg`. It is **not built by this feature**. This repository still has no PS4-native application frontend, selected PS4 SDK/toolchain, or validated PS4 PKG packaging pipeline. Renaming a host executable or an archive to a `.pkg` file would not create an installable PlayStation 4 package.
