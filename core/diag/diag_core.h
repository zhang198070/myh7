#ifndef DIAG_CORE_H
#define DIAG_CORE_H

#include "mc_types.h"

#define DIAG_RING_SIZE 16

typedef struct {
    mc_fault_event_t ring[DIAG_RING_SIZE];
    uint8_t write_idx;
    uint8_t count;
} diag_core_t;

void diag_init(diag_core_t* diag);
void diag_record_fault(diag_core_t* diag, mc_domain_t domain, uint32_t fault_code, uint32_t retry_count, uint32_t overrun_us);
mc_status_t diag_get_latest(const diag_core_t* diag, mc_fault_event_t* out_event);

#endif
