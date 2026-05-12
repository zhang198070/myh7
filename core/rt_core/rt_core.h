#ifndef RT_CORE_H
#define RT_CORE_H

#include "mc_types.h"

typedef void (*rt_hook_t)(void);

typedef struct {
    volatile uint8_t tick_flag;
    mc_health_t health;
    rt_hook_t ecat_hook;
    rt_hook_t canopen_hook;
    rt_hook_t diag_hook;
} rt_core_t;

void rt_core_bind_hooks(rt_core_t* core, rt_hook_t ecat, rt_hook_t canopen, rt_hook_t diag);
void rt_core_tick_isr(rt_core_t* core);
void rt_core_step(rt_core_t* core);

#endif
