# Boot flow and launch contract

This is the planned integration contract. It is not a boot exploit, payload, or working launcher.

## Expected sequence

1. Start PS4Arch as a homebrew application in an already-supported environment.
2. Read available console information through a platform adapter.
3. Match the profile to an exact, versioned compatibility record.
4. Verify the selected loader, kernel, initramfs, rootfs and required driver set.
5. Verify checksums and required files.
6. Show the user the exact model, firmware, artifact versions, target storage and warnings.
7. Allow launch only when the exact combination has a confirmed test record and all required artifacts pass validation.
8. Record the handoff result and expose recovery/log information when control returns.

## Refusal conditions

The launch action must remain disabled when any of these apply:

- Southbridge is unknown or inconsistent with the model.
- Exact firmware/model compatibility has not been tested.
- Kernel and initramfs are not a known matched pair.
- Artifact checksums are missing or fail.
- Required storage is missing or cannot be identified safely.
- A source or redistribution permission check is unresolved for a bundled artifact.

## Return/recovery

The application should not assume that it can remain resident while Linux runs. The platform adapter must document the actual control-transfer behavior, and the UI must explain how the user returns to PS4Arch/Orbis before claiming that return-to-app is supported.
