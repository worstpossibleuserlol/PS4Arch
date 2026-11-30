# UI reuse audit

Reviewed on 2026-11-30.

Two additional PS4-related GUI repositories were checked:

| Project | License finding | Why it is not the PS4Arch frontend |
|---|---|---|
| [murums04/ps4-unfself-ui](https://github.com/murums04/ps4-unfself-ui) | Root LICENSE: GPL-3.0 | Qt/Python desktop app for a file conversion task; not an on-console boot manager. |
| [BenjaminFaal/ps4-remote-pkg-installer](https://github.com/BenjaminFaal/ps4-remote-pkg-installer) | Root LICENSE: GPL-3.0 | Java desktop application that controls a separate PS4 remote-package utility; not a PS4-resident UI. |

The licenses permit reuse subject to their conditions, but the platform and task mismatch makes direct transplantation a poor engineering choice. The frontend remains an adapter boundary until an actual PS4 homebrew UI source is found and audited.
