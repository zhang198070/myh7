#ifndef MC_TYPES_H
#define MC_TYPES_H

#include <stdint.h>

typedef enum {
    MC_STATUS_OK = 0,
    MC_STATUS_ERR = 1
} mc_status_t;

typedef enum {
    MC_DOMAIN_ECAT = 0,
    MC_DOMAIN_CANOPEN = 1,
    MC_DOMAIN_SYSTEM = 2
} mc_domain_t;

typedef enum {
    MC_STATE_INIT = 0,
    MC_STATE_PREOP = 1,
    MC_STATE_OP = 2,
    MC_STATE_DEGRADED = 3,
    MC_STATE_RECOVERING = 4
} mc_state_t;

typedef struct {
    uint32_t tick_count;
    uint32_t overrun_count;
} mc_health_t;

typedef struct {
    uint32_t timestamp_ms;
    mc_domain_t domain;
    uint32_t fault_code;
    uint32_t retry_count;
    uint32_t cycle_overrun_us;
} mc_fault_event_t;

#endif
