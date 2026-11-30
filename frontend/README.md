# Frontend adapter

This folder defines the planned PS4-facing interface boundary. A native renderer has not been selected or imported yet.

The portable core emits screen state and readiness results. The renderer must:
- display only status supplied by the core/platform adapter;
- support controller-only operation;
- keep 16:9 TV safe margins and large readable text;
- expose errors and evidence rather than hiding warnings;
- never enable launch controls while compatibility is untested.

The initial UI research found desktop apps, not a suitable PS4 homebrew UI:
- [murums04/ps4-unfself-ui](https://github.com/murums04/ps4-unfself-ui) — Qt/Python desktop utility; README says GPL-3.0. It converts input files and is not a PS4 on-console frontend.
- [BenjaminFaal/ps4-remote-pkg-installer](https://github.com/BenjaminFaal/ps4-remote-pkg-installer) — Java desktop remote installer; root LICENSE is GPL-3.0. Its interface and workflows are for a desktop host, not a Linux boot manager running on PS4.

Neither UI is transplanted into PS4Arch. Their code and assets remain outside this repository.
