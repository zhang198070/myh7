# STM32H743 双总线独立运行实时内核设计（子项目 1）

## 1. 范围与目标

本规范仅覆盖“总线与实时内核层”，不包含运动学、插补、RCTP、刀补等上层功能实现。  
目标平台与约束如下：

- MCU：`STM32H743`
- 运行形态：`裸机（无 RTOS）`
- EtherCAT：`SOEM`，链路为 `STM32H743 ETH MAC + 外部 PHY`
- CANopen：`Master`
- 独立性要求：`强隔离（内存、队列、故障恢复独立）`
- 主控制周期：`1ms`
- 工程栈：`Keil MDK + HAL/LL`
- CAN 基线规模：`1 路 CAN，最多 32 节点，1Mbps`

## 2. 设计原则

1. **强隔离优先**：EtherCAT 与 CANopen 分别拥有独立上下文、内存池、事件队列、故障状态机。  
2. **最小耦合**：跨域禁止直接调用，只允许通过 `rt_core` 暴露的只读快照观察状态。  
3. **确定性调度**：固定 1ms 时隙，避免动态优先级引入抖动。  
4. **故障域闭环**：任一总线故障仅在本域降级与恢复，不拖垮另一总线。  
5. **可移植落地**：协议层与 BSP 端口层分离，优先适配 Keil + HAL/LL。

## 3. 总体架构

采用“方案 A：双总线双状态机 + 统一调度心跳”。

### 3.1 模块划分

- `rt_core/*`：系统心跳调度、全局时间基准、健康度汇总
- `bus_ecat/*`：SOEM 集成、EtherCAT 状态机、帧处理、恢复策略
- `bus_canopen/*`：CANopen Master 状态机、NMT/SDO/PDO/Heartbeat、恢复策略
- `diag/*`：只读诊断采集与统计输出
- `bsp/port/*`：`port_eth_h743.*`、`port_can_h743.*`、`port_timer_h743.*`

### 3.2 关键隔离边界

- `bus_ecat` 不依赖 `bus_canopen` 头文件，反之亦然。  
- 两个总线子系统各自管理自身内存和队列，禁止共享可写数据结构。  
- `diag` 仅消费快照，不向总线写控制指令。  
- 所有跨域控制动作统一通过 `rt_core` 调用规范入口。

## 4. 接口规范（第一版）

### 4.1 框架对外入口

- `mc_init(const mc_cfg_t*)`
- `mc_start(void)`
- `mc_tick_1ms_isr(void)`
- `mc_mainloop_step(void)`
- `mc_get_health(mc_health_t*)`

### 4.2 EtherCAT 子系统接口（由 rt_core 调用）

- `ecat_init(const ecat_cfg_t*)`
- `ecat_step_1ms(void)`
- `ecat_get_snapshot(ecat_snapshot_t*)`
- `ecat_request_recovery(ecat_recovery_cmd_t)`

### 4.3 CANopen 子系统接口（由 rt_core 调用）

- `canopen_init(const canopen_cfg_t*)`
- `canopen_step_1ms(void)`
- `canopen_get_snapshot(canopen_snapshot_t*)`
- `canopen_request_recovery(canopen_recovery_cmd_t)`

## 5. 时序与数据流

### 5.1 上电与启动流程

1. `mc_init()` 初始化时钟、定时器、端口层基础资源  
2. `ecat_init()` 与 `canopen_init()` 分别建立子系统资源  
3. `mc_start()` 开启 1ms Tick 并启动状态机

### 5.2 运行时主循环

- 1ms 定时器 ISR 仅执行轻量动作：置位 `tick_flag`
- 主循环调用 `mc_mainloop_step()`，在检测到 `tick_flag` 后执行固定顺序：
  1. `ecat_step_1ms()`
  2. `canopen_step_1ms()`
  3. `diag_step()`

### 5.3 预算与节拍

- 预算建议：`ECAT <= 350us`，`CANopen <= 250us`，`diag <= 100us`
- 预留裕量：`>= 300us`
- 若某槽超预算，仅触发本域告警与降级，不阻塞另一域步进

## 6. 故障模型与恢复策略

### 6.1 故障域

- `FAULT_DOMAIN_ECAT`
- `FAULT_DOMAIN_CANOPEN`
- `FAULT_DOMAIN_SYSTEM`（仅系统级不可恢复故障）

### 6.2 统一状态机

每个总线域独立执行：

`INIT -> PREOP -> OP -> DEGRADED -> RECOVERING -> OP`

### 6.3 触发条件示例

- EtherCAT：从站失联、WKC 连续异常、ETH 链路断连/抖动
- CANopen：Heartbeat 超时、Bus-off、关键 SDO 超时

### 6.4 恢复机制

- 域内自动恢复采用指数退避：`10ms / 50ms / 100ms`
- 达到重试上限后维持 `DEGRADED` 并上报
- 仅在条件满足或收到显式恢复命令后进入 `RECOVERING`

### 6.5 安全行为

- 故障域对应运动通道执行“保持或安全停止”
- 非故障域可继续运行，但系统健康等级提升为告警

## 7. 诊断与可观测性

诊断统一记录以下字段并维护环形缓冲：

- `timestamp`
- `domain`
- `fault_code`
- `retry_count`
- `cycle_overrun_us`

系统需提供最近 N 条故障读取接口和周期抖动统计接口。

## 8. 目录建议

```text
core/
  rt_core/
  bus_ecat/
  bus_canopen/
  diag/
bsp/
  port_eth_h743/
  port_can_h743/
  port_timer_h743/
include/
  mc_api.h
  mc_types.h
```

## 9. 测试与验收

### 9.1 单元测试（主机侧）

- 双总线状态机迁移测试
- 内存池边界与错误注入测试
- 事件队列满载策略测试

### 9.2 板级联调（H743）

- 1ms 周期 24h 连续运行稳定性
- EtherCAT 从站上下线与链路瞬断恢复
- CANopen 32 节点 1Mbps 压测与异常注入

### 9.3 隔离性验收

- 注入 EtherCAT 故障时 CANopen 周期与状态保持
- 注入 CANopen Bus-off 时 EtherCAT 周期与状态保持
- 恢复过程中无跨域状态污染

### 9.4 性能验收

- 99.9% Tick 不超时
- 双总线并发下 CPU 占用满足目标阈值（在实现计划中固化）

## 10. 本规范与后续子项目边界

本规范的输出是“可实现的实时总线内核骨架”。  
机器人/CNC 运动学、插补、RCTP、刀具半径补偿、刀具长度补偿将作为后续独立子项目规范处理，并通过统一上层运动接口接入本内核。

## 11. Implementation Status

- [x] Runtime scheduler skeleton
- [x] EtherCAT isolated domain skeleton
- [x] CANopen isolated domain skeleton
- [x] Diagnostic ring buffer skeleton
- [x] STM32H743 port interface stubs
- [ ] SOEM real driver integration (next phase)
- [ ] CANopen stack protocol completeness (next phase)
