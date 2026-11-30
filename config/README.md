# Configuration and reference data

Files in this directory are machine-readable project data, not proof that a component is installed or working.

## Rules

- Keep JSON valid and use stable, descriptive keys.
- Document the meaning and allowed values of each field.
- Separate observed facts from assumptions and candidate values.
- Represent unknown or untested information as unknown; do not silently fill it with a guessed default.
- Pin upstream references to an exact commit or immutable release where possible.
- Record license status and verification notes for third-party components.
- Never place secrets, personal data, private keys, or access tokens in tracked configuration.
- Do not use a configuration entry alone to enable an unverified boot or destructive storage operation.

Validate configuration changes with the repository's available tests and metadata validators.
