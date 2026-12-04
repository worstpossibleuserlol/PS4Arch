# Driver registry

This branch adds a descriptive driver catalog and one background package-download feature.

The catalog separates the existence of a driver/project from proof that the complete stack works on a particular console. It covers:

- PS4 kernel and southbridge support.
- AMD graphics and Mesa.
- HDMI/display.
- SATA/AHCI and USB storage.
- DualShock 4 USB input.
- HDMI audio.
- Ethernet and model-specific Wi-Fi.
- Bluetooth.
- Thermal monitoring and fan control.

## Background package downloads

PS4Arch can download a pinned set of PS4-patched Arch Linux userspace graphics packages for the Liverpool/Neo x86_64 GPU family. The download runs on a background worker, reports progress, verifies expected size and pinned Git-blob SHA-1, and stores verified packages in a cache.

This is not a kernel-driver installer. The downloader does not run pacman, install packages, modify a root filesystem, or write to a PS4 drive. The upstream package repository has no root license file on the reviewed commit, so PS4Arch downloads the published artifacts directly and does not copy or re-host its package source or binaries.

The profile does not certify every PS4 Fat revision. Aeolia and Belize hardware/kernel/boot combinations remain untested in the reviewed evidence; CUH-1000A / Aeolia / firmware 14.00 remains untested and not launch-ready.

See [Background Arch graphics package downloader](BACKGROUND_DRIVER_DOWNLOAD.md) for build commands, exact upstream pin, package list, verification rules, and limitations.
