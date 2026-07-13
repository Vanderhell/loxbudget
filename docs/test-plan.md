# Test Plan

This document describes verification scope for `loxbudget` releases and docs cleanup.

## Status labels

- VERIFIED: exercised by repository tests or CI jobs.
- CONFIGURED: present in the repo and wired into the build/release system, but not a proof of correctness by itself.
- NOT VERIFIED: not claimed by the repository as proven, certified, or production-ready.

## Current verification scope

- Core API smoke tests
- Adapter tests for microlog, microhealth, microconf, microbus, nvlog, and loxguard
- CMake build and install/export wiring
- Single-header generation
- Cross-build and sanitizer coverage in CI

## Recommended local commands

- `make test`
- `cmake -S . -B build && cmake --build build`
- `ctest --test-dir build --output-on-failure`
- `python3 tools/amalgamate.py`

## Release-oriented checks

- Confirm `CHANGELOG.md` has an `Unreleased` section for current work.
- Confirm `releases/v1.0.0.md` and `releases/v1.0.0-rc1.md` are treated as historical snapshots.
- Confirm `.github/workflows/release.yml` only packages artifacts and does not claim certification.

## NOT VERIFIED

- Production readiness on every target.
- Safety certification.
- Exhaustive hardware validation.
- Platform-specific porting correctness without a target review.
