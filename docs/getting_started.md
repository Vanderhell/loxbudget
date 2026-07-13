# Getting Started

## Build (multi-file)

- CMake:
  - Configure: `cmake -S . -B build`
  - Build: `cmake --build build`
- Make:
  - Build library: `make all`
  - Run core tests: `make test`
  - Run adapter tests: `make test-adapters`

## Build (single-header)

Generate `single_header/loxbudget.h`:

- `python3 tools/amalgamate.py`
- On Windows, `py -3 tools/amalgamate.py` is the usual equivalent.

Then compile with `-I./single_header` and define `LOXBUDGET_IMPLEMENTATION` in exactly one translation unit.

Example:

```c
/* single_header_impl.c */
#define LOXBUDGET_IMPLEMENTATION
#include "loxbudget.h"
```

## Quickstart

This example is only valid if every status check succeeds. If one of the setup calls fails, stop there and do not trust the later decision result.

```c
#include "loxbudget.h"

int main(void) {
  static uint32_t storage[(LOXBUDGET_REQUIRED_SIZE(2, 2, 0) + 3u) / 4u];
  loxbudget_t b;
  loxbudget_decision_t d;
  loxbudget_op_profile_t p = loxbudget_op_profile_default(0);

  if (loxbudget_init_simple(&b, storage, sizeof(storage), 2, 2) != LOXBUDGET_OK) return 2;
  if (loxbudget_set_resource(&b, 0, 10, LOXBUDGET_RES_REUSABLE) != LOXBUDGET_OK) return 3;
  if (loxbudget_register_op(&b, &p) != LOXBUDGET_OK) return 4;
  if (loxbudget_op_set_need(&b, 0, 0, 5) != LOXBUDGET_OK) return 5;
  if (loxbudget_check(&b, 0, &d) != LOXBUDGET_OK) return 6;

  return (d.action == LOXBUDGET_ALLOW_FULL) ? 0 : 1;
}
```

## Tests

With CMake, the repo builds test executables such as:

- `test_v0_1`
- `test_backward_compat_v0_3`
- `test_determinism`
- `test_calibration_disabled`
- Adapter tests: `test_microlog_adapter`, `test_microhealth_adapter`, `test_microconf_adapter`, `test_microbus_adapter`, `test_nvlog_adapter`, `test_loxguard_adapter`

## Convenience init

For simple setups you can use:

- `loxbudget_config_simple(max_resources, max_ops)`
- `loxbudget_init_simple(&budget, storage, storage_size, max_resources, max_ops)`

## Convenience op profile

If you just want a "normal priority, always allow full" baseline profile:

- `loxbudget_op_profile_default(op_id)`
