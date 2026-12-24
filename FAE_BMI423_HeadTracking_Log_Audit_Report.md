# 韶音耳夹式耳机（高通 S7 + 博世 BMI423）头部追踪日志 FAE 全面健康度体检报告

- **项目 / 参考基线**：`QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta`（BMI423 I2C + Dual AHRS）
- **分析样本**：
  - [耳1.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt)（8,000 行，`14:46:56.78` ~ `14:47:52.12`，硬件时长 `55.411 s`，Sensor `ts` `423.440 s` ~ `478.851 s`）
  - [耳2.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt)（8,000 行，`14:47:04.56` ~ `14:47:50.49`，硬件时长 `45.948 s`，Sensor `ts` `417.421 s` ~ `463.369 s`）
- **工作区对照源码**：[bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c)、[bmi423_driver.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.h)、[bmi423_config.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_config.h)、[bmi423_defs.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_defs.h)、[dahrs_wrapper.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/dual_ahrs/dahrs_wrapper.c)、[dahrs_interface.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/dual_ahrs/dahrs_interface.h)、[reference_information.md](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/reference_information.md)
- **报告结构**：
  - **Executive Summary**：一页总览表（P0/P1/P2 分级 + 责任归属）
  - **Part A（博世 FAE 内部深度取证）**：面向博世内部 FAE / RD 的全量量化取证、责任边界拆分与代码级静态风险审查
  - **Part B（可直接转发韶音的客户技术反馈与整改包）**：独立成文、可直接复制发给韶音软件团队的协作版问题清单、4 组代码补丁参考片段与第二轮无丢帧复测 SOP

> [!NOTE]
> 客户日志中的行号相对当前工作区 `v1.1.5` 存在偏移（`sensor_bmi423_int_handler:661` vs 工作区 L641、`sensor_bmi423_process_data:2676` vs 工作区 L2373、`dual_ahrs_wrapper_process:289/306` vs 工作区 L262/L270），且包含客户自定义打印（`BMI423 HT stopped`、`BMI423 Sensor tap detected chip=1 int=0x400 feature=0xc0`），表明韶音已在博世参考代码上进行了工程定制。本报告所有结论均严格基于日志实测数据与 `v1.1.5` 源码交叉验证。

---

## Executive Summary（一页总览）

**总体体检结论**：BMI423 硬件中断链路、100 Hz 采样节拍与 Dual AHRS 双耳基础通信握手（`size 26` / `size 14`）**均已打通且零硬件中断丢失**；但在**驱动数据门控、日志可观测性、I2C 读取开销、头追/佩戴低功耗状态机、以及 Dual AHRS 启动时机与双耳姿态一致性**五个方面存在明确缺陷与高风险隐患，必须按 P0 → P1 → P2 顺序收敛后再进入体验精调。

| 优先级 | 编号 | 问题摘要 | 内部归属判断 | 核心实测证据 |
| :---: | :---: | :--- | :--- | :--- |
| **P0** | **#1** | **Tap 中断（`DRDY=0`）向 FIFO 与 Dual AHRS 注入重复脏样本** | **博世参考驱动缺陷** | `int=0x400`（无 DRDY 位），[耳2.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L7419-L7661) 100 帧输出周期缩短为 **99.01 个 DRDY（980.6 ms）**，数学实证脏样本已进入算法 |
| **P0** | **#2** | **100 Hz ISR `DEBUG` 刷屏导致最高 52.1% 日志丢帧 + DAHRS 诊断盲区** | **博世参考代码 + 客户日志级别** | [耳1.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt) 丢 **52.12%**（82 处断层，最大 1.61 s），[耳2.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt) 丢 **19.07%**；`init` / `session_id` / HMC / `peer_lost` / 收包计数全部不可见 |
| **P1** | **#3** | **单帧 I2C + 处理延迟 3.84~6.41 ms（占 10 ms 帧预算 40%~64%）及总线竞争** | **博世参考驱动（10 次独立传输）+ 客户 I2C 速率/共存** | 纯 I2C+`process_data` 占 **~3.37 ms**，[耳1.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt) 每 110 样本出现 >4.6 ms 周期尖峰（峰值 **6.408 ms**）；`aw93203` 读寄存器从 316 us 暴涨至 **2,921 us** |
| **P1** | **#4** | **头追启停与佩戴/低功耗脱节：未入耳与摘机后 100 Hz 与 DAHRS 均不停机** | **韶音状态机 + 博世 `SENSOR_POWER_SAVE` 未停陀螺/HO** | `BMI423 HT stopped` 后仍持续 100 Hz（**~6.85 MCPS / 18.4% CPU**）；`耳2` 入耳前 **~2.2 s** 提前开 DAHRS；双耳摘机后仍维持 **9.3~9.8 MCPS / 25%~26% CPU** |
| **P1** | **#5** | **Dual AHRS 双耳存在 11.6°~38.9° 姿态偏差、`-q → +q` 符号跳变及摘机后持续 `size 32`** | **联合排查（强关联 #4 提前启动 + 待干净日志验证 HMC/wallclock/丢包）** | 佩戴运动期间 SLERP 3D 夹角达 **24.1°~38.9°**，近静止态仍残留 **11.6°**；[耳1.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L7609-L7613) 摘机后符号翻转并连发 `size 32` |
| **P2** | **#6** | **摘戴耳夹触发 Single Tap 误报（High-G 冲击伴随 Single Tap）** | **博世默认全开三类 Tap + 客户交互配置** | 3 次 Tap 均为 `feature=0xc0`（bit6 `HIGH_G` + bit7 `SINGLE_TAP`），其中 2 次发生于佩戴/摘取动作瞬间 |
| **P2** | **#7** | **伴随 `aw93203` PIO 20 的 `PIO 60 level 0` 伪中断与 20 ms 周期性 ISR 抖动** | **韶音平台 PIO 配置 / 高优系统任务** | [耳2.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L7588) 出现 1 次 `level 0`（距 `pio 20` 仅 15 us）；两耳均存在 20 ms 周期 100~258 us ISR 调度抖动（硬件 `ts` 无损） |
| **P2** | **#8** | **`v1.1.5` 参考工程 5 处潜在代码隐患（本次日志未触发但后续集成易踩坑）** | **博世参考驱动 / 补丁** | HO 模式动态改 ODR 漏调用 `bmi423_match_odr()`、`INT_PIN_CONTROL` 赋值被注释、HMC 校准无限 `for(;;)`、`gyro_enabled` 状态漏置、`sensor_spatial_audio.c` `1<<15` 换算 |

---

# Part A：博世 FAE 内部深度取证报告

> 本部分面向博世内部 FAE 与驱动/算法研发团队，完整记录数学推演、源码缺陷定位及博世/客户责任边界，**请勿直接全文外发**（对外沟通请直接复制 **Part B**）。

## A1. 双耳统一时间轴重建与关键事件流

两份日志在同一主机抓取，存在 8 组主机拉取时间戳完全一致（`dw = 0.0 ms`）的批次终点（如 `14:47:14:224058`、`14:47:44:074354`、`14:47:44:635998`），据此精确标定两耳 Sensor 本地时钟偏移：

