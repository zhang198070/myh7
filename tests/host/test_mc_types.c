#include "mc_types.h"
#include <assert.h>

void test_mc_types_defaults(void) {
    assert(MC_STATUS_OK == 0);
    assert(MC_DOMAIN_ECAT == 0);
    assert(MC_DOMAIN_CANOPEN == 1);
}
