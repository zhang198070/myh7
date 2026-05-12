#include "rt_core.h"
#include <assert.h>

static int g_order[3];
static int g_index;

static void hook_ecat(void) { g_order[g_index++] = 1; }
static void hook_canopen(void) { g_order[g_index++] = 2; }
static void hook_diag(void) { g_order[g_index++] = 3; }

void test_rt_core_fixed_order(void) {
    rt_core_t core = {0};
    rt_core_bind_hooks(&core, hook_ecat, hook_canopen, hook_diag);
    rt_core_tick_isr(&core);
    rt_core_step(&core);
    assert(g_order[0] == 1);
    assert(g_order[1] == 2);
    assert(g_order[2] == 3);
}
