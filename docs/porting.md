# Porting Guide

This guide explains how to connect `loxbudget` to a target platform. It does not claim production readiness or safety certification.

## Required HAL

Core requires:

- `now_ms`: monotonic milliseconds since boot (used for audit/rate/calibration time bases).
- Critical section enter/exit: required for correct `enter/leave` on systems with preemption or interrupts.

## Status

- VERIFIED: the core library can run with a provided monotonic time source and bounded critical section callbacks.
- CONFIGURED: `loxbudget_hal_default_permissive()` exists for host tests and bring-up.
- NOT VERIFIED: a generic platform is safe, production-ready, or certified without target-specific review.

See:

- `include/loxbudget.h` (HAL callback struct)
- `src/loxbudget_hal.c` (default permissive callbacks)

## Typical setups

- Bare-metal:
  - `now_ms` from SysTick or hardware timer.
  - critical section from `__disable_irq()` / `__enable_irq()`.
- RTOS:
  - `now_ms` from RTOS tick count.
  - critical section from scheduler lock or mutex (must be bounded).

## Guidance

- Keep critical sections short and bounded. `enter/leave` should not be blocked behind unbounded locks.
- Ensure `now_ms` is monotonic (never goes backwards). If your platform can sleep, prefer an uptime counter that continues across sleep or document the behavior.
- If you use the permissive defaults, treat the build as a bring-up / test configuration, not a production port.
