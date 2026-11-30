# Hardware compatibility status

Last reviewed: 2026-11-30.

## User's console profile

| Field | Value |
|---|---|
| Console | PS4 Fat |
| Model | CUH-1000A |
| Southbridge family | Aeolia |
| Firmware | 14.00 |
| PS4Arch status | **Untested / not launch-ready** |

## Evidence reviewed

### X-F1REBALL-X/PS4-Linux

The project provides an Arch Linux + KDE Plasma image and prebuilt artifacts. Its README says the tested consoles are CUH-7116B and CUH-2116A on firmware 13.52 with GoldHEN. It marks CUH-10xx/Aeolia as untested and says its loader supports firmware 5.05–13.52. Its model table and accompanying prose contain a kernel-selection statement that should not be treated as authoritative for Aeolia until confirmed by the maintainers and actual tests.

### meerzulee/linux-psx

The current README describes Linux 7.2.11 PS4 work as locally tested on one Baikal B1 Slim. Its table marks Aeolia results as untested, including kernel boot, graphics, Vulkan, UVD, Ethernet, storage, Wi-Fi/Bluetooth, audio, thermal/fan, and power behavior.

### danyboy666/ps4-linux-12xx

The reviewed branch README lists some Aeolia models with a 6.15.4 kernel candidate, including CUH-1003 and CUH-1004A. This does not prove CUH-1000A support, firmware 14.00 support, or a working matching loader/initramfs combination. The repository's root LICENSE file was not found on the checked branch, so code reuse is blocked pending permission review.

## Decision

PS4Arch must report **untested** for CUH-1000A / Aeolia / 14.00. Do not download, select, or launch a kernel automatically for this profile.

A future test record must identify at least:

- Exact CUH model and motherboard/southbridge revision.
- Firmware version and the exact boot method/payload version.
- Kernel commit, build configuration, and checksum.
- Matching initramfs commit/version and checksum.
- Root filesystem image and checksum.
- Successful boot evidence and separate results for HDMI, GPU acceleration, storage, USB, controller, audio, network, Wi-Fi/Bluetooth, fan/thermal monitoring, reboot, and shutdown.

A pass on one model or firmware must not be generalized to another.
