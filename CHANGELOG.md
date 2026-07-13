# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and this project follows semantic versioning once `v1.0.0` is released.

Status note:

- `Unreleased` is the current work-in-progress line.
- `1.0.0` and `1.0.0-rc1` are historical release snapshots.
- This file is a change log, not a certification record.

## [Unreleased]

No unreleased changes yet.

## [1.0.1] - 2026-07-13

### Added

- Release snapshot and release notes for the `v1.0.1` tag.

### Changed

- Clarified the current `Unreleased` line versus historical release snapshots in the README and docs.
- Added release-focused documentation for handoff, test scope, evidence mapping, and cookbook-style usage notes.
- Fixed rate-window accounting and cross-build warning regressions in `src/loxbudget_core.c`.
- Hardened the microhealth adapter/test contract and aligned clang-format / cppcheck wrapping.

## [1.0.0] - 2026-05-15

### Added

- Stable public C API for deterministic admission control in embedded firmware.
- Host-side calibration export and reporting workflow.
- Optional adapters for microlog, microhealth, microconf, microbus, nvlog, and loxguard.
- Generated single-header distribution with CI validation against core and adapter tests.
- CMake install/export support for downstream consumers.
- Expanded CI coverage across GCC, Clang, sanitizers, fuzz smoke, cross-compilation, coverage, and footprint checks.

### Changed

- Release-facing documentation, policy files, and workflow dependencies were tightened for the first stable release.

## [1.0.0-rc1] - 2026-05-10

### Added

- Host-side calibration export and reporting workflow.
- Optional adapters for microlog, microhealth, microconf, microbus, nvlog, and loxguard.
- Generated single-header distribution with CI validation against core and adapter tests.
- Expanded CI coverage across GCC, Clang, sanitizers, fuzz smoke, cross-compilation, coverage, and footprint checks.

### Changed

- Public API marked as intended to be stable for the final `v1.0.0` release.
- Release-candidate documentation aligned around integration feedback and validation before final release.

## [0.3.0]

### Added

- Rate windows and lifetime budget enforcement.
- Integration demos and CI jobs for scenario coverage.

## [0.2.0]

### Added

- Audit-focused examples and documentation updates.

## [0.1.0]

### Added

- Initial core API: `init`, `config`, `check`, `enter`, and `leave`.
