#include "mc_api.h"
#include <assert.h>

void test_domain_isolation_on_fault(void) {
    mc_system_t sys = {0};
    mc_init(&sys);
    mc_inject_fault(&sys, MC_DOMAIN_ECAT, 1001);
    mc_step_1ms(&sys);
    assert(mc_get_domain_state(&sys, MC_DOMAIN_ECAT) == MC_STATE_DEGRADED);
    assert(mc_get_domain_state(&sys, MC_DOMAIN_CANOPEN) != MC_STATE_DEGRADED);
}
