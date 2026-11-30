# Boot preflight gate

This branch adds a pure, non-destructive boot readiness evaluator.

## Required gates

A launch can be considered only when all of the following are true:

- The compatibility engine has an exact confirmed record for the model and firmware.
- Loader, kernel, initramfs and rootfs identifiers are pinned.
- Kernel, initramfs and rootfs SHA-256 values are each exactly 64 hexadecimal characters.
- A separate artifact adapter has actually computed and verified those checksums.
- The kernel and initramfs have been tested as a matching pair.
- A successful test exists for the exact hardware/firmware combination.
- An external storage target has been explicitly identified.
- The user has reviewed and confirmed the final launch summary.

Any missing condition creates a blocker. The core checks checksum formatting, but the cryptographic calculation and comparison must be performed by a future artifact adapter. The evaluator never sends a payload, invokes a shell, writes a disk, or launches Linux. Those actions require a separate platform adapter and additional tests.

For the current CUH-1000A / Aeolia / firmware 14.00 profile, compatibility is still untested, so this gate must deny launch.
