# Keil MDK Project Wiring

Add these folders to Keil target:
- `include`
- `core`
- `bsp/port_eth_h743`
- `bsp/port_can_h743`
- `bsp/port_timer_h743`

Enable compiler mode: C11  
Attach HAL/LL ETH and CAN drivers for STM32H743 target.
