# Project roadmap

This roadmap describes engineering stages, not delivery dates. Items remain planned until implementation and verification are present in the repository.

## Stage 1 — Portable foundation

- [x] Host-side C++17 project and CMake build.
- [x] Initial compatibility reporting and upstream metadata.
- [x] Automated host build, test, and metadata-validation workflow.
- [ ] Consolidate feature branches only after review and interface alignment.

## Stage 2 — Testable subsystem modules

- [ ] Keep hardware, driver, boot-preflight, controller-navigation, and storage-safety logic independently testable.
- [ ] Document module inputs, outputs, failure states, and unsupported assumptions.
- [ ] Add negative tests for missing, mismatched, malformed, and unverified data.
- [ ] Record exact upstream provenance for every candidate artifact.

## Stage 3 — Application integration

- [ ] Define stable application-service interfaces.
- [ ] Add structured logging and consistent error/result types.
- [ ] Select a PS4 homebrew toolchain and UI framework only after a feasibility review.
- [ ] Integrate a controller-first 16:9 interface.

## Stage 4 — Platform adapters and validation

- [ ] Implement platform-specific hardware information and input adapters.
- [ ] Keep boot handoff and storage operations disabled until their safety gates are implemented and reviewed.
- [ ] Test on exact console model and firmware combinations.
- [ ] Publish reproducible hardware reports with artifact hashes and logs.

## Stage 5 — Release readiness

- [ ] Complete license and provenance review for all bundled components.
- [ ] Document installation, recovery, rollback, and known limitations.
- [ ] Require passing CI and reviewed hardware evidence for every advertised supported configuration.

## Current limitation

Passing host-side CI does not demonstrate that PS4Arch runs on a PS4 or that any Linux image boots on a particular console.
