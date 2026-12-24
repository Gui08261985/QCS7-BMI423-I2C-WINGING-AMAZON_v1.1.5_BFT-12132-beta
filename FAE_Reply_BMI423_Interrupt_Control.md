# BMI423 高通 S7 平台中断关闭与重开配置 — FAE 回复指导包

- **客户问题**：韶音软件工程师咨询：
  > `sensor_configure(sensor_id, VITASYNC_SENSOR_CONFIG_INTERRUPT_PIO, VITASYNC_BMI423_INTERRUPT_PIO);`
  > 中断打开后可以配置关闭吗？如何配置？
- **参考驱动基线**：`QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta`（[bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c)、[bmi423_driver.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.h)）
- **结论**：可以关。只停头追，优先关数据中断源；必须释放引脚，才解绑 Host PIO。**不要给 `SENSOR_CONFIG_INTERRUPT_PIO` 传 0 当作关闭。**
- **使用方式**：第 1 节供博世 FAE 内部查证。对外只复制第 2 节正文或第 3 节邮件；邮件末尾的参考 diff 可按需附送。以下基于源码静态核对，未改动驱动或算法。

---

## Section 1：博世 FAE 内部源码速查与避坑清单（仅供内部参考）

本节行号对应本机参考包。若预览器不支持本地绝对链接，或归档后路径已变，可从[主驱动](./drivers/bmi423_driver.c)、[寄存器读写](./drivers/bmi423_api/bmi423_reg.c)、[寄存器定义](./drivers/bmi423_api/bmi423_defs.h)按标注行号定位。

### 1.1 先分清三层开关，再选关闭路径

**事件源 → BMI423 INT1 引脚 → S7 PIO 回调**。好比门铃的按钮、输出线和接收端。停数据就绪（DRDY）只是不再按这个按钮；敲击（Tap）还可以响。关闭 INT1 输出会阻断这条线上所有通知，但不等于停止芯片采样、停掉双耳算法或切断供电。

