#include "loxbudget_microhealth_adapter.h"

static loxbudget_pressure_t lb__mh_map_(const loxbudget_pressure_thresholds_t* t, uint16_t pct) {
  if (pct >= t->survival_pct) return LOXBUDGET_PRESSURE_SURVIVAL;
  if (pct >= t->critical_pct) return LOXBUDGET_PRESSURE_CRITICAL;
  if (pct >= t->elevated_pct) return LOXBUDGET_PRESSURE_ELEVATED;
  return LOXBUDGET_PRESSURE_NORMAL;
}

static void lb__mh_on_change_(void* user) {
  loxbudget_microhealth_ctx_t* ctx = (loxbudget_microhealth_ctx_t*)user;
  if (ctx == NULL || ctx->budget == NULL || ctx->health == NULL) return;

  /* Snapshot the inputs before making any external calls. */
  loxbudget_t* budget = ctx->budget;
  microhealth_t* health = ctx->health;
  const loxbudget_pressure_thresholds_t thresholds = ctx->thresholds;
  const uint16_t pct = microhealth_pressure_pct(health);

  (void)loxbudget_set_pressure(budget, lb__mh_map_(&thresholds, pct));
}

loxbudget_status_t loxbudget_microhealth_attach(loxbudget_t* budget, microhealth_t* health,
                                                const loxbudget_pressure_thresholds_t* t,
                                                loxbudget_microhealth_ctx_t* ctx) {
  if (budget == NULL || health == NULL || t == NULL || ctx == NULL) {
    return LOXBUDGET_ERR_INVALID_ARG;
  }
  ctx->budget = budget;
  ctx->health = health;
  ctx->thresholds = *t;

  microhealth_subscribe(health, &lb__mh_on_change_, ctx);
  return LOXBUDGET_OK;
}
