#ifndef CANOPEN_CORE_H
#define CANOPEN_CORE_H

#include "mc_types.h"
#include <stdint.h>

typedef struct {
    mc_state_t state;
    uint32_t fault_code;
    uint8_t recovery_requested;
    uint8_t mempool[512];
    uint8_t queue[32];
    uint8_t max_nodes;
} canopen_ctx_t;

void canopen_init(canopen_ctx_t* ctx);
void canopen_step_1ms(canopen_ctx_t* ctx);
void canopen_set_fault(canopen_ctx_t* ctx, uint32_t fault_code);
void canopen_request_recovery(canopen_ctx_t* ctx);
mc_state_t canopen_get_state(const canopen_ctx_t* ctx);

#endif
