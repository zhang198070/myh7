cmake_minimum_required(VERSION 3.20)
project(mc_core C)
set(CMAKE_C_STANDARD 11)
enable_testing()

include_directories(include)

add_executable(test_host
    tests/host/test_runner.c
    tests/host/test_mc_types.c
)

add_test(NAME host_tests COMMAND test_host)
