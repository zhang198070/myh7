cmake_minimum_required(VERSION 3.20)
project(mc_core C)
set(CMAKE_C_STANDARD 11)
enable_testing()

include_directories(include)
include_directories(core/rt_core)

add_executable(test_host
    tests/host/test_runner.c
    tests/host/test_mc_types.c
    tests/host/test_rt_core.c
    core/rt_core/rt_core.c
)

add_test(NAME host_tests COMMAND test_host)
