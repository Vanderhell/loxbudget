#include "loxbudget_microconf_adapter.h"

static loxbudget_status_t lb__validate_loaded_resource_(const loxbudget_t* budget,
                                                        const loxbudget_microconf_resource_t* r) {
  if (r->kind > (uint8_t)LOXBUDGET_RES_STATE) { return LOXBUDGET_ERR_INVALID_ARG; }
  if (r->id >= budget->max_resources) { return LOXBUDGET_ERR_INVALID_ARG; }
  return LOXBUDGET_OK;
}

static loxbudget_status_t lb__validate_loaded_op_(const loxbudget_t* budget,
                                                  const loxbudget_op_profile_t* p) {
  if (p->op_id >= budget->max_ops) { return LOXBUDGET_ERR_INVALID_ARG; }
  if (p->priority > (uint8_t)LOXBUDGET_PRIO_CRITICAL) { return LOXBUDGET_ERR_INVALID_ARG; }
  if (p->action_normal > (uint8_t)LOXBUDGET_LOCKDOWN ||
      p->action_elevated > (uint8_t)LOXBUDGET_LOCKDOWN ||
      p->action_critical > (uint8_t)LOXBUDGET_LOCKDOWN ||
      p->action_survival > (uint8_t)LOXBUDGET_LOCKDOWN ||
      p->action_lockdown > (uint8_t)LOXBUDGET_LOCKDOWN) {
    return LOXBUDGET_ERR_INVALID_ARG;
  }
  return LOXBUDGET_OK;
}

loxbudget_status_t loxbudget_microconf_load(loxbudget_t* budget, microconf_t* conf) {
  if (budget == NULL || conf == NULL) return LOXBUDGET_ERR_INVALID_ARG;

  {
    loxbudget_snapshot_t snap;
    if (loxbudget_snapshot(budget, &snap) != LOXBUDGET_OK) return LOXBUDGET_ERR_BAD_STATE;
    if (snap.active_lease_count != 0u) return LOXBUDGET_ERR_BAD_STATE;
  }

  /* Validate first, then commit. */
  {
    const size_t n = microconf_loxbudget_resource_count(conf);
    const loxbudget_microconf_resource_t* rs = microconf_loxbudget_resources(conf);
    if (n != 0u && rs == NULL) return LOXBUDGET_ERR_INVALID_ARG;
    for (size_t i = 0; i < n; i++) {
      loxbudget_status_t st = lb__validate_loaded_resource_(budget, &rs[i]);
      if (st != LOXBUDGET_OK) return st;
    }
  }
  {
    const size_t n = microconf_loxbudget_op_count(conf);
    const loxbudget_op_profile_t* ops = microconf_loxbudget_ops(conf);
    if (n != 0u && ops == NULL) return LOXBUDGET_ERR_INVALID_ARG;
    for (size_t i = 0; i < n; i++) {
      loxbudget_status_t st = lb__validate_loaded_op_(budget, &ops[i]);
      if (st != LOXBUDGET_OK) return st;
    }
  }
  {
    const size_t n = microconf_loxbudget_need_count(conf);
    const loxbudget_microconf_need_t* ns = microconf_loxbudget_needs(conf);
    if (n != 0u && ns == NULL) return LOXBUDGET_ERR_INVALID_ARG;
    for (size_t i = 0; i < n; i++) {
      if (ns[i].op_id >= budget->max_ops || ns[i].resource_id >= budget->max_resources) {
        return LOXBUDGET_ERR_INVALID_ARG;
      }
      if (ns[i].amount == 0u) { return LOXBUDGET_ERR_INVALID_ARG; }
    }
  }

  {
    const size_t n = microconf_loxbudget_resource_count(conf);
    const loxbudget_microconf_resource_t* rs = microconf_loxbudget_resources(conf);
    for (size_t i = 0; i < n; i++) {
      loxbudget_status_t st = loxbudget_set_resource(budget, rs[i].id, rs[i].limit,
                                                     (loxbudget_resource_kind_t)rs[i].kind);
      if (st != LOXBUDGET_OK) return st;
    }
  }
  {
    const size_t n = microconf_loxbudget_op_count(conf);
    const loxbudget_op_profile_t* ops = microconf_loxbudget_ops(conf);
    for (size_t i = 0; i < n; i++) {
      loxbudget_status_t st = loxbudget_register_op(budget, &ops[i]);
      if (st != LOXBUDGET_OK) return st;
    }
  }
  {
    const size_t n = microconf_loxbudget_need_count(conf);
    const loxbudget_microconf_need_t* ns = microconf_loxbudget_needs(conf);
    for (size_t i = 0; i < n; i++) {
      loxbudget_status_t st =
          loxbudget_op_set_need(budget, ns[i].op_id, ns[i].resource_id, ns[i].amount);
      if (st != LOXBUDGET_OK) return st;
    }
  }

  return LOXBUDGET_OK;
}
