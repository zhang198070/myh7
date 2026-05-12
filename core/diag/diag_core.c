#include "diag_core.h"
#include <string.h>

static uint32_t g_diag_time_ms = 0;

void diag_init(diag_core_t* diag) {
    memset(diag, 0, sizeof(*diag));
}

void diag_record_fault(diag_core_t* diag, mc_domain_t domain, uint32_t fault_code, uint32_t retry_count, uint32_t overrun_us) {
    mc_fault_event_t* evt = &diag->ring[diag->write_idx];
    evt->timestamp_ms = g_diag_time_ms++;
    evt->domain = domain;
    evt->fault_code = fault_code;
    evt->retry_count = retry_count;
    evt->cycle_overrun_us = overrun_us;
    diag->write_idx = (uint8_t)((diag->write_idx + 1U) % DIAG_RING_SIZE);
    if (diag->count < DIAG_RING_SIZE) {
        diag->count++;
    }
}

mc_status_t diag_get_latest(const diag_core_t* diag, mc_fault_event_t* out_event) {
    if (diag->count == 0) {
        return MC_STATUS_ERR;
    }
    uint8_t idx = (uint8_t)((diag->write_idx + DIAG_RING_SIZE - 1U) % DIAG_RING_SIZE);
    *out_event = diag->ring[idx];
    return MC_STATUS_OK;
}
