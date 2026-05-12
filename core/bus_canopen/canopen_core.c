#include "canopen_core.h"
#include <string.h>

void canopen_init(canopen_ctx_t* ctx) {
    memset(ctx, 0, sizeof(*ctx));
    ctx->state = MC_STATE_PREOP;
    ctx->max_nodes = 32;
}

void canopen_step_1ms(canopen_ctx_t* ctx) {
    if (ctx->state == MC_STATE_RECOVERING && ctx->recovery_requested) {
        ctx->state = MC_STATE_OP;
        ctx->fault_code = 0;
        ctx->recovery_requested = 0;
    }
}

void canopen_set_fault(canopen_ctx_t* ctx, uint32_t fault_code) {
    ctx->fault_code = fault_code;
    ctx->state = MC_STATE_DEGRADED;
}

void canopen_request_recovery(canopen_ctx_t* ctx) {
    if (ctx->state == MC_STATE_DEGRADED) {
        ctx->state = MC_STATE_RECOVERING;
        ctx->recovery_requested = 1;
    }
}

mc_state_t canopen_get_state(const canopen_ctx_t* ctx) {
    return ctx->state;
}
