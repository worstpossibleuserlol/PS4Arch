# Hardware test reports

Store reproducible, factual test reports here. A host CI result belongs in the GitHub Actions checks; it is not a PS4 hardware test.

Each report should state:

- Exact CUH model and board/southbridge revision when known.
- Firmware and boot environment.
- Date, test setup, display, and connected peripherals.
- Exact loader, kernel, initramfs, root filesystem, and driver/package versions.
- SHA-256 hashes for the tested artifacts.
- Test steps and expected result.
- Observed result, including failures and partial results.
- Relevant logs with private information removed.
- Evidence level: confirmed, partial, experimental, untested, unknown, or incompatible.

Do not convert a test on one model or firmware into a compatibility claim for another. Never publish console serial numbers, account details, tokens, or other sensitive information.
