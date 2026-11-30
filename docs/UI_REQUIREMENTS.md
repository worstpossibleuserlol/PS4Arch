# PS4Arch UI requirements

The PS4 interface must feel like a finished console application, not a desktop settings window squeezed onto a television.

## Layout

- Native 16:9 landscape design with safe margins for TV overscan.
- Readable 10-foot typography and clear hierarchy.
- Controller-first navigation; all primary actions must work without a keyboard.
- Large focus states and visible selection; never rely on hover.
- Keep the main task visible without dense tables or tiny text.
- Consistent spacing, icon style, labels, dialogs, and back navigation.
- Avoid needless animation; transitions must remain responsive.

## Main screens

1. **Home:** console summary, Linux status, and the next safe action.
2. **Hardware:** model, firmware, southbridge, storage, GPU, network and input information, each with a source/status.
3. **Compatibility:** explicit Confirmed / Partial / Untested / Unknown / Incompatible result; no green success styling for unverified profiles.
4. **Components:** kernels, initramfs, rootfs images, graphics packages and their pinned versions/checksums.
5. **Boot:** final read-only preflight summary, then a separate launch confirmation.
6. **Logs:** filterable boot and diagnostic output.
7. **Settings:** display, input, language, update channel, and privacy-safe diagnostic export.

## Design system

- Dark neutral base with restrained accent color.
- One consistent icon family.
- Text contrast must meet accessible contrast expectations.
- Avoid fake progress values or simulated hardware status.
- Every status must distinguish detected, installed, working, failed, untested, and unavailable.

## Implementation status

This is a product specification only. No third-party UI implementation has been imported and no PS4 UI framework has been selected. The frontend adapter should be selected after the PS4 homebrew toolchain is verified.
