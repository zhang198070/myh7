#include "ecat_core.h"
#include <string.h>

void ecat_init(ecat_ctx_t* ctx) {
    memset(ctx, 0, sizeof(*ctx));
    ctx->state = MC_STATE_PREOP;
}

void ecat_step_1ms(ecat_ctx_t* ctx) {
    if (ctx->state == MC_STATE_RECOVERING && ctx->recovery_requested) {
        ctx->state = MC_STATE_OP;
        ctx->fault_code = 0;
        ctx->recovery_requested = 0;
    }
}

void ecat_set_fault(ecat_ctx_t* ctx, uint32_t fault_code) {
    ctx->fault_code = fault_code;
    ctx->state = MC_STATE_DEGRADED;
}

void ecat_request_recovery(ecat_ctx_t* ctx) {
    if (ctx->state == MC_STATE_DEGRADED) {
        ctx->state = MC_STATE_RECOVERING;
        ctx->recovery_requested = 1;
    }
}

mc_state_t ecat_get_state(const ecat_ctx_t* ctx) {
    return ctx->state;
}
