#include "mc_api.h"

void mc_init(mc_system_t* sys) {
    ecat_init(&sys->ecat);
    canopen_init(&sys->canopen);
    diag_init(&sys->diag);
}

void mc_step_1ms(mc_system_t* sys) {
    ecat_step_1ms(&sys->ecat);
    canopen_step_1ms(&sys->canopen);
}

void mc_inject_fault(mc_system_t* sys, mc_domain_t domain, uint32_t code) {
    if (domain == MC_DOMAIN_ECAT) {
        ecat_set_fault(&sys->ecat, code);
        diag_record_fault(&sys->diag, domain, code, 0, 0);
    } else if (domain == MC_DOMAIN_CANOPEN) {
        canopen_set_fault(&sys->canopen, code);
        diag_record_fault(&sys->diag, domain, code, 0, 0);
    }
}

mc_state_t mc_get_domain_state(const mc_system_t* sys, mc_domain_t domain) {
    if (domain == MC_DOMAIN_ECAT) {
        return ecat_get_state(&sys->ecat);
    }
    if (domain == MC_DOMAIN_CANOPEN) {
        return canopen_get_state(&sys->canopen);
    }
    return MC_STATE_INIT;
}