$$\Delta t_{\text{clock}} = \text{ts}_{\text{耳1}} - \text{ts}_{\text{耳2}} = 13.8412\text{ s}\quad (\text{8 组 } dw=0\text{ 批次均值，范围 } 13.769\text{ s} \sim 13.881\text{ s})$$

以下将全部关键事件统一换算到 **`耳2` 时间轴** $t_2 = \text{ts}_{\text{耳1}} - 13.841\text{ s}$：

```mermaid
sequenceDiagram
    participant E1 as "耳1 (99.600 Hz, -3997 ppm)"
    participant E2 as "耳2 (100.963 Hz, +9627 ppm)"
    Note over E1,E2: "t2 < 445.6 s: 双耳均未佩戴，但 BMI423 100 Hz 持续运行 (~6.85 MCPS / 18.4% CPU)"
    E2->>E2: "t2=437.68s: BMI423 HT stopped (但 100 Hz 中断未停止!)"
    E1->>E1: "t2=443.81s: Single Tap 误触 (int=0x400, feature=0xc0, 拿取耳机)"
    E1->>E1: "t2=445.67s: aw93203 in ear / prox=1 (读取耗时飙升至 2921 us!)"
    E1->>E1: "t2=446.43s: BMI423 HT stopped (入耳后仍打印一次 stopped, 中断未停)"
    Note over E2: "t2=446.53~446.83s 日志断层内: 耳2 启动 DAHRS (此时耳2尚未入耳!)"
    E2->>E1: "t2=446.83~447.05s: 耳2 发送 size 14 (10 Hz)"
    E2->>E1: "t2=447.16s: 耳2 发送 size 26 (双耳同步握手!)"
    E1->>E2: "t2=447.18s: 耳1 发送 size 26 (仅隔 ~20 ms, 证明蓝牙双向链路已通!)"
    E1->>E1: "t2=447.28s: Single Tap (int=0x400, DRDY=0) 向 DAHRS 注入脏样本!"
    E2->>E2: "t2=449.06s: aw93203 in ear / prox=1 (比 DAHRS 启动晚 ~2.2 s!)"
    E2->>E1: "t2=451.30~451.41s: 耳2 连发 2 帧 size 20 (佩戴调整/恢复特征)"
    Note over E1,E2: "t2=453.1~455.1s: 双耳在耳运动期，3D 测地夹角偏差达 24.1°~38.9°"
    Note over E1,E2: "t2=458.1s: 近静止态，双耳仍残留 11.6° 姿态偏移"
    E2->>E2: "t2=459.61s: Single Tap (int=0x400, DRDY=0) 向 DAHRS 注入脏样本 (99 DRDY 计满 100 帧!)"
    E2->>E2: "t2=460.21s: PIO 60 level 0 伪中断 + aw93203 out ear / prox=0 (unwear)"
    E1->>E1: "t2=460.27s: aw93203 out ear / prox=0 (unwear, 与耳2仅差 ~60 ms)"
    E1->>E2: "t2=461.13~465.00s: 耳1 四元数 -q 翻转为 +q，并持续发送 size 32 (462.95~463.15s 短暂降频)"
    Note over E1,E2: "摘机后至日志结束: 双耳 100 Hz 与 DAHRS 均未关闭 (~9.3~9.8 MCPS / 25%~26% CPU)"
```

| 统一时间 $t_2$ | 耳1 原始 `ts` / 行号 | 耳2 原始 `ts` / 行号 | 事件内容与 FAE 研判 |
| :---: | :--- | :--- | :--- |
| `437.68 s` | — | `437,679,390` ([L3488](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L3488)) | `耳2` 打印 `BMI423 HT stopped`，但 PIO 60 100 Hz 中断持续未停 |
| `443.81 s` | `457,653,370` ([L4618](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L4618)) | — | `耳1` 未佩戴时触发 `Single Tap`（`int=0x400, feature=0xc0`），`dhw=2,676 us` |
| `445.67 s` | `459,510,743` ([L4883](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L4883)) | — | `耳1` 入耳（`prox=1`）；此前 `aw9320x_get_irq_stat` 耗时 **2,921 us**（正常 316 us） |
| `446.43 s` | `460,272,512` ([L5015](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L5015)) | — | `耳1` 打印 `BMI423 HT stopped`（入耳后 0.76 s，随后才启动 DAHRS） |
| `446.83 s` | — | `446,837,850` ([L4789](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L4789)) | `耳2` 断层结束处 `delta=6,064 us` 倒推出断层内已发首帧 DAHRS 消息（入耳前 2.2 s！） |
| `447.16~447.18 s` | `461,023,956` ([L5154](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L5154)) | `447,159,145` ([L4861](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L4861)) | **两耳在 ~20 ms 内同时发送 `size 26`**，证实双耳 BT 同步链路已双向互通 |
| `447.28 s` | `461,126,965` ([L5188](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L5188)) | — | `耳1` 在 DAHRS 启动期触发 `Single Tap`（`dhw=2,747 us`），发生读并发并注入脏样本 |
| `449.06 s` | — | `449,065,218` ([L5129](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L5129)) | `耳2` 入耳（`prox=1`），`449.17 s` 上报 `wear_status=1` |
| `451.30~451.41 s` | — | `451,299,112` ([L5643](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L5643)) | `耳2` 连续发送 2 帧 `size 20` 消息（入耳调整后约 2.2 s） |
| `459.61 s` | — | `459,613,722` ([L7454](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L7454)) | `耳2` 在摘机前 0.6 s 触发 `Single Tap`（`dhw=5,391 us`），99 个 DRDY 即满 100 帧打印 |
| `460.21~460.27 s` | `474,111,716` ([L7424](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L7424)) | `460,210,794` ([L7595](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L7595)) | 双耳几乎同时摘机（`prox=0`，相差 ~60 ms）；`耳2` 伴随 `PIO 60 level 0` 伪中断 ([L7588](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L7588)) |
| `461.13~465.00 s` | `474,969,926` ([L7609](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L7609)) | `461,461,071` ([L7884](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L7884)) | `耳1` 四元数由 `-q` 翻转至 `+q` 并持续发送 `size 32`；`476.79~476.99 s` 短暂降频（>210 ms 无 TX）后又恢复 10 Hz `size 32` |

---

## A2. 博世 `v1.1.5` 参考驱动与 Wrapper 确认缺陷（需博世侧跟踪修复）

### 缺陷 #1（P0）：`sensor_bmi423_process_data()` 未检查 DRDY 标志，Tap 中断向算法注入重复脏样本

- **源码位置**：[bmi423_driver.c L2320–L2510](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2320-L2510)
- **机理分析**：
  - BMI423 将 `DRDY` 与 `TAP` 复用映射到同一引脚 `INT1`（`PIO 60`）。当发生敲击中断时，驱动在 `sensor_bmi423_read_setup()` 中照常发起全套读取，随后在 `sensor_bmi423_process_data()` 中只判断了 `BIT(10)`（`TAP_DET_INT1`）上报 `SENSOR_BMI423_TAP` 事件，**完全没有检查 `INT_STATUS_INT1` 的 `bit 0`（`DRDY_ACC_INT1 = 0x01`）与 `bit 1`（`DRDY_GYR_INT1 = 0x02`）**，依然无条件将当前寄存器里的旧四元数/旧 IMU 数据写入软件 FIFO 并执行 `sensor_fifo_advance_index(f)`，且 `sensor_bmi423_read_complete_ex()` 硬编码 `return 1;`。
