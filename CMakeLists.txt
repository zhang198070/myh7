cmake_minimum_required(VERSION 3.20)
project(mc_core C)
set(CMAKE_C_STANDARD 11)
enable_testing()

include_directories(include)
include_directories(core)
include_directories(core/rt_core)
include_directories(core/bus_ecat)
include_directories(core/bus_canopen)
include_directories(core/diag)

add_executable(test_host
    tests/host/test_runner.c
    tests/host/test_mc_types.c
    tests/host/test_rt_core.c
    tests/host/test_ecat_core.c
    tests/host/test_canopen_core.c
    tests/host/test_diag_core.c
    tests/host/test_mc_api.c
    core/rt_core/rt_core.c
    core/bus_ecat/ecat_core.c
    core/bus_canopen/canopen_core.c
    core/diag/diag_core.c
    core/mc_api.c
)

add_test(NAME host_tests COMMAND test_host)
