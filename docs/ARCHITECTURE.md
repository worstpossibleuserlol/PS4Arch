# PS4Arch architecture

## Design objective

PS4Arch is a manager/launcher around existing PS4 Linux components. It must not rebuild a Linux distribution, kernel, graphics stack, or boot chain when a maintained upstream already provides that work.

## Layers

1. **PS4 frontend (planned):** controller-first homebrew interface. The UI framework and PS4 SDK/toolchain are not selected yet.
2. **Application controller (planned):** routes UI actions to core services and displays structured results.
3. **Portable core (initial implementation):** model/southbridge parsing and conservative compatibility reporting. This layer builds on a normal development computer.
4. **Platform adapters (not implemented):** console information, payload handoff, process status, logs, and storage inspection. Adapters must be isolated from the UI.
5. **Upstream artifacts (reference-only):** kernels, initramfs files, Arch root filesystems, Mesa packages, and payloads. Each artifact needs an exact source, version, checksum, license, and hardware/firmware test record.

## Component boundaries

- The compatibility engine must never infer that a kernel is suitable from its filename.
- The boot adapter must receive a fully resolved compatibility result and must refuse an unverified profile by default.
- The driver registry describes components and evidence; it does not claim to install drivers by itself.
- The installer must show the target device and planned changes before writing. Destructive operations require an explicit target and a second confirmation.
- No UI code may invoke shell commands by concatenating user input.

## Proposed flow

```text
PS4Arch UI
   |
   v
Application Controller
   |
   +--> Hardware Profile Adapter
   |
   +--> Compatibility Engine
   |
   +--> Driver / Artifact Registry
   |
   +--> Non-destructive Preflight
   |
   +--> Boot Adapter (only after exact compatibility is confirmed)
```

## Current implementation

The repository currently contains a host-side C++17 compatibility library, a CLI diagnostic, tests, source metadata, and a CI workflow. It does not yet contain a PS4 executable, homebrew SDK integration, Linux boot payload, installer, or graphical interface.
