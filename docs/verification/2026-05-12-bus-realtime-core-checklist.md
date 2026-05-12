# Bus Realtime Core Verification Checklist

- Build host tests: `cmake -S . -B build-host && cmake --build build-host`
- Run unit tests: `ctest --test-dir build-host -V`
- Confirm isolation test passes: `test_domain_isolation_on_fault`
- Confirm no TODO/TBD in core files: `rg -n "TODO|TBD" include core bsp`
