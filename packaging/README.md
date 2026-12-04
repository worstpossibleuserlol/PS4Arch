# PS4Arch_ArchLinux.pkg packaging target

The requested future installable package filename is:

`PS4Arch_ArchLinux.pkg`

This is a packaging target only. The repository currently has no PS4-native application frontend, selected PS4 SDK/toolchain, ELF homebrew executable, or validated PKG packaging workflow. The host-side `ps4arch-driver-download` executable is **not** a PS4 application and must not be renamed to `.pkg`.

## What exists now

The current background-download feature builds a host-side CLI and C++ library. It downloads five pinned Liverpool/Neo x86_64 Arch graphics packages from their original upstream repository into a cache, verifies the exact sizes and Git blob object IDs, and stops there. It does not install those packages, modify an Arch root filesystem, or write to a console.

## What must exist before producing the PKG

A real `PS4Arch_ArchLinux.pkg` requires, at minimum:

- A PS4-native application and controller-driven frontend.
- A selected and legally usable PS4 development toolchain and SDK configuration.
- PS4-specific networking and background-task integration.
- A defined install destination and storage policy that never targets internal storage by default.
- Exact-model and firmware compatibility evidence for the bundled kernel, modules, graphics stack, initramfs, and boot path.
- A reproducible PKG build/signing workflow and a real-console installation test.

Until these exist, no installable package is produced or claimed.
