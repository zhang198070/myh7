#include <stdio.h>

void test_mc_types_defaults(void);
void test_rt_core_fixed_order(void);

int main(void) {
    test_mc_types_defaults();
    printf("test_mc_types_defaults: PASS\n");
    test_rt_core_fixed_order();
    printf("test_rt_core_fixed_order: PASS\n");
    return 0;
}