- **核对版本和封装**：[版本 L50](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver_version.h#L50)、[配置枚举 L178](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.h#L178)、[S7 集成示例 L192](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/framework_modify.patch#L192)。包内没有 `VITASYNC_*` 定义。请对照实装封装确认配置键、参数和返回码；日志中的 PIO 60 只是样机实例，不能硬编码。
- **默认配置**：[HO、Tap、FIFO、心跳开关 L32](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_config.h#L32)、[非 FIFO 100 Hz L66](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_config.h#L66)、[实例默认值 L2607](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2607)。头姿（HO）和 Tap 开，硬件 FIFO、Heartbeat 和两种 Motion 默认关。**[FIFO 版不支持 Tap，Dual AHRS 尚未适配 L99](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/reference_information.md#L99)**。
- **配置入口**：[分发 L1981](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1981) 先查电源/特征，再处理周期、PIO、ODR。`interrupt_pio` 是 [7 位引脚号 L118](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L118)，不是布尔值。传 0 可能配成 PIO 0，传 -1 也不是解绑。`SENSOR_CONFIG_BMI423_INT_PIN_CONTROL` [仅校验 1 或 2 L2029](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2029)，不能拿 0 关闭；`SENSOR_CONFIG_BMI423_LEVEL_TRIGGERED_INT` 只选触发方式。

**四条原生路径**（从已上电、已绑定 INT1、正常采集开始，表中为相关操作成功后的效果）：

| 路径和入口 | 数据映射 / 心跳 | Host PIO / INT1 输出 | Tap、Motion 与功耗 |
| --- | --- | --- | --- |
| ① `SENSOR_CONFIG_POWER_MODE = SENSOR_POWER_SAVE` [L787](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L787) | 撤销 DRDY，FIFO 版为水位；不停止心跳 | 保留注册、时间戳和输出 | 不动特征路由；已启用且已映射的事件仍可通知。减少周期唤醒，**未关 ACC、GYR、HO** |
| ② `SENSOR_CONFIG_PERIOD_US = 0` [L1996](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1996) | `use_interrupt` 为真时清标志、停心跳、撤映射 | 关闭时间戳、注销回调、关闭 INT1 输出 | 连 Tap 也不能再经 INT1 通知；不直接关闭特征或六轴。非零周期也走解绑分支，轮询会另行唤醒主机 |
| ③ `SENSOR_CONFIG_DATA_RATE = BMI423_ODR_IN_HZ_OFF` [L1744](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1744) | 撤映射，缓存 `interval` 清零，停心跳 | 保留注册和输出 | 特征映射未变；**没有把 ACC、GYR 的硬件模式写成 OFF**。不推荐用来反复启停头追 |
| ④ 框架下电 → `sensor_bmi423_off()` [L1668](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1668) | 停心跳；`use_interrupt` 为真才撤硬件和通用映射、反配置 | 反配置时仍需框架判定已上电 | 关闭 ACC、GYR、已启用的 Motion 和编入的 HO，按需停/清 FIFO。未逐项关 Tap、计步；物理断电取决于电源管理 |

**源码核查要点**

- [数据映射 L371](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L371) 用零初始化结构写 `INT_MAP_HW`，[底层 L2509](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_reg.c#L2509) 会更新多个字段。定制的温度、FIFO 满等同寄存器映射也可能被清掉。`SENSOR_POWER_NOMINAL` 重建的是参考映射，不是原寄存器快照。
- [Tap 开关 L1854](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1854) 同步[特征位 L861](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L861)和[独立映射 L846](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L846)。[Motion 两个键 L1798](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1798) 控制特征，不建立通用路由；[上电 L1592](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1592) 反而取消该映射。若项目另开了 Motion，留意非 FIFO 路径[报事件后 L2360](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2360) 用[整字清零 L2311](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2311)写 `0x36`，可能连 Tap 映射一起清掉。
- 路径②是配置分发里唯一直接调用[反配置 L605](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L605)的分支。[Host 注销 L573](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L573) 任一步失败都会提前返回；[调用处 L2006](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2006) 丢弃该返回值，随后返回 `FALSE` 交给框架公共逻辑。此时 `use_interrupt` 已清，重发周期键不保证重试解绑。[输出写入 L353](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L353) 的结果还可能被[模式写入 L360](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L360) 覆盖。**上层成功不是物理解绑证明。**
- 路径④的[回调表 L2555](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2555) 绑定 `pre_power_off` / `post_power_on`。下次[上电 L1468](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1468) 软复位、重载 RAM patch、开六轴，再[配置中断 L1564](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1564)、[按标志开特征 L1399](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1399)并[重新映射 L1631](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1631)。后两处中断操作并未按 `use_interrupt` / `power_mode` 恢复旧策略；运行时关 HO 也未同步 `enable_head_orientation`。不要假定解绑、轮询或静默状态会跨掉电保留。

```mermaid
flowchart TD
    Q{"需要物理下电？"} -->|是| S3["3：走框架及电源管理"]
    Q -->|否| B{"必须注销 PIO 或切轮询？"}
    B -->|是| S2B["2B：排空事务后设置 PERIOD_US"]
    B -->|否| C{"保留敲击？"}
    C -->|是| S1["1：SAVE → 关 HO → 关陀螺仪"]
    C -->|否| S2A["2A：场景 1 再关 Tap、Motion 及其他已映射源"]
```

### 1.2 四个容易误判的现象

1. **能收到 Tap，却收不到周期数据。** [关闭 L2004](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2004) 已取消数据映射。[PIO 分支 L2012](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2012) 先设周期为 0，再调用[中断配置 L670](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L670)，只注册 Host 并开 INT1，未调 `bmi423_map_interrupt(s, TRUE)`。已上电时重复设置同一个 PIO 也会经过这条路径。要恢复连续数据，重绑后补 `SENSOR_POWER_NOMINAL`；只要 Tap 则不要补开 DRDY。
2. **重绑时断言或 Panic。** [输出配置 L349](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L349) 为高有效、推挽，默认锁存。[L540](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L540) 的 `assert(!sensor_get_interrupt_level(s->interrupt_pio))` 在断言生效时要求注册前为低；[L549](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L549) 启用时间戳失败另有显式 Panic。输出禁用不保证 Host 读低；区分板级偏置/引脚复用、输出实际未关和恢复输出时的待处理锁存。不要直接删断言或假定必然高阻。
3. **刚解绑又看到使能动作。** [ISR L634](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L634) 在电平触发时先屏蔽 PIO 再发起读取；[完成回调 L2503](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2503) 只检查触发方式，未检查 `s->use_interrupt`。在途读或轮询读完成都可能尝试 `sensor_enable_interrupt()`，不等于回调一定重新注册成功。先阻止新读、排空读和回调，再切换；单个布尔判断挡不住上一次绑定的迟到回调。
4. **设回 100 Hz，实际节拍不对。** [运行时 HO 分支 L1761](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1761) 固定 `s->interval`，却把原始 `value` [传给底层 L1773](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1773)。[ACC L1643](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_reg.c#L1643) 和 [GYR L1716](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_reg.c#L1716) 经[掩码宏 L115](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_defs.h#L115) 得 `100 & 0x0F = 0x04`（[6.25 Hz 编码 L3078](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_defs.h#L3078)），而非 [100 Hz 的 0x08 L3090](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_defs.h#L3090)。这是序列化结果，不能断言芯片一定按 6.25 Hz 工作或 API 一定报错。[上电 L1548](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1548) 已调用 [bmi423_match_odr L811](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L811)，两条路径不能混淆。

### 1.3 头追联动检查

- **陀螺仪和校准**：[HO 自动开 GYR L1814](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1814) 没有更新 `s->gyro_enabled`，而[独立 GYR 配置 L1836](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1836) 成功后会更新。先显式开 GYR 再开 HO。若 `triggered_hmc` 为真，重开 HO 会走手动校准，但[写入缓存参数的条件 L1084](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1084) 恰是该标志为假，不能承诺重新注入。校准[轮询 L1100](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1100) 无总超时；[退出 L1193](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1193) 即使失败也尝试重映射。上层须先准备接收，再做恢复；失败时复核映射。
- **心跳**：[默认关闭 L43](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_config.h#L43)。若编入，100 Hz、系数 10 对应约 100 ms 超时。[超时处理 L198](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L198) 不看 `power_mode`，电平高还会尝试使能 PIO 并强制读；[读入口 L2111](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2111) 又可重挂定时器。不能只停一次定时器就认为已解决。
- **Tap 仍有数据日志**：[Tap 分发 L2370](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2370) 之后仍会走[入队 L2464](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2464)。[状态位定义 L973](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_defs.h#L973) 中 `0x0400` 仅表示 Tap，`0x0003` 才是两路 DRDY 掩码。不能用一次回调或一条姿态日志证明周期中断仍在工作。
- **电平与清状态依据**：[BMI423 数据手册 BST-BMI423-DS002-03](https://www.bosch-sensortec.com/media/boschsensortec/downloads/datasheets/bst-bmi423-ds002.pdf) §5.7.3、§5.9.1–5.9.2、页 133–134；[清除方式 L3623](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_defs.h#L3623)。取消映射会清相应源的状态，不代表其他源也清了。`IO_INT_CTRL.int1_output_en` 与 `INT_CONF.int1_mode` 是两个不同字段。

---

## Section 2：微信 / IM 简洁快答版（可直接复制发给韶音工程师）

可以关。PIO 参数是引脚号，不是开关，别传 0 来关。按 v1.1.5，若停 100 Hz 头追、保留敲击，先设 SENSOR_CONFIG_POWER_MODE=SENSOR_POWER_SAVE，再关头姿、关陀螺仪，保留加速度计和 Tap。恢复时先开陀螺仪，再开头姿，最后回到正常模式。

确需解绑 PIO 时，先停新读、等在途读完成，再设 SENSOR_CONFIG_PERIOD_US=0 并核实 INT1 输出已关。恢复前确认引脚为低，重绑原 PIO 后补设 SENSOR_POWER_NOMINAL，否则可能收不到数据中断。

你们是想保留敲击、连敲击一起关，还是入盒下电？

### 代码补充（按需选一段发）

**1. 摘机停头追、保留 Tap：改应用层的佩戴状态处理，不改驱动。**

保留初始化时的 `VITASYNC_SENSOR_CONFIG_INTERRUPT_PIO` 配置。摘下时调用 `set_tracking(sensor_id, false)`；戴回且需要头追时调用 `set_tracking(sensor_id, true)`，不要每次佩戴都重新绑定 PIO。

以下用 v1.1.5 原生配置键，请先核对 `VITASYNC_*` 封装映射。在传感器控制任务中串行调用，返回值不是 `SENSOR_STATUS_SUCCESS` 时记录错误，保持上层头追暂停。

```c
static sensor_status_t set_tracking(sensor_id_t id, bool on)
{
    sensor_status_t rc;
    if (!on) {
        rc = sensor_configure(id, SENSOR_CONFIG_POWER_MODE, SENSOR_POWER_SAVE);
        if (rc != SENSOR_STATUS_SUCCESS) return rc;
        rc = sensor_configure(id, SENSOR_BMI423_ENABLE_DISABLE_HEAD_ORIENTATION, 0);
        if (rc != SENSOR_STATUS_SUCCESS) return rc;
        return sensor_configure(id, SENSOR_BMI423_ENABLE_DISABLE_GYRO, 0);
    }

    rc = sensor_configure(id, SENSOR_BMI423_ENABLE_DISABLE_GYRO, 1);
    if (rc != SENSOR_STATUS_SUCCESS) return rc;
    rc = sensor_configure(id, SENSOR_BMI423_ENABLE_DISABLE_HEAD_ORIENTATION, 1);
    if (rc != SENSOR_STATUS_SUCCESS) return rc;
    return sensor_configure(id, SENSOR_CONFIG_POWER_MODE, SENSOR_POWER_NOMINAL);
}
```

只想暂停周期通知、六轴继续工作时，只需切换 `SENSOR_CONFIG_POWER_MODE`。若连敲击也不要，停头追成功后再调 `sensor_configure(sensor_id, SENSOR_BMI423_TAP_ENABLE, 0)`；恢复时仅在原来启用 Tap 的情况下传 `1`。其他已映射的 Motion 等事件需单独处理。

**2. 必须释放 PIO 时才用下面这段，和方案 1 二选一。**

这里假设头姿和陀螺仪保持开启。`pio` 取原来的 `VITASYNC_BMI423_INTERRUPT_PIO`。停新读并等 I²C 和回调排空后调 `set_data_irq(sensor_id, pio, false)`，确认回调、时间戳和 INT1 输出均已关闭。恢复时调 `set_data_irq(sensor_id, pio, true)`：

```c
static sensor_status_t set_data_irq(sensor_id_t id, uint8_t pio, bool on)
{
    if (!on) return sensor_configure(id, SENSOR_CONFIG_PERIOD_US, 0);
    if (sensor_get_interrupt_level(pio)) {
        BMI423_LOG_ERROR("PIO %u high, binding deferred", (unsigned)pio);
        return SENSOR_STATUS_FAILED;
    }
    sensor_status_t rc = sensor_configure(id, SENSOR_CONFIG_INTERRUPT_PIO, pio);
    if (rc != SENSOR_STATUS_SUCCESS) return rc;
    return sensor_configure(id, SENSOR_CONFIG_POWER_MODE, SENSOR_POWER_NOMINAL);
}
```

若需轮询，周期键改传 ADK 支持的非零微秒值，重绑前先停轮询并排空读。开启头姿时，不建议通过 `SENSOR_CONFIG_DATA_RATE` 反复启停。

**3. 仅在高频解绑/重绑时考虑的驱动加固示例（需另行验证）：**
- `sensor_bmi423_set_config()` 的 `case SENSOR_CONFIG_INTERRUPT_PIO:` 中，调用 `bmi423_config_interrupt(s)` 成功后按需补回 DRDY 映射（避免重绑后只收 Tap 不收周期数据）：
  ```c
  if (sensor_is_on(sensor_id) && s->interval != 0 &&
      s->power_mode == SENSOR_POWER_NOMINAL) {
      ret = bmi423_map_interrupt(s, TRUE);
      BMI423_RETURN_ON_FAIL_BOOL(ret, "Map interrupt failed: ");
  }
  ```
- `sensor_bmi423_read_complete_ex()` 中收紧重使能条件，避免解绑或切轮询后读完成回调再去使能 PIO（切换前仍需排空在途读）：
  ```diff
  - if (s->use_level_triggered_gpio_int)
  + if (s->use_interrupt && s->use_level_triggered_gpio_int && sensor_is_on(sensor_id))
  ```

---

## Section 3：邮件 / 文档级详细技术回复版（可直接转发韶音软件团队）

**主题：BMI423 在高通 S7 上暂停头追、关闭中断及恢复采集的方法**

韶音软件团队好，

可以在运行中关闭。您提供的 `sensor_configure(sensor_id, VITASYNC_SENSOR_CONFIG_INTERRUPT_PIO, VITASYNC_BMI423_INTERRUPT_PIO)` 是绑定中断引脚，不是开关。若只是摘机暂停头追，**建议保留引脚绑定，直接停数据就绪中断**，避免每次摘戴都重新注册。

### 一、按业务目标选择

| 场景 | 关闭 | 恢复 | 关闭后还保留什么 |
| --- | --- | --- | --- |
| **1 摘机停头追、保留敲击** | `SAVE` → 关头姿（HO）→ 关陀螺仪（GYR） | 开 GYR → 开 HO → `NOMINAL` | 加速度计（ACC）、Tap、INT1 和 PIO |
| **2A 不断电、含 Tap 在内的中断都不要** | 场景 1 + 关 Tap、Motion 和其他已映射源 | 按原需求恢复事件，再按场景 1 恢复头追 | 保留 PIO 和 INT1 输出能力；靠停事件源实现静默 |
| **2B 不断电、必须注销 PIO 或改轮询** | 排空事务 → 配周期 0 或有效轮询周期 | 停轮询并排空 → 确认低电平 → 绑定原 PIO → 恢复数据映射 | 不经 INT1 通知，传感器及特征计算可能仍开着 |
| **3 入盒、深度休眠，需要断电** | 框架停用传感器并释放供电请求 | 框架上电初始化 → 核对所需业务状态 | 是否断电取决于电源域和其他使用者 |

下例采用 S7 参考包 v1.1.5 的键名，适用于**已上电、100 Hz 头追运行中、非硬件 FIFO、Tap 已启用、心跳关闭**的配置。请先确认 `VITASYNC_SENSOR_CONFIG_INTERRUPT_PIO` 对应 `SENSOR_CONFIG_INTERRUPT_PIO`，并核对其他键的转发、板级引脚号和返回码。不要混用两套枚举数值。

### 二、无需修改参考驱动的启停示例

在传感器控制任务中串行执行，不在中断回调中切换。先保存当前事件需求，确认没有其他业务依赖连续数据或陀螺仪，等校准结束。暂停本耳头追数据消费及相关耳间发送，按产品策略协调对耳，保留所需的 Tap 事件处理。恢复时先准备好接收通路，等新数据及时钟映射有效后再交给 Dual AHRS。

以下 C 片段共用 `cfg_ok`，依赖项目已有的传感器、布尔类型及日志头文件。示例函数名不是新增的 S7 接口。`&&` 按顺序执行，任何一步失败即停止。**调用者收到 `false` 时保持头追暂停，记录故障并核对实际状态，不要按整组已成功或已自动回滚处理。**

```c
static bool cfg_ok(sensor_id_t id, sensor_config_key_t key, uint32_t value)
{
    sensor_status_t rc = sensor_configure(id, key, value);
    if (rc != SENSOR_STATUS_SUCCESS) {
        BMI423_LOG_ERROR("config key=%u value=%u rc=%d",
                         (unsigned)key, (unsigned)value, (int)rc);
        return false;
    }
    return true;
}
```

#### 场景 1：暂停头追，继续接收敲击

`SENSOR_POWER_SAVE` 在本版只撤销数据中断映射。若只是短暂停止周期通知，且仍需六轴工作，单独配 `SAVE`，恢复只配 `NOMINAL` 即可。为减少陀螺仪功耗，再按下例关 HO 和 GYR。**不要关加速度计，也不必重配 PIO。**

```c
static bool pause_tracking(sensor_id_t id)
{
    return cfg_ok(id, SENSOR_CONFIG_POWER_MODE, SENSOR_POWER_SAVE) &&
           cfg_ok(id, SENSOR_BMI423_ENABLE_DISABLE_HEAD_ORIENTATION, 0) &&
           cfg_ok(id, SENSOR_BMI423_ENABLE_DISABLE_GYRO, 0);
}

static bool resume_tracking(sensor_id_t id)
{
    return cfg_ok(id, SENSOR_BMI423_ENABLE_DISABLE_GYRO, 1) &&
           cfg_ok(id, SENSOR_BMI423_ENABLE_DISABLE_HEAD_ORIENTATION, 1) &&
           cfg_ok(id, SENSOR_CONFIG_POWER_MODE, SENSOR_POWER_NOMINAL);
}
```

暂停时敲击仍可能触发一次读数。仅有 Tap 的中断不是新姿态，不要继续把它送入头追算法。

#### 场景 2A：保持供电和绑定，让 INT1 静默

优先选择此方案，前提是不需要释放 PIO。先由应用记录暂停前实际需要的事件，恢复时只开原来需要的项。以下覆盖默认数据源、Tap、Any Motion 和 No Motion。

```c
typedef struct {
    bool tap;
    bool any_motion;
    bool no_motion;
} saved_events_t;

static bool quiet_begin(sensor_id_t id)
{
    return pause_tracking(id) &&
           cfg_ok(id, SENSOR_BMI423_TAP_ENABLE, 0) &&
           cfg_ok(id, SENSOR_CONFIG_BMI423_MOTION_DETECT_MODE, 0) &&
           cfg_ok(id, SENSOR_CONFIG_BMI423_NO_MOTION_MODE, 0);
}

static bool restore_events(sensor_id_t id, saved_events_t saved)
{
    return (!saved.any_motion || cfg_ok(id, SENSOR_CONFIG_BMI423_MOTION_DETECT_MODE, 1)) &&
           (!saved.no_motion || cfg_ok(id, SENSOR_CONFIG_BMI423_NO_MOTION_MODE, 1)) &&
           (!saved.tap || cfg_ok(id, SENSOR_BMI423_TAP_ENABLE, 1));
}

static bool quiet_end(sensor_id_t id, saved_events_t saved)
{
    return restore_events(id, saved) && resume_tracking(id);
}
```

只需恢复敲击等事件时，调用 `restore_events` 即可。若另有计步、唤醒等中断路由，也要逐项停用、处理已有的待决状态并核实引脚。**Motion 功能使能和通用中断映射是两件事**；需要运动唤醒时，请另核对项目的通用映射，并在运动事件后复测敲击。

#### 场景 2B：注销 Host PIO 并关 INT1 输出，或切换轮询

先在框架侧阻止新读，等已发出的 I²C 事务、读取完成回调和待处理事件结束。当前在中断模式且芯片仍上电时，设 `SENSOR_CONFIG_PERIOD_US = 0` 请求退出中断模式且不启动轮询。驱动会撤销数据映射、停用 PIO 时间戳、注销回调并关闭 INT1 输出。**先确认回调和时间戳已注销、输出确已关闭，再复用引脚。**

```c
static bool release_pio(sensor_id_t id)
{
    return cfg_ok(id, SENSOR_CONFIG_PERIOD_US, 0);
}

static bool bind_pio(sensor_id_t id, uint8_t pio)
{
    if (sensor_get_interrupt_level(pio)) {
        BMI423_LOG_ERROR("PIO %u high, binding deferred", (unsigned)pio);
        return false;
    }
    return cfg_ok(id, SENSOR_CONFIG_INTERRUPT_PIO, pio);
}

static bool resume_irq_only(sensor_id_t id, uint8_t pio)
{
    return bind_pio(id, pio) &&
           cfg_ok(id, SENSOR_CONFIG_POWER_MODE, SENSOR_POWER_NOMINAL);
}
```

- `pio` 取原板级引脚号。电平读取应在可访问该接口的 S7 传感器侧执行。高电平时先检查引脚复用、上下拉、锁存和中断源，不要强行重绑。一次预检查不能代替切换期间的串行控制。
- `resume_irq_only` 仅用于先前**只解绑、未关 GYR/HO**的情况。若还执行了场景 1，改用 `bind_pio(id, pio) && resume_tracking(id)`；若先做了场景 2A，则用 `bind_pio(id, pio) && quiet_end(id, saved)`。三种恢复选其一，不能重复绑定。
- 若要轮询，用 `cfg_ok(id, SENSOR_CONFIG_PERIOD_US, period_us)` **替代** `release_pio`，例如 `period_us = 10000` 表示请求 10 ms 一次，不是改芯片 ODR。非零周期同样会退出中断模式。重绑前要先停止轮询并排空读。周期键的最终返回及调度由 ADK 公共逻辑处理，请核实 0/非零语义和轮询完成时的 PIO 行为。若无法确认排空或注销，优先用 2A。

#### 场景 3：入盒下电，出盒后重新初始化

由项目的 Sensor Hub 和电源管理流程发起，**不直接调用驱动静态回调**。参考包未提供应用层电源接口，以下 `stop_and_wait` / `start_and_wait` 为项目传入的适配函数，只有完成并确认目标状态后才返回 `true`。异步 ADK 应在完成通知中推进状态机，不在处理该通知的任务内阻塞等待。

```c
typedef bool (*power_step_t)(sensor_id_t id);

static bool case_transition(sensor_id_t id, bool entering,
                            power_step_t stop_and_wait, power_step_t start_and_wait)
{
    power_step_t step = entering ? stop_and_wait : start_and_wait;
    if (!step || !step(id)) {
        BMI423_LOG_ERROR("Case power transition failed, entering=%u", (unsigned)entering);
        return false;
    }
    return true;
}
```

- **入盒**（`entering = true`）：停用订阅并排空事务 → 释放框架电源请求 → 在总线可访问时由框架调用 `sensor_bmi423_off()` → 确认共享资源已释放及目标电源轨状态。正常中断模式不必先做 2B；不要直接切断共用电源。
- **出盒**（`entering = false`）：确保引脚、供电和总线条件满足 → 框架调用 `sensor_bmi423_on()` 完成软复位、RAM patch 校验、六轴及中断初始化 → 核对实际 PIO、映射、Tap、Motion、头姿校准（HMC）与双耳会话。上电会重新建立数据映射，不保证保持上次的静默、轮询或事件选择；按当前业务重新确认，不要再无条件绑定一次 PIO。

### 三、恢复时的三个注意事项

1. **分清“绑定”和“有数据”。** v1.1.5 运行中设置 `SENSOR_CONFIG_INTERRUPT_PIO` 会先请求周期 0。已有绑定时不要重复配置；确已解绑，恢复连续采集时要补 `SENSOR_POWER_NOMINAL`。绑定前必须保证 PIO 为低、时间戳资源可用。只要 Tap 时保持 `SAVE`。
2. **先 GYR 后 HO，不用动态 ODR 代替启停。** `BMI423_ENABLE_HEAD_ORIENTATION = 1` 时不要来回切 `SENSOR_CONFIG_DATA_RATE` 或同路径的 `SENSOR_CONFIG_BMI423_INTERVAL`。运行时传 100 可能得到错误的寄存器编码。显式开 GYR 可同步软件状态。重开 HO 可能触发 HMC，校准退出可能早于最后一步就恢复数据映射；失败时保持上层暂停，通信可用时重新请求 `SAVE` 并读回确认。
3. **确认心跳和事件处理策略。** `BMI423_ENABLE_HEARTBEAT` 默认是 0。如果项目打开了该功能，`SAVE` 不会自动停心跳，可能发生超时告警或强制读取。需让心跳的启动、重挂和超时处理都服从“是否期待周期数据”，恢复采集后再启用。参考包没有独立的应用层心跳开关键。

### 四、上板如何确认关对了

建议左右耳分别做“稳定采集 → 暂停 → 静置并敲击 → 恢复”循环，同时看引脚波形、主机回调计数和寄存器。下表 `R[地址]` 表示该地址的 16 位读回值，按字段掩码比较。期望值对应默认非 FIFO、INT1 高有效锁存配置。

| 核查项 | 应观察到的结果 |
| --- | --- |
| 正常或恢复头追 | `(R[0x33] & 0x04) == 0x04`（INT1 输出开），`(R[0x34] & 0x03) == 1`（锁存），`(R[0x35] & 0x0F) == 0x05`（ACC/GYR 均映射到 INT1）；`0x26`、`0x27` 低四位均为 `0x08`。排除敲击后，DRDY 周期约 10 ms，姿态随转头更新 |
| 场景 1 | `(R[0x35] & 0x0F) == 0`，`0x33` 位 2 仍为 1，`(R[0x36] & 0x30) == 0x10`（Tap → INT1）；`0x21` 位 10（HO）为 0，`0x27` 位 15:13（GYR 模式）为 0。无周期唤醒，敲击仍有通知 |
| 场景 2A | 在场景 1 基础上 `(R[0x36] & 0x30) == 0`，其他映射源无待决事件；静置、敲击和移动均不产生新的目标中断，Host 注册仍在 |
| 场景 2B | `(R[0x33] & 0x04) == 0`，Host 时间戳和回调均已移除。轮询时为定时读而非 PIO 唤醒；留意读完成后是否又尝试使能 PIO |
| 场景 3 | 对照上下电回调结果及实测供电、电流；出盒检查 RAM patch 校验、首次有效帧和连续数据。断电后不访问寄存器 |

优先复用正常读取得到的 `INT_STATUS_INT1`（`0x18`）：`0x0400` 单独出现是 Tap，不是 DRDY；ACC/GYR 对应位 0/1。默认读清模式下额外读取会消耗事件。常规寄存器打印未列出 `0x36`，需要通过项目可用的寄存器读回通道核实。不要只凭日志消失判断断电。

### 五、可选：频繁解绑或动态设置 ODR 时的参考 diff

以下为 `bmi423_driver.c` 的四处独立示例，**未应用，前述调用顺序不依赖这些改动**。合入前需在项目 ADK 和硬件上验证。它们不替代事务排空、注销结果传递、寄存器回读或部分注册失败后的资源清理。

**1. PIO 配置成功后按需补数据映射。** 仅在已上电、采样请求非零且目标为正常模式时映射，避免在预配置、`SAVE` 或 ODR 关闭期间意外打开数据中断。若绑定成功但映射失败，按已部分绑定处理，先清理再重试。

```diff
--- bmi423_driver.c
+++ bmi423_driver.c
@@ -2017,7 +2017,17 @@ sensor_bmi423_set_config
             /* Enable interrupt immediately */
+            if (ret != SENSOR_STATUS_SUCCESS) {
+                BMI423_LOG_ERROR("PERIOD_US failed: %d", ret);
+                return FALSE;
+            }
             s->interrupt_pio = value;
+            ret = bmi423_config_interrupt(s);
+            BMI423_RETURN_ON_FAIL_BOOL(ret, "Configure interrupt failed: ");
             s->use_interrupt = TRUE;
-            ret |= bmi423_config_interrupt(s);
+            if (sensor_is_on(sensor_id) && s->interval != 0 &&
+                s->power_mode == SENSOR_POWER_NOMINAL) {
+                ret = bmi423_map_interrupt(s, TRUE);
+                BMI423_RETURN_ON_FAIL_BOOL(ret, "Map interrupt failed: ");
+            }
 #if BMI423_ENABLE_HEARTBEAT
             s->heartbeat_timeout_us = bmi423_heartbeat_timeout_from_odr(s->interval);
             bmi423_heartbeat_arm(s);
```

**2. 读完成只在当前仍为中断模式、仍上电时尝试恢复 PIO。** 若已经解绑又重绑，旧回调仍可能看到新状态，所以仍需切换前排空。

```diff
--- bmi423_driver.c
+++ bmi423_driver.c
@@ -2501,7 +2501,7 @@ sensor_bmi423_read_complete_ex
     }
 
-    if (s->use_level_triggered_gpio_int)
+    if (s->use_interrupt && s->use_level_triggered_gpio_int && sensor_is_on(sensor_id))
     {
         /* Re-enable interrupt as we've read from the sensor */
         (void)sensor_enable_interrupt(s->interrupt_pio);
     }
```

**3. HO 编译分支将固定采样率从 Hz 转成寄存器编码。** 只修正编码，不改变非 HO 分支；动态非零 ODR 仍会映射数据中断，不作为 `SAVE` 的替代。

```diff
--- bmi423_driver.c
+++ bmi423_driver.c
@@ -1761,6 +1761,7 @@ bmi423_handle_odr_request
 #if BMI423_ENABLE_HEAD_ORIENTATION
     s->interval = BMI423_SAMPLE_RATE;
+    value = bmi423_match_odr(s->interval);
 #else
     s->interval = value;
     value = bmi423_match_odr(value);
 #endif
```

**4. 注册前遇到高电平时有条件地清一次状态，再复查。** 仅适用于已暂停新事件、已处理有效事件、允许丢弃残留状态的场合。默认读清（CoR）会清掉所有可读清的状态位；有待交付的 Tap 等事件时应先正常处理，不要用此片段清除。写 1 清除（CoW）要按实际待处理位单独处理；FIFO 水位要先降到阈值以下。未满足条件或电平仍高时中止注册，检查板级电平。此改动不处理时间戳资源申请失败。

```diff
--- bmi423_driver.c
+++ bmi423_driver.c
@@ -537,8 +537,30 @@ bmi423_config_host_interrupt
     int8_t rslt = BMI423_OK;
     bool success = FALSE;
     BMI423_LOG_INFO("set host interrupt config");
-    assert(!sensor_get_interrupt_level(s->interrupt_pio));
+    if (sensor_get_interrupt_level(s->interrupt_pio)) {
+        uint8_t cor;
+        uint8_t status[2];
+        rslt = bmi423_reg_get_hif_config(&cor, &s->dev);
+        if (rslt != BMI423_OK) {
+            BMI423_LOG_ERROR("Read HIF_CONFIG failed: %d", rslt);
+            return rslt;
+        }
+        if (s->fifo_mode || cor != BMI423_USR_HIF_CONFIG_COR_CONFIG_COR) {
+            BMI423_LOG_ERROR("PIO high: check FIFO or CoW");
+            return BMI423_E_INVALID_INTERRUPT;
+        }
+        rslt = bmi423_get_regs(BMI423_REG_USR_INT_STATUS_INT1, status, sizeof(status), &s->dev);
+        if (rslt != BMI423_OK) {
+            BMI423_LOG_ERROR("Read INT_STATUS_INT1 failed: %d", rslt);
+            return rslt;
+        }
+        BMI423_LOG_WARN("INT1 at bind: 0x%02x%02x", status[1], status[0]);
+        if (sensor_get_interrupt_level(s->interrupt_pio)) {
+            BMI423_LOG_ERROR("PIO still high, abort binding");
+            return BMI423_E_INVALID_INTERRUPT;
+        }
+    }
 
     if (s->use_level_triggered_gpio_int) {
         success = sensor_register_interrupt(s->sensor_id, s->interrupt_pio, SENSOR_INTERRUPT_HIGH,
             sensor_bmi423_int_handler);
```
