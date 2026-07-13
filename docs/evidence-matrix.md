# Evidence Matrix

This matrix separates what is verified, what is configured, and what is not verified.

| Area | Status | Evidence | Notes |
|---|---|---|---|
| Public C API | VERIFIED | `include/loxbudget.h` and repository tests | Current interface summary only; not a certification claim. |
| Core host builds | VERIFIED | CI build jobs and local build scripts | Covers supported host compilers in CI. |
| Adapter tests | VERIFIED | `test_microlog_adapter`, `test_microhealth_adapter`, `test_microconf_adapter`, `test_microbus_adapter`, `test_nvlog_adapter`, `test_loxguard_adapter` | Adapter coverage is integration evidence, not safety certification. |
| Single-header generation | CONFIGURED | `tools/amalgamate.py` and release packaging | Packaged artifact path exists. |
| CMake install/export | CONFIGURED | `CMakeLists.txt` install rules | Supported for consumers; still needs consumer-side validation. |
| Release workflow | CONFIGURED | `.github/workflows/release.yml` | Packages artifacts only. |
| `v1.0.0` release notes | VERIFIED | `releases/v1.0.0.md` | Historical snapshot of the first stable release. |
| `v1.0.0-rc1` release notes | VERIFIED | `releases/v1.0.0-rc1.md` | Historical RC snapshot only. |
| Production readiness | NOT VERIFIED | None | Must not be claimed without product-specific evidence. |
| Safety certification | NOT VERIFIED | None | Must not be claimed in docs or release notes. |

## Interpretation

- VERIFIED means the repo has concrete artifacts or test coverage for the item.
- CONFIGURED means the path exists, but the repo does not claim a proof stronger than wiring or packaging.
- NOT VERIFIED means the repo should not state the item as proven.