- **日志铁证（双重实证）**：
  1. **寄存器位解码铁证**：3 次 Tap 日志均明确打印 `int=0x400 feature=0xc0`（[耳1.txt L4619](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L4619)、[L5189](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L5189)、[耳2.txt L7455](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L7455)）。对照 [bmi423_defs.h L963–L995](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_defs.h#L963-L995)：`0x400` 仅置位 `TAP_DET_INT1`，`DRDY_ACC` 与 `DRDY_GYR` **均为 0**，证实并无新 IMU/HO 帧产生。
  2. **算法调用次数数学铁证**：[dahrs_wrapper.c L57](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/dual_ahrs/dahrs_wrapper.c#L57) 每收到 **100 次** `dual_ahrs_wrapper_process()` 调用打印一次 `DRIVER OUTPUT`。在 [耳2.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt)（精确周期 `9,904.64 us`）中，除跨越 Tap 的区间外，全部 12 个连续打印间隔均为精确的 `100.00` 或 `200.00` 个 DRDY；而跨越 `L7454` Single Tap 的区间（`L7419: 459,489,925` → `L7661: 460,470,538`），时间差仅为 **`980,613 us` = `99.01` 个 DRDY**！这在数学上 100% 证明 Tap 中断额外塞入了 1 帧携带异常短 `delta_t`（`5.391 ms` / `2.747 ms`）的重复旧姿态进入 Dual AHRS（以及所有其他共用 FIFO 的算法，如 Head Gesture、Activity Recognition、Spatial Audio）。
  3. **并发窗口恶化**：在 [耳1.txt L5184–L5191](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L5184-L5191) 中，Tap 硬件沿在 DRDY I2C 读取尚未完成时到达（`hw=461,122,950`，仅晚于 DRDY `2.75 ms`），导致电平中断释放瞬间立刻二次重入 I2C 读取，直至 `461,126,965` 才结束，距下一帧 DRDY 仅剩 `3.3 ms`。

### 缺陷 #2（P0）：高频 100 Hz ISR `DEBUG` 日志刷屏 + `dahrs_wrapper.c` 可观测性严重不足

- **源码位置**：[bmi423_driver.c L641](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L641)、[dahrs_wrapper.c L261–L307](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/dual_ahrs/dahrs_wrapper.c#L261-L307)
- **日志铁证**：
  - `sensor_bmi423_int_handler()` 在每次 100 Hz 中断打印 `BMI423_LOG_DEBUG("interrupt handler, PIO %u, level %u, ts %u", ...)`。高通 S7 Pydbg 主机约每 550~650 ms 拉取一次日志缓存，100 Hz 刷屏直接打爆 Sensor Core 日志环形缓冲区：
    - [耳1.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt)：理论 5,520 帧，仅录到 2,643 条，**丢帧率 52.12%**（82 处断层，累计 29.73 s，最大 1.607 s）；
    - [耳2.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt)：理论 4,640 帧，录到 3,755 条，**丢帧率 19.07%**（21 处断层，累计 8.98 s，最大 1.377 s）。
  - **硬件零丢中断证明**：对两份日志全部 103 处断层检验 $\left|\Delta \text{hw\_ts} - \text{round}(\Delta \text{hw\_ts}/T_{\text{odr}})\cdot T_{\text{odr}}\right|$，最大余数分别仅 **`48.59 us`**（`耳1`）与 **`16.44 us`**（`耳2`），不足采样周期的 0.5%，说明硬件中断无一丢失，纯粹是日志 Ring Buffer 回绕覆盖，却恰好吞掉了两耳最关键的 `dual_ahrs_wrapper_init`（`own_mount`/`peer_mount`/`is_primary`/`session_id`）及 `耳1` 的 `wear_status=1`。
  - **Wrapper 观测盲区**：`dual_ahrs_wrapper_process_peer_message()`（[dahrs_wrapper.c L280–L307](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/dual_ahrs/dahrs_wrapper.c#L280-L307)）正常收包时无任何计数/日志；且整个工程从未周期性调用 `dual_ahrs_wrapper_get_status()` 打印 `peer_lost`、`messages_used`、`messages_foreign`、`messages_outdated`、`messages_malformed`、`request_hz`、`transmit_hz`、`center_revision`（[dahrs_interface.h L87–L99](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/dual_ahrs/dahrs_interface.h#L87-L99)），导致双耳姿态偏差与 `size 32` 原因无法单凭本轮日志一锤定音。

### 缺陷 #3（P1）：`sensor_bmi423_read_setup()` 每帧 10 次独立 I2C 传输导致 ~3.4 ms 读取开销

- **源码位置**：[bmi423_driver.c L2086–L2153](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2086-L2153)
- **机理与算法依赖审计**：
  - 当前每 10 ms 排队执行 **10 次独立 `sensor_add_transfer()`**（`int_status` + `feature_status` + 3 次 HO DMA + 3 次 Gyro Calibrator Offset DMA + `step_counter` + 30 B IMU 原始数据），即 **1,000 次 I2C 事务/秒**。
  - 实测纯 I2C + `process_data` 耗时（通过 Tap 中断到 `process_data` 日志差值直接测得）：`耳1` **3,387 us**（[L4618](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L4618)）、`耳2` **3,365 us**（[L7454](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L7454)），占整帧延迟（~4.0 ms）的 **~85%**！而 [bmi423_driver.h L117](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.h#L117) 默认配置 `BMI423_I2C_SPEED_KHZ = 1000`（1 MHz），若 1 MHz 下 ~85 字节理论线耗时 <0.9 ms，实测 3.37 ms 高度怀疑**客户侧 I2C 总线实际运行在 400 kHz** 叠加 10 次 QUPv3 事务切换开销。
  - **工作区 6 个算法 Wrapper 实查结果**：
    - `dahrs_wrapper.c` **仅读取** `quant_w/x/y/z`、`ho_ts`、`ho_valid`；
    - **仅 `head_gesture_detector_wrapper.c`（[L230–L236](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/head_gesture/head_gesture_detector_wrapper.c#L230-L236)）使用 `x[2]/y[2]/z[2]`（`gyro_calibrator_offset`）**；
    - **仅 `step_cadence_wrapper.c` / 计步功能使用 `step_count`**。
    - 若韶音当前产品未同时开启 Head Gesture 与 Step Counter，这 **4 次多余 I2C 传输（3 次 Gyro Offset DMA + 1 次 Step Counter）可按宏条件裁剪**，将每帧事务数从 10 次直接降至 6 次（减少 40% 总线占用）。

### 缺陷 #4（P1/P2）：`SENSOR_POWER_SAVE` 未关闭陀螺仪/HO 特征引擎；Tap 宏默认全开三类敲击

- **低功耗缺口**：[bmi423_driver.c L781–L796](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L781-L796) 中 `bmi423_set_power_mode(SENSOR_POWER_SAVE)` 仅调用 `bmi423_map_interrupt(s, FALSE)` 屏蔽 DRDY 中断，**未关闭陀螺仪 HPM 与 Head Orientation 特征引擎**（传感器侧仍维持毫安级高功耗；虽驱动已提供 `SENSOR_BMI423_ENABLE_DISABLE_HEAD_ORIENTATION` 与 `SENSOR_BMI423_ENABLE_DISABLE_GYRO`，但未与 `SENSOR_POWER_SAVE` 联动）。
- **Tap 误触发**：[bmi423_driver.c L884–L888](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L884-L888) 在使能 `BMI423_TAP_FEATURE` 时无条件同时置位 `en_single_tap`、`en_double_tap`、`en_triple_tap`。耳夹式耳机摘戴弹性夹紧瞬间天然产生 High-G 机械冲击，日志中全部 3 次 Tap 均呈现 `feature=0xc0`（[bmi423_defs.h L1132–L1138](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_defs.h#L1132-L1138)：`STATUS_HIGH_G | STATUS_SINGLE_TAP`），若交互不需要单击，应独立开放配置仅使能 Double/Triple Tap。

### 缺陷 #8（P2，内部静态审计预警）：`v1.1.5` 参考工程另存 5 处潜在代码隐患

以下问题在本次两份日志中尚未触发，但在客户后续开发（动态切 ODR、换 INT2 引脚、产测/App 触发自动 HMC 校准、复用高通 Spatial Audio 框架）时极易引爆，建议博世 FAE 内部建单跟踪：

1. **HO 模式下动态改 ODR 传入非法寄存器枚举值**（[bmi423_driver.c L1761–L1776](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1761-L1776)）：当 `BMI423_ENABLE_HEAD_ORIENTATION == 1` 时，`bmi423_handle_odr_request()` 漏掉了 `value = bmi423_match_odr(s->interval);`，若传感器开机后再次下发 `SENSOR_CONFIG_DATA_RATE`（如 `100`），将把原值 `100 (0x64)` 直接写入 4-bit ODR 寄存器。
2. **`SENSOR_CONFIG_BMI423_INT_PIN_CONTROL` 赋值被注释**（[bmi423_driver.c L2029–L2034](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2029-L2034)）：`//s->int_ctrl = value;` 被注释且全文件硬编码 INT1。
3. **`SENSOR_BMI423_ENABLE_DISABLE_HEAD_ORIENTATION` 开启陀螺仪后漏更新 `s->gyro_enabled`**（[bmi423_driver.c L1822–L1826](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1822-L1826)）：开启陀螺仪成功但未置 `s->gyro_enabled = TRUE`。
4. **HMC 校准轮询缺少超时保护**（[bmi423_driver.c L1099–L1183](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1099-L1183)）：`bmi423_trigger_head_orientation_calibration()` 屏蔽中断后进入无超时 `for (;;)` 死循环，若用户未点头将永久阻塞 `SENSCTRL` 任务。
5. **`framework_modify.patch` 中 `sensor_spatial_audio.c` 24-bit 加速度计仍按 16-bit 缩放**（[framework_modify.patch L265–L270](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/framework_modify.patch#L265-L270)）：`accel_conv = (float)full_scale_accel / (float)(1<<15);` 与 BMI423 24-bit 输出（`1<<24`）不匹配（若客户启用该路径的 Fusion AHRS 或未完全旁路将放大 512 倍）。

---

## A3. 韶音集成层异常与 Dual AHRS 双耳定量深度核查

### 1. 头追生命周期与佩戴状态严重脱节（P1）

- **`BMI423 HT stopped` 未真正停机**：`耳2` 在 `437.68 s`、`耳1` 在 `460.27 s` 打印 `BMI423 HT stopped` 后，BMI423 的 100 Hz PIO 60 中断从未停止，Sensor Core 持续空转 **6.6~7.1 MCPS（18%~19% CPU）**。
- **未佩戴即启动 Dual AHRS（高风险！）**：`耳1` 在 $t_2=445.67\text{ s}$ 入耳，但 `耳2` 直到 $t_2=449.06\text{ s}$ 才入耳；然而两耳在 $t_2=446.83\sim 447.18\text{ s}$ 就启动了 Dual AHRS！这意味着 **Dual AHRS 在启动前 ~2.2 s 内面对的是“一只在耳、一只在手/桌面”的非刚性配对状态**，随后 `耳2` 被强行夹到耳朵上产生剧烈相对旋转（直接对应 $t_2=451.30\sim 451.41\text{ s}$ 的两帧 `size 20` 恢复消息，并极可能污染初始中性态与双耳相对基准）。
- **摘机后未停头追**：双耳在 $t_2=460.21\sim 460.27\text{ s}$ 同步摘机（`prox=0`，`耳2` 在 `460.31 s` 置 `wear_status=0`），但直至日志结束（摘机后 3~5 s）仍持续 100 Hz 采样 + 10 Hz DAHRS 发包，维持 **9.3~9.8 MCPS（25%~26% CPU）**，且导致摘机乱放后触发 `耳1` 持续发送 `size 32` 消息。
- **`session_id` 同步风险**：[reference_information.md L194](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/reference_information.md#L194) 明确规定，两耳自开机以来调用 `dual_ahrs_wrapper_init()` 的次数必须严格一致，否则 `session_id` 错位会导致全部对端消息被静默丢弃。鉴于日志中两耳 `BMI423 HT stopped` 触发时间相差近 9 s（`437.68 s` vs `446.43 s`），必须重点核查客户的佩戴/摘机启停逻辑是否会导致单耳多调用一次 `init()`。

### 2. Dual AHRS 双耳姿态定量对比与异常研判（P1）

下表为两耳全部 `DRIVER OUTPUT DAHRS centered head * 1e7` 的归一化检验（全部 $|q| = 1.000000$，无数值溢出）、ZYX 欧拉角（Yaw/Pitch/Roll）以及在统一时间轴（$t_2 = \text{ts}_{\text{耳1}} - 13.841\text{ s}$）下对 `耳2` 做球面线性插值（SLERP）后的 **3D 测地夹角差** $\theta = 2\arccos(|\langle q_1, q_2\rangle|)$：

| 统一 $t_2$ (s) | 耳1 原始行号 & 符号 | 耳1 欧拉角 Y / P / R (°) | 耳2 SLERP 插值 Y / P / R (°) | 3D 测地夹角差 (°) | ±50 ms 时偏敏感度 (°) | 场景阶段与 FAE 研判 |
| :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| `449.08` | [L5520](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L5520) (`-q`) | `20.6 / 13.7 / 2.7` | `0.0 / 7.2 / -21.5` | **29.4°** | `28.7° ~ 30.1°` | `耳2` 刚在 `449.06 s` 入耳瞬间（单耳夹持扰动） |
| `453.10` | [L6164](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L6164) (`-q`) | `-3.4 / 12.0 / -9.6` | `1.1 / 22.8 / 12.8` | **24.1°** | `23.1° ~ 25.1°` | 双耳佩戴中，运动期偏差较大 |
| `454.10` | [L6367](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L6367) (`-q`) | `2.5 / -4.8 / 16.7` | `-10.3 / 27.8 / 8.6` | **35.3°** | `35.2° ~ 35.5°` | **异常显著**：`耳2` 前后 1 s Pitch 稳定在 `27.3°~28.1°`，而 `耳1` 为 `-4.8°`（相差 ~32°） |
| `455.10` | [L6590](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L6590) (`-q`) | `17.2 / 18.3 / 52.1` | `-7.8 / 20.7 / 12.5` | **38.9°** | `38.5° ~ 39.3°` | **峰值偏差**：`耳1` Roll 跳至 `52.1°`，而 `耳2` 前后为 `17.0° / 9.2°` |
| `458.12` | [L7044](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L7044) (`-q`) | `11.6 / 5.7 / 24.4` | `3.2 / 13.7 / 21.4` | **11.6°** | `11.6° ~ 11.6°` | **近静止态**：`耳2` 1 s 仅动 ~7°，但双耳仍存 **11.6° 稳态静态残差** |
| `459.12` | [L7162](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L7162) (`-q`) | `17.3 / 3.6 / 44.8` | `11.4 / 14.4 / 41.0` | **12.6°** | `12.0° ~ 13.3°` | 开始抬手摘机前倾，两耳运动趋势一致但差 ~12° |
| `460.12` | [L7373](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L7373) (`-q`) | `23.0 / 29.5 / 95.4` | `3.6 / 34.4 / 73.6` | **20.6°** | `20.3° ~ 21.3°` | 摘机剧烈翻转过程 |
| `461.13` | [L7609](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L7609) (`+q`) | `-64.5 / 62.8 / 19.3` | `-36.0 / 58.6 / 55.3` | **18.1°**（与 `耳2` 0.33 s 后稳态仅差 **11.4°**） | `16.8° ~ 19.6°` | **符号 `-q → +q` 跳变** + `耳1` 开始连发 `size 32`；两耳最终稳态高度趋同（`-64.5/62.8` vs `-59.4/58.9`） |

**核心物理与算法研判**：
1. **双耳融合确实在工作，而非单耳孤立运行**：两耳在 $t_2=447.16/447.18\text{ s}$ 同步发出 `size 26`，且在摘机放置后（两耳物理脱离头部）仍收敛至仅差 `11.4°` 的几乎相同四元数（`(-64.5°, 62.8°, 19.3°)` vs `(-59.4°, 58.9°, 34.2°)`），排除了“完全没收包”的最坏假设。
2. **为何仍出现 11.6° 稳态残差与 35°~39° 动态偏差？** 按优先级锁定五大嫌疑：
   - **嫌疑 A（高概率）**：`耳2` 在**未佩戴状态提前启动 DAHRS**，随后夹上耳朵产生大幅相对转动，触发单耳 Handling 恢复（[reference_information.md L274](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/reference_information.md#L274) 明确说明基于手势的恢复可能留下残余 Roll 误差）；
   - **嫌疑 B（高概率）**：**HMC 标定参数不准或左右耳 `own_mount`/`peer_mount` 交换/佩戴夹角偏移过大**（当前被日志溢出遮蔽，必须在第二轮干净日志核对 `DAHRS INITALIZATION PARAMS SUMMARY`）；
   - **嫌疑 C（中高概率）**：**`customer_get_time_map()` 墙钟同步精度不足（要求 <1 ms，极限 <5 ms）**，叠加上两耳高达 **1.363%（13,624 ppm）的 RC 晶振相对频偏**（`99.600 Hz` vs `100.963 Hz`），若时间映射未持续刷新或存在几十毫秒偏移，快动期必然产生 15°~30° 动态相位差；
   - **嫌疑 D（中概率）**：**蓝牙链路抖动/丢包/乱序**（[耳2.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt) 连续 16.3 s 锁定在 10 Hz `fast_rate_hz` 未降至慢速模式，且 `耳1` 摘机后持续发送 `size 32`，疑似处于持续重同步/状态同步或 `peer_lost` 临界态）；
   - **嫌疑 E（已证实）**：**Tap 脏样本注入**（`耳1` 在启动第 10 帧就被注入 1 帧异常 `delta_t=2.75 ms` 的旧数据）。
3. **四元数双覆盖符号翻转风险（`-q → +q`）**：[耳1.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt) 在佩戴期全程输出 $w < 0$（`-0.99 ~ -0.67`），而在 [L7609](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L7609) 翻转为 $w = +0.6651$。虽然 $q$ 与 $-q$ 对应同一 3D 旋转，但若高通空间音频渲染端或插值器未做半球规范化（canonicalize $w \ge 0$）或最短弧点积检查，符号跳变将引发声场瞬间 360° 甩头跳变/爆音。
4. **`耳1` 摘机后持续发送 `size 32` 消息与短暂降频**：[耳1.txt L7613](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L7613)（摘机后 0.87 s）起消息由 `size 14` 切为 `size 32`（协议上限 `DAHRS_INTF_MESSAGE_MAX_BYTES = 39`），期间在 `476.787 s ~ 476.994 s` 曾连续 21 个 DRDY（>210 ms）未发包（疑似静止降频），但随后 `478.635 s` 又恢复 10 Hz `size 32`。需在第二轮日志结合 `dual_ahrs_wrapper_get_status()` 确认 `耳2` 是否正常接收并消费了这些 `size 32` 报文（特别是排查蓝牙传输通道 MTU/缓冲区是否截断或丢弃了 >20 字节的报文！**注意 BLE 默认 ATT payload 恰好是 20 字节，而 `耳2` 发的最大普通包是 20 字节，若客户蓝牙转发通道对 >20 B 或 >26 B 有限制，`size 32` 将永远无法送达对端从而反复重发！**）。

> [!IMPORTANT]
> **高价值线索（蓝牙 MTU / 帧长上限排查）**：[耳1.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt) 发出 `size 32` 后连续 13 次（跨越近 4 秒）未能切回 `size 14`，务必让客户立即核查双耳镜像/TWS 私有同步通道的最大单包字节数是否 **$\ge 39$ 字节**（`DAHRS_INTF_MESSAGE_MAX_BYTES`），切勿被 20 B / 28 B / 31 B 的内部消息结构体截断或直接 `return error` 丢弃！

---

## A4. 中断、I2C 延迟与 CPU 功耗全量量化统计

| 指标项 | [耳1.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt) 实测 | [耳2.txt](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt) 实测 | 工程评估 |
| :--- | :--- | :--- | :--- |
| **硬件采样周期 / 实测 ODR** | `10,040.13 us` / `99.600 Hz` (`-3,997 ppm`) | `9,904.64 us` / `100.963 Hz` (`+9,627 ppm`) | 内部 RC 容差正常；两耳相对频偏 `1.363%`，依赖 `wallclock` 同步 |
| **日志丢帧率 / 断层数 / 最大断层** | **52.12%** / 82 处 / `1,606.5 ms` | **19.07%** / 21 处 / `1,376.8 ms` | **P0 阻塞**：`int_handler` DEBUG 刷屏所致（硬件零丢帧） |
| **ISR 响应延迟 (min / p50 / p99 / max)** | `11 / 27 / 111 / 956 us`（40 次 >60 us） | `12 / 27 / 76 / 258 us`（47 次 >60 us） | 20 ms 周期性 100~258 us 调度抖动；`956 us` 系 Tap 撞上 DRDY I2C 禁中断窗口 |
| **伪中断 (`level 0`)** | 0 次 | **1 次**（[L7588](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L7588)，距 `aw93203 pio 20` 仅 15 us） | 被驱动 `if(level)` 安全忽略，但建议核查 PIO bank 共享与电平中断配置 |
| **纯 I2C + `process_data` 耗时** | `3,387 us`（[L4618](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L4618)） | `3,365 us`（[L7454](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳2.txt#L7454)） | **占比 ~85%**，系 10 次独立 I2C 传输 + 疑似 400 kHz 总线所致 |
| **ISR → DAHRS TX 耗时 (min / p50 / avg / p95 / max)** | `3,965 / 4,072 / 4,200 / 4,791 / 6,408 us` | `3,841 / 3,916 / 3,958 / 4,191 / 4,554 us` | 占 10 ms 预算 **40%~64%**；`耳1` 每 **110 样本 (`1.1044 s`)** 规律出现 >4.6 ms 尖峰（需核查是否开启了其他周期算法/IPC） |
| **`aw93203` 读中断状态耗时** | 正常 `316 us`；**竞争时 `2,921 us`**（[L4879](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L4879)） | 正常 `316~317 us` | 与 BMI423 并发时出现 +2.6 ms 等待（I2C 总线共享或 `SENSDATA` 串行排队） |
| **CPU MCPS — 未开 DAHRS (含 `HT stopped`)** | `6.583~7.169` (avg `6.873`) / **18.5% CPU** | `6.733~7.071` (avg `6.850`) / **18.3% CPU** | **严重浪费**：停头追后 100 Hz 未休眠 |
| **CPU MCPS — DAHRS 运行中 (佩戴)** | `9.373~9.786` (avg `9.542`) / **25.2% CPU** | `9.105~9.258` (avg `9.167`) / **24.3% CPU** | DAHRS 增量约 `+2.3~2.7 MCPS`（+6%~7% CPU） |
| **CPU MCPS — 摘机后 (`prox=0`)** | `9.832` ([L7453](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/耳1.txt#L7453)) / **26% CPU** | `9.290~9.439` (avg `9.365`) / **25.0% CPU** | 摘机后未停 DAHRS 与 IMU，深睡占比持续 `0%`（注：Pydbg 抓取本身也会投票抑制深睡，但 25% 活跃 CPU 为真实算力消耗） |

---

# Part B：韶音团队技术反馈与整改指南（可直接转发）

> 以下内容可直接复制发送给韶音软件与系统集成团队。

## 一、日志检查总体结论

我们对贵司提供的两份高通 S7 平台 BMI423 头追日志（`耳1.txt`、`耳2.txt`）进行了逐帧时序与 Dual AHRS 交叉分析。好消息是：**BMI423 硬件中断非常稳定（两耳零硬件丢帧，采样率 99.60 Hz / 100.96 Hz 符合内部晶振规格），且双耳 Dual AHRS 蓝牙同步握手已基本打通**（对齐时间轴后两耳在 ~20 ms 内同时完成 `size 26` 同步，摘机后姿态亦保持高度相关）。

同时，日志暴露出 **5 项需要优先处理的问题（2 项 P0、3 项 P1）** 及 **2 项建议优化项（P2）**，具体定位与参考修改方案如下：

---

## 二、问题分级清单与定位依据

### 【P0-1】Tap 敲击中断在无新 IMU/HO 数据时（`DRDY=0`）向 FIFO 与 Dual AHRS 注入了重复脏样本
- **现象与依据**：日志中 3 次 Single Tap 触发（`耳1` `457.65 s` / `461.12 s`，`耳2` `459.61 s`）打印 `int=0x400 feature=0xc0`。按 BMI423 寄存器定义，`0x400` 仅置位了 `TAP_DET_INT1`，而 `DRDY_ACC (bit 0)` 与 `DRDY_GYR (bit 1)` 均为 `0`。由于当前 `sensor_bmi423_process_data()` 未校验 DRDY 位，驱动仍向 FIFO 推入了一帧旧四元数。
- **实证**：`耳2` 正常每 100 个 DRDY（990.5 ms）输出一次 `DRIVER OUTPUT DAHRS`，而在跨越 `459.61 s` Tap 的窗口（`459.490 s → 460.471 s`）仅经过 **99 个 DRDY（980.6 ms）** 就触发了第 100 次打印，直接证实异常短间隔（2.75 ms / 5.39 ms）的重复样本已送入 `dual_ahrs_wrapper_process()`。
- **整改方案**：应用下方 **Patch 1**，仅当 `DRDY_ACC | DRDY_GYR` 置位时才写入 FIFO 并推进索引，非 DRDY 中断（纯 Tap / Motion）仅发事件并返回 `0`。

### 【P0-2】100 Hz 中断 `DEBUG` 日志刷屏导致 19%~52% 日志丢失，关键 Dual AHRS 状态不可见
- **现象与依据**：`sensor_bmi423_int_handler` 每 10 ms 打印一次 `DEBUG` 日志，导致 Sensor 日志环形缓冲区频繁溢出（`耳1` 丢失 **52.1%** 日志、最大断层 1.61 s；`耳2` 丢失 **19.1%**），淹没了 `dual_ahrs_wrapper_init`（HMC、`is_primary`、`session_id`）等关键初始化日志；同时当前缺少 `dual_ahrs_wrapper_process_peer_message()` 收包计数及 `dual_ahrs_wrapper_get_status()` 状态打印。
- **整改方案**：应用下方 **Patch 2**，关闭/降级 100 Hz ISR `DEBUG` 打印，并在 `dahrs_wrapper.c` 中加入 1 Hz 周期性状态摘要打印。

### 【P1-3】单帧 I2C + 处理耗时达 3.84~6.41 ms（占 10 ms 预算 40%~64%），且与 `aw93203` 存在竞争
- **现象与依据**：实测纯 I2C 读取 + `process_data` 耗时约 **3.37 ms**，加上算法后平均 **3.96~4.20 ms**，`耳1` 周期性出现 **4.6~6.41 ms** 尖峰；当 Tap 紧跟 DRDY 到达时，两次读取叠加极易逼近 10 ms 周期上限。另实测 `耳1` 入耳时刻 `aw9320x_get_irq_stat` 耗时由常规 `316 us` 暴涨至 `2,921 us`。
- **整改方案**：
  1. 核查 QUPv3 I2C 实际总线速率是否配置到了 **1 MHz**（参考驱动 `BMI423_I2C_SPEED_KHZ = 1000`；若当前运行在 400 kHz 且硬件上拉满足，建议提升至 1 MHz）；
  2. 参考 **Patch 3**，按实际开启的算法裁剪 `sensor_bmi423_read_setup()` 中不必要的传输（若未启用 Head Gesture，可裁剪 3 次 `gyro_calibrator_offset` DMA 传输；若未启用计步，关闭 `BMI423_ENABLE_STEP_COUNTER` 裁剪 1 次传输，每帧从 10 次降至 6 次）。

### 【P1-4】头追启停与佩戴状态/功耗管理未完全联动
- **现象与依据**：
  1. 打印 `BMI423 HT stopped` 后（`耳2` `437.68 s`、`耳1` `460.27 s`）及双耳摘机后（`prox=0 (unwear)`），BMI423 的 100 Hz 中断与 Dual AHRS 均未停止，Sensor 核心持续消耗 **18%~19% CPU（~6.85 MCPS，仅 IMU）** 至 **24%~26% CPU（~9.2~9.8 MCPS，IMU + DAHRS）**；
  2. `耳2` 在检测到入耳前 **~2.2 s** 就已启动 Dual AHRS（`446.83 s` 启动 vs `449.06 s` 入耳）。在单耳未佩戴时提前启动 Dual AHRS，随后佩戴上耳的剧烈相对转动会立即扰动初始中性参考并触发单耳处理恢复。
- **整改方案**：参考 **Patch 4**，建议在**双耳均确认入耳（或用户明确开启头追且佩戴稳定）后同步触发双耳 `dual_ahrs_wrapper_init()`**；在停止头追/摘机后，关闭 Dual AHRS 处理并调用驱动接口关闭 DRDY 中断、陀螺仪及 HO 特征引擎（若需保留敲击唤醒，仅保留低功耗加速度计 + Tap 中断映射即可）。

### 【P1-5】Dual AHRS 双耳姿态偏差（11.6°~38.9°）、四元数符号翻转与 `size 32` 报文核查
- **现象与依据**：
  1. 统一时间轴对齐后，双耳在佩戴运动期间（`14:47:40~42`）3D 夹角偏差达 **24.1°~38.9°**，近静止态（`14:47:45`）仍存在 **11.6°** 稳态偏移；
  2. `耳1` 输出四元数在佩戴期全程为负实部（$w < 0$），在摘机后（`474.97 s`）翻转为正实部（$w > 0$）；
  3. `耳1` 在摘机后（`474.98 s` 起）持续发送 `size 32` 报文（连续 13 帧未切回 `size 14`），而 `耳2` 始终为 `size 14`。
- **重点核查项（强烈建议优先确认）**：
  1. **蓝牙转发通道单包上限**：Dual AHRS 协议规定消息最大为 **`DAHRS_INTF_MESSAGE_MAX_BYTES = 39` 字节**。请务必核查双耳间传输 `send_fn` 的蓝牙私有通道/镜像链路是否支持 **≥ 39 字节** 完整透传（切勿在 20 B / 28 B / 31 B 处截断或丢弃 `size 32` 报文！）；
  2. **HMC 参数与左右耳配置**：在第二轮干净日志中核对两耳 `DAHRS INITALIZATION PARAMS SUMMARY`，确认已完成 HMC 标定、两耳 `is_primary` 分别为 `1` 和 `0`、`own_mount` / `peer_mount` 互换正确且 `session_id` 严格一致；
  3. **墙钟同步精度**：两耳内部时钟频偏约 1.36%，请确认 `customer_get_time_map()` 在运行期持续更新且双耳 `wallclock` 对齐误差 **< 1 ms（上限 < 5 ms）**；
  4. **下游四元数符号规范化**：空间音频渲染器消费 `centered_head` 前建议统一做半球规范化（若 $w < 0$ 则对四元数整体取反 $-q$），避免双覆盖符号跳变引入插值异常。

### 【P2-6 & P2-7】建议同步优化项
- **摘戴耳夹 Single Tap 误触**：3 次误报均为 `feature=0xc0`（`HIGH_G + SINGLE_TAP`）。若产品交互仅需双击/三击，建议在 `bmi423_enable_disable_feature()` 中将 `en_single_tap` 置 `0`（或根据耳夹结构调优 Tap 阈值）。
- **PIO 电平中断与 20 ms 抖动**：`耳2` 在 `460,210,067` 出现 1 次 `PIO 60 level 0` 回调（早于 `aw93203 pio 20` 仅 15 us），虽已被驱动安全拦截，建议顺手复核 `PIO 60` 与 `PIO 20` 是否共享中断 bank 或 `SENSOR_CONFIG_BMI423_LEVEL_TRIGGERED_INT` 配置；另外两耳存在 20 ms 周期性 100~258 us ISR 延迟抖动（硬件捕获时间戳无损，暂不影响精度）。

---

## 三、可直接参考的代码补丁片段

> 以下补丁基于博世 `v1.1.5` 参考基线编写，贵司可按实际定制行号合入对应位置。

### Patch 1（P0）：`bmi423_driver.c` 按 DRDY 位门控 FIFO 推送，杜绝 Tap 注入脏样本

```c
/* 修改函数签名：返回本次实际写入 FIFO 的样本数 (0 或 1) */
static uint16_t sensor_bmi423_process_data(sensor_id_t sensor_id,
                                           const uint8_t *raw_data_ptr,
                                           sensor_fifo_t *f,
                                           fifo_item_t *fi_ptr)
{
    /* ... 保留原有局部定义与 Any/No-Motion、TAP 中断解析与事件上报 ... */

    uint16_t int_status_val = interrupt_status[s->dev.dummy_byte] |
                              ((uint16_t)interrupt_status[s->dev.dummy_byte + 1] << 8);
    bool has_drdy = ((int_status_val &
                      (BMI423_USR_INT_STATUS_INT1_DRDY_ACC_INT1_MSK |
                       BMI423_USR_INT_STATUS_INT1_DRDY_GYR_INT1_MSK)) != 0);

    /* 若本次中断仅由 Tap / Generic Motion 触发且无新 IMU 数据，不写入 FIFO */
    if (!has_drdy) {
        return 0;
    }

    /* ... 保留原有 IMU / Head Orientation / ho_ts / step_count 组装与 sensor_fifo_advance_index(f) ... */
    return 1;
}

static uint16_t sensor_bmi423_read_complete_ex(sensor_id_t sensor_id, const uint8_t *raw_data_ptr)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);
    sensor_fifo_t *f = sensor_get_fifo(sensor_id);
    fifo_item_t *fi_ptr = sensor_fifo_index_ptr(f);
    uint16_t items_added = 0;

    if (!s->fifo_mode) {
        items_added = sensor_bmi423_process_data(sensor_id, raw_data_ptr, f, fi_ptr);
    } else {
        sensor_bmi423_process_fifo_data(sensor_id, raw_data_ptr, f, fi_ptr);
        items_added = 1;
    }

    if (s->use_level_triggered_gpio_int) {
        (void)sensor_enable_interrupt(s->interrupt_pio);
    }

    return items_added;
}
```

### Patch 2（P0）：降噪 100 Hz ISR 日志 + `dahrs_wrapper.c` 增加双耳收包与状态周期诊断

1. **在 `bmi423_driver.c` 的 `sensor_bmi423_int_handler()` 中**：将 100 Hz `BMI423_LOG_DEBUG` 改为 `BMI423_LOG_VERBOSE`（或临时注释），释放日志环形缓冲带宽。
2. **在 `dahrs_wrapper.c` 中补充诊断统计**（每秒输出一次 `dual_ahrs_wrapper_get_status()` 及对端收包统计，开销极低）：

```c
/* 1) 在 dahrs_data_t 结构体增加收包统计字段 */
typedef struct dahrs_data {
    /* ... 原有字段 ... */
    uint32_t rx_peer_msg_count;
    uint16_t rx_peer_last_size;
    uint16_t tx_last_size;
} dahrs_data_t;

/* 2) 在 dual_ahrs_wrapper_process() 的每 100 帧 (1 Hz) 日志块中追加状态与时间戳摘要 */
    if (g_dahrs_data.logging_count % g_dahrs_data.logging_every == 0)
    {
        dahrs_intf_status_t st = { 0 };
        (void)dahrs_intf_get_status(&g_dahrs_data.dahrs_instance, &st);

        BMI423_ALGO_LOG_INFO("DRIVER OUTPUT DAHRS centered head * 1e7: %d %d %d %d",
                             (int)(output.centered_head[0] * 1e7f), (int)(output.centered_head[1] * 1e7f),
                             (int)(output.centered_head[2] * 1e7f), (int)(output.centered_head[3] * 1e7f));
        BMI423_ALGO_LOG_INFO("DAHRS STAT: ts=%u ho_ts=%u peer_lost=%u used=%u foreign=%u outdated=%u malformed=%u req_hz=%u tx_hz=%u rev=%u rx_cnt=%u rx_sz=%u",
                             (unsigned int)fifo_data->ts_xyz3_quaternion_temp_int32.ts,
                             (unsigned int)fifo_data->ts_xyz3_quaternion_temp_int32.ho_ts,
                             (unsigned int)st.peer_lost,
                             (unsigned int)st.messages_used,
                             (unsigned int)st.messages_foreign,
                             (unsigned int)st.messages_outdated,
                             (unsigned int)st.messages_malformed,
                             (unsigned int)st.request_hz,
                             (unsigned int)st.transmit_hz,
                             (unsigned int)st.center_revision,
                             (unsigned int)g_dahrs_data.rx_peer_msg_count,
                             (unsigned int)g_dahrs_data.rx_peer_last_size);
        g_dahrs_data.logging_count = 0;
    }

/* 3) 在 dual_ahrs_wrapper_process_peer_message() 入口统计对端收包 */
    g_dahrs_data.rx_peer_msg_count++;
    g_dahrs_data.rx_peer_last_size = size;
```

*(注：同步建议将 `Sending DAHRS message of size %d` 降为仅在 `size != g_dahrs_data.tx_last_size` 变化时打印，进一步减少 10 Hz 日志占用。)*

### Patch 3（P1）：按需裁剪 I2C 传输次数与关闭未用 Single Tap

```c
/* 1) 在 bmi423_config.h 中按项目实际启用的功能裁剪 */
#define BMI423_ENABLE_STEP_COUNTER             0  /* 若未启用计步/步频，关闭可省 1 次 I2C 传输 */
#define BMI423_ENABLE_GYRO_CALIBRATOR_READ     0  /* 仅 Head Gesture 需要；纯 Dual AHRS 关闭可省 3 次 DMA 传输 */
#define BMI423_ENABLE_SINGLE_TAP               0  /* 若耳夹仅需双击/三击，关闭单击防止摘戴误报 */

/* 2) 在 sensor_bmi423_read_setup() 中用 #if BMI423_ENABLE_GYRO_CALIBRATOR_READ 包裹 gyro_calibrator_offset 的 3 次传输 */
/* 3) 在 bmi423_enable_disable_feature() 的 case BMI423_TAP_FEATURE 中：*/
    case BMI423_TAP_FEATURE:
        feat_io_2.en_single_tap = BMI423_ENABLE_SINGLE_TAP ? target : 0;
        feat_io_2.en_double_tap = target;
        feat_io_2.en_triple_tap = target;
        break;
```

### Patch 4（P1）：头追启停、佩戴联动与四元数规范化检查清单

1. **双耳启动门控**：等双耳佩戴状态均稳定为 `in-ear` 且完成 `peer_mount` 交换与 `wallclock` 就绪后再同步调用两耳 `dual_ahrs_wrapper_init()`，确保 `session_id` 一致。
2. **停止头追 / 摘机低功耗闭环**：停止头追时，先停止调用 `dual_ahrs_wrapper_process()`，再依次通过 `sensor_configure()` 下发 `SENSOR_BMI423_ENABLE_DISABLE_HEAD_ORIENTATION = 0`、`SENSOR_BMI423_ENABLE_DISABLE_GYRO = 0` 及 `SENSOR_CONFIG_POWER_MODE = SENSOR_POWER_SAVE`（仅留 Tap 唤醒或完全下电）。
3. **下游渲染侧四元数符号规范化**：
   ```c
   if (centered_head[0] < 0.0f) {
       centered_head[0] = -centered_head[0];
       centered_head[1] = -centered_head[1];
       centered_head[2] = -centered_head[2];
       centered_head[3] = -centered_head[3];
   }
   ```

---

## 四、第二轮无丢帧复测 SOP 与验收标准

合入 **Patch 1 + Patch 2**（建议同步合入 **Patch 3**）后，请按如下标准流程同步抓取左右耳日志回传，以便我们一次定位剩余姿态偏差：

1. **日志命名与标注**：明确标注文件名对应 **左耳 / 右耳** 及 **Primary (`is_primary=1`) / Secondary (`is_primary=0`)**。
2. **抓包起止范围**：从**开机前或头追启动前（包含 HMC 标定与 `dual_ahrs_wrapper_init` 完整打印）**开始记录，直至摘机并停止头追后 5 秒结束。
3. **标准动作序列（约 30~40 秒）**：
   - `0~5 s`：双耳均已稳固佩戴在耳上，触发开启头追（包含 `dual_ahrs_wrapper_init`），保持头部正向静止 5 秒；
   - `5~15 s`：缓慢清晰地依次做“左转 ~45° → 回正 → 右转 ~45° → 回正 → 抬头 ~30° → 低头 ~30° → 回正”；
   - `15~20 s`：手动轻触/微调单侧耳夹并保持静止 3 秒（验证单耳 Handling 恢复）；
   - `20~25 s`：在头追运行中轻敲耳机触发一次 Tap（验证 **Patch 1** 后 Tap 不再影响 100 帧采样周期）；
   - `25~35 s`：摘下双耳放置桌面（验证头追停止、低功耗切换及无 `size 32` 重发滞留）。
4. **量化验收目标**：
   - 日志丢帧率 **= 0%**，完整可见 `DAHRS INITALIZATION PARAMS SUMMARY`；
   - `DAHRS STAT` 中 `peer_lost = 0`、`messages_foreign = 0`、`messages_malformed = 0`、`messages_outdated ≈ 0`、`messages_used` 随时间稳定单调增长；
   - 同步时刻双耳 `ho_ts` 差值 **< 5 ms（目标 < 1 ms）**；
   - 佩戴静止与常规转头场景下，双耳 `centered_head` 3D 夹角偏差收敛至 **< 3°~5°**；
   - 单帧 ISR → DAHRS 耗时目标 **< 2.5 ms**，停止头追/摘机后 BMI423 DRDY 中断清零、Sensor CPU 显著回落。
