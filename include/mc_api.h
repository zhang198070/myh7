#ifndef MC_API_H
#define MC_API_H

#include "mc_types.h"
#include "rt_core.h"
#include "ecat_core.h"
#include "canopen_core.h"
#include "diag_core.h"

typedef struct {
    rt_core_t rt;
    ecat_ctx_t ecat;
    canopen_ctx_t canopen;
    diag_core_t diag;
} mc_system_t;

void mc_init(mc_system_t* sys);
void mc_step_1ms(mc_system_t* sys);
void mc_inject_fault(mc_system_t* sys, mc_domain_t domain, uint32_t code);
mc_state_t mc_get_domain_state(const mc_system_t* sys, mc_domain_t domain);

#endif
