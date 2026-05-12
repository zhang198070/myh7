#include "canopen_core.h"
#include <assert.h>

void test_canopen_fault_domain_recovery(void) {
    canopen_ctx_t ctx = {0};
    canopen_init(&ctx);
    assert(canopen_get_state(&ctx) == MC_STATE_PREOP);
    canopen_set_fault(&ctx, 2001);
    assert(canopen_get_state(&ctx) == MC_STATE_DEGRADED);
    canopen_request_recovery(&ctx);
    canopen_step_1ms(&ctx);
    assert(canopen_get_state(&ctx) == MC_STATE_OP);
}
