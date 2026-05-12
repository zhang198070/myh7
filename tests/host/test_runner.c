#include <stdio.h>

void test_mc_types_defaults(void);
void test_rt_core_fixed_order(void);
void test_ecat_fault_domain_recovery(void);
void test_canopen_fault_domain_recovery(void);
void test_diag_records_fault_event(void);
void test_domain_isolation_on_fault(void);

int main(void) {
    test_mc_types_defaults();
    printf("test_mc_types_defaults: PASS\n");
    test_rt_core_fixed_order();
    printf("test_rt_core_fixed_order: PASS\n");
    test_ecat_fault_domain_recovery();
    printf("test_ecat_fault_domain_recovery: PASS\n");
    test_canopen_fault_domain_recovery();
    printf("test_canopen_fault_domain_recovery: PASS\n");
    test_diag_records_fault_event();
    printf("test_diag_records_fault_event: PASS\n");
    test_domain_isolation_on_fault();
    printf("test_domain_isolation_on_fault: PASS\n");
    return 0;
}
