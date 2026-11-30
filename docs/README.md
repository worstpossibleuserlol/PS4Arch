# Documentation index

## Project overview

- [Architecture](ARCHITECTURE.md)
- [Roadmap](ROADMAP.md)
- [Hardware compatibility](HARDWARE_COMPATIBILITY.md)
- [Upstream audit](UPSTREAM_AUDIT.md)
- [Third-party reuse policy](REUSE_POLICY.md)

## Portable core modules

- [Model identification](MODEL_DETECTION.md)
- [Driver registry](DRIVER_REGISTRY.md)
- [Background Arch graphics package downloader](BACKGROUND_DRIVER_DOWNLOAD.md)
- [Boot preflight](BOOT_PREFLIGHT.md)
- [Storage safety](STORAGE_SAFETY.md)
- [Integration review](INTEGRATION_REVIEW.md)

## Developer SDK

- [Multi-language SDK design](MULTILANGUAGE_SDK.md)
- [Language branch workflow](SDK_BRANCHING.md)
- [Binding examples and language workspaces](../bindings/README.md)

## Interface and testing

- [UI requirements](UI_REQUIREMENTS.md)
- [UI reuse audit](UI_REUSE_AUDIT.md)
- [Frontend overview](../frontend/README.md)
- [Screen flow](../frontend/SCREEN_FLOW.md)
- [Controller navigation](../frontend/CONTROLLER_NAVIGATION.md)
- [Testing strategy](TESTING.md)
- [Test directory guide](../tests/README.md)
- [Hardware test report guide](test-reports/README.md)
- [Architecture decision records](decisions/README.md)

The core modules are host-side logic only. Their presence does not imply a working PS4 graphical application, live hardware probe, driver installer, disk writer, or boot adapter.
