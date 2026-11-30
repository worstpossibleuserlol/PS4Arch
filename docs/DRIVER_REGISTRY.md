# Driver registry

This branch adds a descriptive driver catalog for the PS4Arch hardware screen.

It separates the existence of a driver/project from proof that the driver's complete stack works on a particular console. The registry currently covers:

- PS4 kernel and southbridge support.
- AMD graphics and Mesa.
- HDMI/display.
- SATA/AHCI and USB storage.
- DualShock 4 USB input.
- HDMI audio.
- Ethernet and model-specific Wi-Fi.
- Bluetooth.
- Thermal monitoring and fan control.

Every entry is currently non-installable. The catalog is not a package installer and does not download binaries. A future installer must require a pinned source, checksum, license approval, matching kernel ABI, exact hardware evidence, and a rollback plan.
