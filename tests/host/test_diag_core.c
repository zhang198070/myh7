#include "diag_core.h"
#include <assert.h>

void test_diag_records_fault_event(void) {
    diag_core_t diag = {0};
    diag_init(&diag);
    diag_record_fault(&diag, MC_DOMAIN_ECAT, 1001, 2, 33);
    mc_fault_event_t evt = {0};
    assert(diag_get_latest(&diag, &evt) == MC_STATUS_OK);
    assert(evt.domain == MC_DOMAIN_ECAT);
    assert(evt.fault_code == 1001);
}
