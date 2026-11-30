# Screen flow

## Primary navigation

- **Home:** console profile, Linux installation status, recent events, next safe action.
- **Hardware:** detected model, firmware, southbridge, GPU, storage, network and controller.
- **Compatibility:** exact-profile result and evidence links.
- **Components:** kernel, initramfs, root filesystem, driver packages, checksums and licenses.
- **Boot:** read-only preflight summary and a separate final confirmation.
- **Logs:** application events, platform diagnostics, boot result and export.
- **Settings:** input, display, language, privacy, updates and support information.

## Error presentation

Every status is textual as well as visual:
- Detected
- Installed
- Working
- Failed
- Untested
- Unknown
- Unavailable

Do not show fake percentages or animated installation progress when no operation is actually running.
