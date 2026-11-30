# Documentation index

## Project-wide references

- [Architecture](ARCHITECTURE.md)
- [Hardware compatibility](HARDWARE_COMPATIBILITY.md)
- [Upstream audit](UPSTREAM_AUDIT.md)
- [Third-party reuse policy](REUSE_POLICY.md)
- [Testing strategy](TESTING.md)
- [UI requirements](UI_REQUIREMENTS.md)
- [Boot flow](BOOT_FLOW.md)
- [Project roadmap](ROADMAP.md)

## This branch: Boot preflight

- [Boot preflight details](BOOT_PREFLIGHT.md)

The preflight logic is a conservative host-side gate. It does not send a payload, boot Linux, or verify a real artifact unless a platform adapter performs that verification.

## Contribution and evidence

Use the repository's contributor guidance and pull-request template. Keep host test results separate from real-console hardware evidence. Update this index when adding, moving, or renaming documentation.
