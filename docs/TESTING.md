# Testing strategy

## Host-side checks

Run these from the repository root:

```sh
cmake -S . -B build -DPS4ARCH_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/ps4arch-check --model CUH-1000A --firmware 14.00 --southbridge aeolia
python3 tools/validate_upstreams.py
```

The compatibility CLI intentionally exits non-zero when the profile is not confirmed. That is expected for the current CUH-1000A / firmware 14.00 profile.

## Required PS4 hardware test record

No hardware test passes are claimed by the host-side test suite. A real-device test should record:

- CUH model, motherboard revision, and southbridge.
- Firmware and boot environment.
- Exact payload, kernel, initramfs, rootfs and driver package versions plus SHA-256 hashes.
- Boot success/failure and kernel logs.
- HDMI/display, OpenGL, Vulkan, storage, USB/controller, audio, Ethernet, Wi-Fi/Bluetooth, thermal/fan, restart and shutdown results.
- Tester, date, display resolution, peripherals, and reproducible steps.

## Safety requirements

- Start in read-only / dry-run mode.
- Never assume `/dev/sda` or another fixed path is the external drive.
- Display device model, size, filesystem, and mount state before any write.
- Never modify the PS4 internal drive by default.
- Do not launch a payload when the exact model/firmware/kernel combination is unknown or untested.
