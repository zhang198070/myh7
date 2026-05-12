#include "ecat_core.h"
#include <assert.h>

void test_ecat_fault_domain_recovery(void) {
    ecat_ctx_t ctx = {0};
    ecat_init(&ctx);
    assert(ecat_get_state(&ctx) == MC_STATE_PREOP);
    ecat_set_fault(&ctx, 1001);
    assert(ecat_get_state(&ctx) == MC_STATE_DEGRADED);
    ecat_request_recovery(&ctx);
    ecat_step_1ms(&ctx);
    assert(ecat_get_state(&ctx) == MC_STATE_OP);
}
