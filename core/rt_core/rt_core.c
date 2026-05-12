#include "rt_core.h"

void rt_core_bind_hooks(rt_core_t* core, rt_hook_t ecat, rt_hook_t canopen, rt_hook_t diag) {
    core->ecat_hook = ecat;
    core->canopen_hook = canopen;
    core->diag_hook = diag;
}

void rt_core_tick_isr(rt_core_t* core) {
    core->tick_flag = 1;
}

void rt_core_step(rt_core_t* core) {
    if (!core->tick_flag) {
        return;
    }

    core->tick_flag = 0;
    core->health.tick_count++;

    if (core->ecat_hook) {
        core->ecat_hook();
    }
    if (core->canopen_hook) {
        core->canopen_hook();
    }
    if (core->diag_hook) {
        core->diag_hook();
    }
}
