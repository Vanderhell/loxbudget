# Cookbook

Practical usage notes for `loxbudget`.

This page is a recipe collection, not a certification record and not a production-readiness claim.

## Status

- VERIFIED: the repository has tests or build coverage for the path.
- CONFIGURED: the path exists in the repo or CI, but the page itself does not prove correctness.
- NOT VERIFIED: the repository does not claim this as proven, certified, or production-ready.

## Recipe: basic host build

- Configure a build directory with CMake.
- Build the library and test targets.
- Run `ctest` against the same build tree.

Example:

```sh
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Status: VERIFIED by the repository build and test wiring.

## Recipe: add a platform port

- Provide a monotonic `now_ms` source.
- Provide bounded critical section enter/exit hooks.
- Decide whether the permissive default HAL is only for bring-up or host tests.

Status: CONFIGURED by the HAL interface and porting guide.

## Recipe: prepare a release snapshot

- Keep `CHANGELOG.md` focused on the current `Unreleased` line and historical entries.
- Keep `releases/v1.0.0.md` and `releases/v1.0.0-rc1.md` as historical snapshots.
- Ensure `.github/workflows/release.yml` only packages artifacts and does not claim certification.

Status: CONFIGURED for packaging and documentation hygiene.

## NOT VERIFIED

- Production readiness on all targets.
- Safety certification.
- Hardware validation beyond the evidence recorded in this repository.
