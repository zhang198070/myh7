#ifndef ECAT_CORE_H
#define ECAT_CORE_H

#include "mc_types.h"
#include <stdint.h>

typedef struct {
    mc_state_t state;
    uint32_t fault_code;
    uint8_t recovery_requested;
    uint8_t mempool[512];
    uint8_t queue[32];
} ecat_ctx_t;

void ecat_init(ecat_ctx_t* ctx);
void ecat_step_1ms(ecat_ctx_t* ctx);
void ecat_set_fault(ecat_ctx_t* ctx, uint32_t fault_code);
void ecat_request_recovery(ecat_ctx_t* ctx);
mc_state_t ecat_get_state(const ecat_ctx_t* ctx);

#endif
