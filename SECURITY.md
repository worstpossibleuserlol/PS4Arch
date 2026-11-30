# Security Policy

## Scope

This policy covers security issues in original PS4Arch code, repository automation, configuration handling, and future integrations maintained in this repository.

Third-party projects retain their own security policies. A vulnerability in an upstream dependency should also be reported to that project's maintainers.

## Reporting a vulnerability

Please do not publish exploitable vulnerability details in a public issue or pull request.

Use GitHub's **Report a vulnerability** flow in the repository Security tab when private vulnerability reporting is available. If that option is not enabled, contact the repository owner through their GitHub profile and ask for a private reporting channel before sending technical details.

Include the affected commit or version, impact, reproduction conditions, and a safe proof of the issue. Do not include personal data, console account credentials, tokens, or private keys.

## Current project limitations

PS4Arch is early-stage. The host-side tests do not validate PS4 boot payloads, kernel behavior, device writes, or console security boundaries. Do not treat a passing CI run as a security certification or hardware validation.

The project does not promise a response time or a supported release cadence at this stage.
