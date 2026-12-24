# Bosch BMI423 在高通 S7 (QCC7226/QCC7228) 耳机平台驱动与算法包深度解读指南（FAE 专家手册）

- **适用软件包**：`QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta`（驱动版本 `v1.1.5`，底层 API `BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0`）
- **目标主控平台**：Qualcomm S7 音频平台（`QCC7226` / `QCC7228`），ADK 传感器子系统路径 `<ADK_ROOT>/sensor/qcc722x/sensor_hub/`
- **配套参考修复补丁**：[bmi423_fae_reference_fixes.patch](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/docs/bmi423_fae_reference_fixes.patch)（不改动原厂交付目录，独立提供 P0/P1 缺陷修复参考）

---

## 目录与 FAE 角色速查导读

### 按场景阅读路径
1. **新接手项目的 FAE（30 分钟建立全景认知）**：阅读 **第 0 章（文件全景地图）** → **第 1 章（架构、24-bit 位宽与双互斥 RAM Patch 机制）** → **第 2 章（软件锁隧道与 6 大 Host 算法契约表）**。
2. **指导客户集成与移植（按 SOP 逐项打勾）**：直接阅读 **第 3 章（客户移植五步法 SOP、内存池核算、物理量换算、HMC 掉电保存与双耳真机化改造清单）**，并同步评估合入 [bmi423_fae_reference_fixes.patch](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/docs/bmi423_fae_reference_fixes.patch)。
3. **一线紧急排障支持（Log / 寄存器秒级定位）**：直接跳转 **第 4 章（源码审计发现的 10 个隐藏缺陷）** → **第 5 章（12 类高频故障排障矩阵）** → **第 6 章（日志规范与寄存器 Dump 速查字典）**。

### 章节索引
- [0. 交付包目录结构与文件职责地图](#0-交付包目录结构与文件职责地图)
- [第一部分：软件架构与核心代码深度解读](#第一部分软件架构与核心代码深度解读)
  - [1.1 软硬件四层全景架构与 FreeRTOS 双任务模型](#11-软硬件四层全景架构与-freertos-双任务模型)
  - [1.2 BMI423 硬件接口、数据位宽与寄存器访问机制](#12-bmi423-硬件接口数据位宽与寄存器访问机制)
  - [1.3 双互斥 RAM Patch 机制（TAP 版 vs FIFO 版）](#13-双互斥-ram-patch-机制tap-版-vs-fifo-版)
  - [1.4 核心状态机与数据通路剖析（上电、中断、10 笔异步传输、HMC 校准）](#14-核心状态机与数据通路剖析上电中断10-笔异步传输hmc-校准)
  - [1.5 片上 Feature Engine 功能配置细节](#15-片上-feature-engine-功能配置细节)
  - [2. Host 算法架构、软件锁（License）隧道与 6 大算法逐一拆解](#2-host-算法架构软件锁license隧道与-6-大算法逐一拆解)
- [第二部分：客户移植五步法 SOP 与工程核查表](#第二部分客户移植五步法-sop-与工程核查表)
  - [3.1 Phase 1：硬件原理图与管脚核查清单](#31-phase-1硬件原理图与管脚核查清单)
  - [3.2 Phase 2：高通 ADK 框架补丁（`framework_modify.patch`）逐文件拆解与内存预算](#32-phase-2高通-adk-框架补丁framework_modifypatch逐文件拆解与内存预算)
  - [3.3 Phase 3：功能裁剪（`bmi423_config.h`）、物理单位换算公式与 HMC 掉电恢复](#33-phase-3功能裁剪bmi423_configh物理单位换算公式与-hmc-掉电恢复)
  - [3.4 Phase 4：双耳融合算法（Dual AHRS）真机产品化改造必做清单](#34-phase-4双耳融合算法dual-ahrs真机产品化改造必做清单)
  - [3.5 Phase 5：量产上线验收 Checklist](#35-phase-5量产上线验收-checklist)
- [第三部分：源码隐藏缺陷审计、客户排障矩阵与寄存器字典](#第三部分源码隐藏缺陷审计客户排障矩阵与寄存器字典)
  - [4. 源码深度审计：10 个隐藏缺陷与设计隐患（P0 / P1 / P2）](#4-源码深度审计10-个隐藏缺陷与设计隐患p0--p1--p2)
  - [5. 客户常见软件问题 12 大场景排障矩阵](#5-客户常见软件问题-12-大场景排障矩阵)
  - [6. FAE 抓 Log 规范与 `#DUMP REG#` 寄存器速查字典](#6-fae-抓-log-规范与-dump-reg-寄存器速查字典)

---

## 0. 交付包目录结构与文件职责地图

| 模块分类 | 文件路径 | 核心职责与 FAE 关注重点 |
| :--- | :--- | :--- |
| **发布说明** | [release_note.md](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/release_note.md) | 记录 `v1.0.0` → `v1.1.5` 演进历史（FIFO 24-bit 时间戳溢出修复、Dual AHRS 集成、Heartbeat 看门狗、HMC API 等） |
| **参考手册** | [reference_information.md](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/reference_information.md) | 官方简要集成说明、HMC 3 种校准模式流程、Dual AHRS 蓝牙同步与墙钟约束 |
| **高通适配驱动** | [bmi423_config.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_config.h) | 编译期总开关（Head Orientation、Step Counter、TAP、FIFO、Log、Dump、Heartbeat 及各特性参数） |
| **高通适配驱动** | [bmi423_driver.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.h) | 对外配置枚举 `SENSOR_CONFIG_BMI423_*`、事件消息 ID、量程常量、算法总线隧道结构体 `algo_transfer_data` |
| **高通适配驱动** | [bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c) | 核心驱动实现（2,632 行）：挂接高通 `sensor_driver_functions_t` 回调、6 步上电、DMA 读取、FIFO/非 FIFO 数据打包、HMC 校准状态机 |
| **高通适配驱动** | [bmi423_driver_version.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver_version.h) | 驱动版本号宏 `1.1.5`（上电首条日志打印验证版本） |
| **ADK 框架补丁** | [framework_modify.patch](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/framework_modify.patch) | 替换 ADK 默认 `lsm6ds` 为 `bmi423`、扩容 `SENSCTRL` 栈、新增 `0x84`/`0x85` FIFO 元素结构体、串接空间音频与 6 大算法示例 |
| **Bosch 底层 API** | [bmi423_common.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_common.c) / [bmi423_defs.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_defs.h) | Chip ID (`0x00AB`) 校验、I2C/SPI 统一 2 字节 Dummy 剥离、寄存器地址与位域掩码总表 |
| **Bosch 底层 API** | [bmi423_dma_common.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_dma_common.c) | Feature Engine 扩展配置/输出空间的间接 DMA 读写协议（`0x3B` / `0x3C` / `0x3D`） |
| **Bosch 底层 API** | [bmi423_ram_image_upload.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_ram_image_upload.c) | 按 `read_write_len`（64B）分块将耳机专用固件写入芯片片上 SRAM |
| **Bosch 底层 API** | [bmi423_head_motion_reg.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_head_motion_reg.c) | 存放两套编译期互斥的 Hearable RAM Patch 数组（TAP 版 `0x3C00` 与 FIFO 版 `0x3800`）及 HMC 寄存器封装 |
| **算法公共层** | [bosch_common_utils.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/bosch_common/bosch_common_utils.c) | 32→64 位时间戳累加、24-bit 降采样器、滑动均值降采样器、**算法软件锁 I2C/SPI 隧道通信桥** |
| **预编译算法库** | `algorithms/libbst_algo.a` / `libdual_ahrs.a` | RISC-V/Kalimba 工具链编译的闭源核心算法库（`libbst_algo.a` 约 174 KB 含前 5 个算法；`libdual_ahrs.a` 约 86 KB 含双耳融合） |
| **6 大算法封装** | `algorithms/<algo_name>/*_wrapper.c` | 将高通 `fifo_item_t` 数据解包、单位换算、降采样后喂给闭源静态库接口（详见第 2 章） |

---

# 第一部分：软件架构与核心代码深度解读

## 1.1 软硬件四层全景架构与 FreeRTOS 双任务模型

高通 QCC7226 / QCC7228 耳机芯片内部包含专用的 **Sensor Hub 子系统**（运行 FreeRTOS）。Sensor Hub 框架采用严格分离的双任务架构：
- **`SENSCTRL`（控制任务，优先级 `2`）**：负责传感器总线创建、上电初始化（`post_power_on` = `sensor_bmi423_on`）、下电（`pre_power_off` = `sensor_bmi423_off`）、同步参数配置（`sensor_configure` / `sensor_get_configuration`）、RAM Patch 下载以及 HMC 校准轮询。
- **`SENSDATA`（数据任务，优先级 `3`）**：由 GPIO 中断（ISR 调用 `sensor_read(sensor_id, 0)`）或定时器唤醒，串行执行 `read_setup`（提交 QUPv3 异步 DMA 传输链表）→ QUPv3 总线完成回调 → `read_complete_ex`（解析原始字节流、压入软件环形 FIFO 并向应用层 `app_sensor_task_handler` 投递 `SENSOR_MESSAGE_DATA_READY`）。

```mermaid
flowchart TD
    subgraph APP["应用与算法层 (App Task / Sensor Client)"]
        AM["app_main.c / sensor_chain.c"]
        SA["sensor_spatial_audio.c (单耳空间音频)"]
        W1["head_gesture (摇头/点头/歪头)"]
        W2["activity_recognition (pAIce 运动识别)"]
        W3["neck_monitor (颈椎低头角)"]
        W4["sedentary_reminder (久坐提醒)"]
        W5["step_cadence (步频计算)"]
        W6["dual_ahrs (TWS 双耳融合 + BT 对端同步)"]
        BCU["bosch_common_utils.c (降采样 + 软件锁总线隧道)"]
        LIBS["闭源静态库: libbst_algo.a + libdual_ahrs.a"]
    end

    subgraph SHF["高通 QCC722x Sensor Hub 框架层 (FreeRTOS)"]
        SCTRL["SENSCTRL 任务 (Prio 2, Stack 必须 >= 1024)\n负责 on/off/set_config/RAM Patch/HMC 校准"]
        SDATA["SENSDATA 任务 (Prio 3)\n负责 read_setup -> QUPv3 DMA -> read_complete_ex"]
        SFIFO["软件环形 FIFO (fifo_item_t: 0x84 非FIFO / 0x85 FIFO)"]
    end

    subgraph DRV["BMI423 驱动适配层 (drivers/)"]
        BDRV["bmi423_driver.c (sensor_driver_functions_t)"]
        BAPI["bmi423_api/* (common / dma_common / ram_image_upload / head_motion_reg)"]
    end

    subgraph HW["BMI423 物理芯片 (I2C 1MHz @ 0x68 / SPI 5MHz Mode 0)"]
        REGS["User Regs (0x00~0x7F) + 24-bit Acc/Gyr + SensorTime"]
        DMA["DMA 间接窗口 (0x3B CTRL / 0x3C TX / 0x3D RX)"]
        FE["片上 Feature Engine (SRAM Patch: 0x3C00 TAP版 或 0x3800 FIFO版)\nHead Orientation + HMC + Gyro Offset + Step Counter + TAP + Any/No-Motion"]
    end

    AM --> SA & W1 & W2 & W3 & W4 & W5 & W6
    W1 & W2 & W3 & W4 & W5 & W6 --> LIBS
    LIBS -->|"初始化软件锁校验"| BCU
    BCU -->|"SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_*"| SCTRL
    SCTRL --> BDRV
    SDATA --> BDRV
    SDATA --> SFIFO -->|"SENSOR_MESSAGE_DATA_READY"| AM
    BDRV --> BAPI -->|"QUPv3 I2C/SPI (读操作统一含 2B Dummy)"| REGS & DMA
    DMA <--> FE
    HW -->|"INT1 (默认锁存高电平) PIO ISR"| SDATA
```

> [!IMPORTANT]
> **`SENSCTRL` 栈大小红线**：高通 ADK 原生 `sensor_hub/framework/sensor.c` 默认 `SENSOR_CTRL_TASK_STACK_SIZE` 仅为 `256`（字）。而 BMI423 的 [bmi423_get_regs](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_common.c#L127) 内部定义了局部栈数组 `uint8_t temp_buf[128]`，叠加 RAM Patch 分块下载与 HMC 校准调用链，若未将 `SENSOR_CTRL_TASK_STACK_SIZE` 改为 `1024`，上电必触发 FreeRTOS 栈溢出 Panic！

---

## 1.2 BMI423 硬件接口、数据位宽与寄存器访问机制

FAE 在看代码和抓波形时，必须牢记 BMI423 与传统 16-bit IMU（如 BMI270、LSM6DS）的 **四大本质差异**：

### 1. I2C 与 SPI 读操作均包含 2 字节 Dummy Byte
在 [bmi423_defs.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_defs.h#L97) 与 [bmi423_common.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_common.c#L91) 中：
- `BMI423_SPI_I2C_DUMMY_BYTE = 0x02`：无论是 SPI 还是 **I2C 模式**，主机发起寄存器读操作时，芯片返回的前 2 个字节均为无效 Dummy Byte，真正的有效数据从 `rx_buf[2]` 开始！
- **Chip ID 校验**：`BMI423_CHIP_ID = 0x00AB`（16-bit，寄存器 `0x00`）。[bmi423_init](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_common.c#L77-L115) 会先执行一次 Dummy 读激活总线接口（特に SPI 切换协议），第二次读回 `rx_buf[2]=0xAB, rx_buf[3]=0x00` 才判定通信成功。
- **总线速率与地址**：I2C 默认地址 `0x68`（7-bit），默认速率 `BMI423_I2C_SPEED_KHZ = 1000`（1 MHz Fast Mode Plus）；SPI 默认 `5000 kHz`（5 MHz），`SPI Mode 0`。单次最大读写块长 `BMI423_MAX_READ_WRITE_LENGTH = 64` 字节。

### 2. 全链路 24-bit 高动态范围数据格式（非 16-bit！）
BMI423 在耳机抗声学冲击（喇叭高声压振动、敲击防饱和）场景下默认开启扩展 24-bit 模式（`LEGACY_CONF` 未开启 16-bit 兼容截断）：
- **Accel（加速度计）**：固定量程 `±8g`（[bmi423_set_sensor_odr_config](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L878) 配置 `ACC_RANGE_G8`），**24-bit 有符号整数**（存储于 `int32_t`，由 `LSB + MSB + XMSB` 拼接后左移 8 位再算术右移 8 位符号扩展）。$1g$ 静止时原始读数约为 $2^{24} / 16 = 1{,}048{,}576$ LSB。
- **Gyro（陀螺仪）**：固定量程 `±4000 dps`（`GYR_RANGE_DPS4K`），**24-bit 有符号整数**（灵敏度约 $476.8\,\mu\text{dps/LSB}$）。
- **Gyro Calibrator Offset（片上在线零偏输出）**：由片上 Feature Engine 实时估计，为 **29-bit 有符号定点数**（见 [sensor_bmi423_parse_gyro_calibrator_offset](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2164-L2173)）：
  $$\text{offset}_{29\text{bit}} = \text{int16}(\text{gyr\_sc\_offs}) \times 2^{13} + \text{uint16}(\text{gyr\_sc\_offs\_lsb})$$
  驱动在 [sensor_bmi423_on](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1577-L1582) 中将 DMA 寄存器 `0x6F` 的 bit 0 置 1（`restore gyro calibrator offset from the output`），使寄存器 `0x0F~0x14` 输出**未扣零偏**的原始角速度，同时单独输出 29-bit 零偏供 `head_gesture` 等算法做高精度补偿。
- **Head Orientation 四元数与 HMC 安装校准四元数**：均为 **Q24 有符号定点数**（`int32_t`，除以 $2^{24} = 16{,}777{,}216.0$ 得到 $[-1.0, +1.0]$ 浮点单位四元数）。注意结构体字段顺序：`orientation_data` 与 `hmc_output` 在芯片侧均为 `(x, y, z, w)`。
- **Temperature（温度）**：16-bit 有符号原始值 `raw_temp`，摄氏度换算为 $T(^\circ\text{C}) = \frac{\text{raw\_temp}}{256.0} + 23.0$；驱动存入 `fifo_item_t.temp` 时再乘以 $2^8$ 编码为 **Q8 定点数**（即 `temp / 256.0f` 直接还原为 $^\circ\text{C}$）。
- **Sensor Time（硬件时间戳）**：24-bit 无符号计数器，分辨率固定为 $\frac{625}{16} = 39.0625\,\mu\text{s/tick}$，约每 $2^{24} \times 39.0625\,\mu\text{s} \approx 655.36\text{ s}$（约 10.9 分钟）发生一次 24-bit 回绕。

### 3. DMA 间接寄存器窗口与 Feature IO 同步机制
片上 Feature Engine 的扩展参数与输出（如 RAM Patch 入口、HMC 参数、头部四元数、陀螺零偏、计步器 18 字参数）不在普通用户寄存器 `0x00~0x7F` 直接编址，必须通过 [bmi423_dma_common.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_dma_common.c) 的三步握手访问：
1. **启动会话**：向 `0x3B`（`FEATURE_DATA_CTRL`）写入 2 字节：`[word_addr, cmd]`（写操作 `cmd = 0x80`，读操作 `cmd = 0x40`）；
2. **突发传输**：向 `0x3C`（`FEATURE_DATA_TX`）连续写入，或从 `0x3D`（`FEATURE_DATA_RX`）连续读取（同样含 2B Dummy）；
3. **终止会话**：必须向 `0x3B` 写入 `0x0000` 关闭 DMA 通道，否则后续普通访问或下次 DMA 会错位！

此外，修改 `FEATURE_IO_1 (0x20)` 或 `FEATURE_IO_2 (0x21)`（启停计步、敲击、头部姿态、Any/No-Motion）后，**必须**向 `FEAT_ENG_SYNC (0x22)` 写入 `0x01` 并延时 `5 ms`（见 [bmi423_enable_disable_feature](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L896-L900)），Feature Engine 才会锁存生效。

---

## 1.3 双互斥 RAM Patch 机制（TAP 版 vs FIFO 版）

> [!CAUTION]
> **这是 FAE 最容易被客户问倒的核心架构约束**：受限于 BMI423 片上 SRAM 容量，硬件 FIFO 缓冲区与 Feature Engine 扩展固件共享同一块 SRAM。因此 [bmi423_head_motion_reg.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_head_motion_reg.c#L481-L1236) 通过 `#if !BMI423_ENABLE_FIFO` 编译了**两套完全互斥的固件镜像**！

| 对比维度 | 默认非 FIFO 模式（`BMI423_ENABLE_FIFO = 0`，推荐量产形态） | 硬件 FIFO 模式（`BMI423_ENABLE_FIFO = 1`） |
| :--- | :--- | :--- |
| **加载的 RAM Patch** | **TAP RAM Patch**（约 7.6 KB） | **FIFO RAM Patch**（约 6.6 KB，腾出 1 KB 给硬件 FIFO） |
| **固件版本号 (`DMA 0x01`)** | `0x3C00`（`RAM_PATCH_VERSION_H = 0x3C, L = 0x00`） | `0x3800`（`RAM_PATCH_VERSION_H = 0x38, L = 0x00`） |
| **`FEAT_ENG_GLOB_CTRL (0x3A)`** | 启动前写 `{0x00, 0x00}`（禁用硬件 FIFO），下载后写 `{0x03, 0x00}` | 启动前写 `{0x00, 0x20}`（分配最大 1 KB FIFO），下载后写 `{0x03, 0x20}` |
| **默认采样率 (`BMI423_SAMPLE_RATE`)** | `100 Hz`（每 10 ms 一次 DRDY 中断） | `400 Hz`（`EXPECTED_FIFO_FRAMES = 4`，每 4 帧触发一次 Watermark 中断） |
| **片上 TAP（单/双/三击）支持** | **支持** | **不支持**（固件已裁剪 TAP 算子，开 `BMI423_ENABLE_TAP` 无效） |
| **软件 FIFO 数据结构** | `0x84`：`ts_xyz3_quaternion_temp_int32`（56 B/帧，上限 7 帧） | `0x85`：`ts_xyz2_temp_int32`（32 B/帧，上限 25 帧；四元数等缓存在 `s->cache_data`） |
| **6 大 Host 算法兼容性** | **开箱即用**（所有 `*_wrapper.c` 均按 `ts_xyz3_quaternion_temp_int32` 解包） | **不兼容！** 当前所有 `*_wrapper.c` 未适配 `0x85` 结构与 `sensor_bmi423_get_cache_data()` |

**FAE 指导原则**：只要客户需要使用 **敲击检测（TAP）** 或 **6 大 Host 算法 / 空间音频**，必须保持 `BMI423_ENABLE_FIFO = 0`！若客户确实需要开启硬件 FIFO 模式并运行 Host 算法，必须修改各 `*_wrapper.c`，改从 `ts_xyz2_temp_int32` 取 Acc/Gyr 并调用 `sensor_bmi423_get_cache_data()` 取四元数、零偏和步数。

---

## 1.4 核心状态机与数据通路剖析（上电、中断、10 笔异步传输、HMC 校准）

### 1. 六步上电状态机（`sensor_bmi423_on`）
对应 [bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1458-L1664)，在 `SENSCTRL` 任务中顺序执行：

```mermaid
sequenceDiagram
    participant Fwk as "QCC722x Sensor Hub (SENSCTRL)"
    participant Drv as "bmi423_driver.c (sensor_bmi423_on)"
    participant Chip as "BMI423 Hardware"

    Fwk->>Drv: post_power_on(bus_id, sensor_id)
    Drv->>Chip: STEP 1: bmi423_init() -> Dummy 读 0x00 + 校验 Chip ID == 0x00AB
    Drv->>Chip: STEP 2: 写 CMD (0x7E) = 0xB6 软复位 + 延时 5ms
    Drv->>Chip: STEP 3: 写 0x3A 配置 FIFO 空间 -> 64B 分块 DMA 下载 RAM Patch
    Drv->>Chip: 写 0x3A[0] = 0x03 启动 Feature Engine + 延时 10ms
    Drv->>Chip: DMA 读 0x01 校验 Patch 版本 (0x3C00 或 0x3800)
    Drv->>Chip: STEP 4: 配置 Acc(±8g)/Gyr(±4000dps) ODR (默认 100Hz, NORM 模式) 并使能
    Drv->>Chip: STEP 5: 注册高通 PIO ISR + 配置 INT1 推挽高电平锁存 (Latched)
    Drv->>Chip: STEP 6: 配置 NoMo/AnyMo/StepCounter(18字 hearable 参数)/DMA 0x6F bit0/HeadOri
    Drv->>Chip: 使能已配置 Feature (写 0x21 + 写 0x22=1 同步 + 延时 5ms)
    Drv->>Chip: 映射硬件中断 (DRDY 或 FIFO_WM -> INT1) + 读初始 HMC 参数 + 打印 #DUMP REG#
    Drv-->>Fwk: return SENSOR_STATUS_SUCCESS
```

### 2. 电平锁存中断握手与每帧 10 笔异步 QUPv3 传输流水线
为了杜绝高负载（如蓝牙重传或语音提示音解码）下边沿中断丢失导致 IMU 永久停摆，驱动默认采用 **`use_level_triggered_gpio_int = 1`（芯片侧 `LATCHED` 锁存 + 主控侧电平中断）** 闭环握手：
1. **ISR 触发**（[sensor_bmi423_int_handler](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L494-L505)）：INT1 拉高 → 硬件捕获精确微秒时间戳 → **立即调用 `sensor_disable_interrupt(pio)` 屏蔽主控 GPIO 中断**（防止电平持续高导致中断风暴）→ 调用 `sensor_read(sensor_id, 0)` 唤醒 `SENSDATA`。
2. **提交异步传输链**（[sensor_bmi423_read_setup](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2086-L2153)）：在默认全功能非 FIFO 模式下，每 10 ms（100 Hz）通过 `sensor_transfer_begin` / `sensor_add_transfer` / `sensor_transfer_end` 一次性向 QUPv3 硬件队列压入 **10 笔连续总线事务**：
   - **事务 #1**：读 `0x18`（`INT_STATUS_INT1`，`2B Dummy + 2B`）→ **Clear-on-Read 自动清除芯片锁存中断引脚**；
   - **事务 #2**：读 `0x1B`（`FEATURE_STATUS_0`，`2B Dummy + 2B`）→ 获取 Any-Motion / No-Motion / 单双三击状态位；
   - **事务 #3~#5**：DMA 读 Head Orientation 四元数（写 `0x3B={0x02, 0x40}` → 读 `0x3D` `2B Dummy + 16B` → 写 `0x3B={0x00, 0x00}`）；
   - **事务 #6~#8**：DMA 读 Gyro Calibrator Offset（写 `0x3B={0x28, 0x40}` → 读 `0x3D` `2B Dummy + 14B` → 写 `0x3B={0x00, 0x00}`）；
   - **事务 #9**：读 `0x1D`（`FEATURE_STATUS_2` 计步器累计步数，`2B Dummy + 4B`，取低 21-bit）；
   - **事务 #10**：读 `0x09`（`ACC_DATA_X_LSB` 起连续 `2B Dummy + 30B`：Acc 9B + Gyr 9B + Temp 2B + SensorTime 3B 等）。
3. **解包与重开中断**（[sensor_bmi423_read_complete_ex](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2472-L2501)）：解析打包为 `fifo_item_t`，并在函数末尾调用 **`sensor_enable_interrupt(s->interrupt_pio)` 重新打开主控 GPIO 中断**。即使在读取期间芯片又产生了新数据使 INT1 再次拉高，电平中断也会立即再次触发，形成绝对防死锁闭环（若额外开启 `BMI423_ENABLE_HEARTBEAT=1`，更有超时看门狗兜底恢复）。

### 3. HMC（Head Motion Calibration）三种安装校准状态机
由于耳机入耳角度与 PCB 贴片方向各异，必须通过 HMC 将传感器坐标系对齐至用户头部坐标系（X 前、Y 左、Z 上）。[bmi423_trigger_head_orientation_calibration](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1044-L1192) 支持 3 种模式：

```mermaid
stateDiagram-v2
    [*] --> DisableDRDY: "解绑 DRDY 中断 + 使能 Generic Int 4 + 0x22 同步"
    DisableDRDY --> ModeSelect: "设置 hmc_calib_param.mode + calib_trigger=1"

    state ModeSelect {
        Auto: "Mode 0: AUTOMATE (动态全自动)\n需用户静止 -> 收到 DO_NOD 事件后点头\n失败最多自动重试 3 次"
        Semi: "Mode 1: SEMI_AUTOMATE (半自动)\n预写固定前向轴向量 semi_calib_vector\n用户仅需保持水平直视静止即可完成"
        Manual: "Mode 2: MANUAL (手动回灌)\n将 Flash 保存的上次 hmc_output(x,y,z,w)\n直接写入芯片免校准恢复"
    }

    ModeSelect --> Polling: "每 5ms 轮询 DMA hmc_calib_params.calib_status"
    Polling --> Started: "status == CALIB_STARTED (1)"
    Started --> StaticDone: "status == STATIC_COMPLETED (2)\n向 App 发送 SENSOR_BMI423_HMC_CALIB (DO_NOD)"
    StaticDone --> FullDone: "用户完成点头 -> status == FULL_COMPLETED (3)"
    Started --> RetryOrFail: "status 退回 NOT_DONE (0)\n若 retry < max_retry 则重设 calib_trigger=1"
    FullDone --> RestoreDRDY: "读回 s->hmc_data 缓存 + 置 triggered_hmc=TRUE + 恢复 DRDY 中断"
    RetryOrFail --> RestoreDRDY: "超过重试上限返回错误 + 恢复 DRDY 中断"
```

---

## 1.5 片上 Feature Engine 功能配置细节

1. **Hearable 专用计步器（Step Counter）**：手腕与耳部步行加速度波形差异巨大，因此 [bmi423_set_hearable_step_counter_config](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L926-L970) 在上电时通过 DMA 向 `BMI423_REG_STEP_COUNTER_STEP_COUNTER_1` 写入 **18 个 `uint16_t` 耳机专用调优参数**（`0x8000, 0x0133, 0xf1ec, ...`），采样率固定为 `50 Hz`。客户严禁删改这组魔数，否则耳戴计步准确率会大幅劣化。
2. **敲击检测（TAP）**：在非 FIFO 模式下使能 `en_single_tap / en_double_tap / en_triple_tap`，映射到 `INT_MAP_FEAT_ENG.tap_int_map`。触发时 `INT_STATUS` bit 10 置位，再通过 `FEATURE_STATUS_0` 的 bit 7（单击）、bit 8（双击）、否则三击区分，向 App 发送 `SENSOR_BMI423_TAP` 事件。
3. **Any-Motion / No-Motion（入盒/摘戴休眠唤醒辅助）**：采样率 `200 Hz`，默认阈值 `s->threshold = 0x68`（约 $50\text{ mg}$，$0.48\text{ mg/LSB}$），持续时间 `s->duration = 0x04`（$80\text{ ms}$，$20\text{ ms/LSB}$）。注意驱动将其设计为 **One-Shot 单次触发模式**：一旦触发并发送 `SENSOR_BMI423_MOTION` 事件，软件标志 `s->enable_any_motion` / `s->enable_no_motion` 会自动清零并解绑 Generic 中断，下次检测需应用层重新调用 `sensor_configure` 使能。

---

## 2. Host 算法架构、软件锁（License）隧道与 6 大算法逐一拆解

### 2.1 核心玄机：算法库是如何校验 Bosch 芯片真伪的？（Software Lock 隧道）
高通 Sensor Hub 架构下，应用层算法运行在 App 上下文中，**不能直接调用底层 QUPv3 I2C/SPI API**。而 Bosch 闭源算法库（`libbst_algo.a` 和 `libdual_ahrs.a`）在调用 `*_init()` 时，必须直接读写 BMI423 内部特定寄存器以验证硬件真伪（Software Lock 防伪校验）。

为此，[bosch_common_utils.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/bosch_common/bosch_common_utils.c#L122-L189) 与 [bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1722-L1744) 巧妙利用高通 `sensor_configure(id, key, uint32_t value)` 的 **32-bit 值传递参数**，搭建了一条每次最多传输 2 字节的“寄存器读写隧道”：
- 将 4 字节紧凑结构体 `struct algo_transfer_data { uint8_t len; uint8_t reg_addr; uint8_t buf[2]; }` 强转为 `uint32_t *value`，传入 `SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_WRITE` 或 `READ`；
- 读操作执行完毕后，驱动将读回的 4 字节暂存在 `s->algo_operate_sensor`，算法层紧接着调用 `sensor_get_configuration(..., SENSOR_CONFIG_BMI423_ALGO_GET_SENSOR_VALUE, (uint32_t *)&rx_data)` 取回结果！

> [!WARNING]
> **算法初始化返回 `-5`（或 Dual AHRS 返回 `-7`）的铁律**：
> 1. 必须在 `bmi423_config.h` 开启 `BMI423_SUPPORT_ALGORITHM = 1`（否则驱动不响应隧道 Key）；
> 2. 必须在 BMI423 **总线已上电（`sensor_bmi423_on` 已成功执行）且芯片未断电**的状态下调用各算法的 `*_init(sensor_id)`；
> 3. 若任一条件不满足，芯片寄存器握手失败，前 5 个算法必返回 `-5`（`*_E_INSUFFICIENT_LICENSE`），Dual AHRS 必返回 `-7`（`DAHRS_INTF_E_LICENSE`）！

### 2.2 六大 Host 算法全景规格对比表

| 算法模块 | 静态库归属 | 内存分配方式与开销 | 输入信号与内部降采样 | 输出结果含义 | License 错误码 | 关键约束与注意事项 |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Head Gesture**<br>([head_gesture_detector_wrapper.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/head_gesture/head_gesture_detector_wrapper.c)) | `libbst_algo.a` | 动态 `zpmalloc`（大小由 `get_instance_size()` 返回） | 100Hz→100Hz（滑动均值）：Gyro + 29-bit Offset (`rad/s`) + HMC `(w,x,y,z)` | `0`: None<br>`1`: Shake (摇头拒接)<br>`2`: Nod (点头接听)<br>`3`: Tilt (歪头) | `-5` | 强依赖有效 HMC 四元数！若未做 HMC 校准（全 0），识别方向会完全错乱；唯一在 `init` 内临时切换 `SENSOR_POWER_SAVE` 的封装 |
| **Activity Recognition (pAIce)**<br>([activity_recognition_wrapper.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/activity_recognition/activity_recognition_wrapper.c)) | `libbst_algo.a` | 动态 `zpmalloc(156 B)` | 100Hz Accel (`g`) | `0`: Others, `1`: Still<br>`2`: Walk, `3`: Run<br>`4`: Bicycle, `5`: Vehicle<br>`0xFF`: Invalid | `-5` | 默认开启 `MUTE_BICYCLE_INVEHICLE=1`（骑行/乘车静默归入低动态类别），仅当 `activity_updated==1` 时状态发生跳变 |
| **Neck Monitor**<br>([neck_monitor_wrapper.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/neck_monitor/neck_monitor_wrapper.c)) | `libbst_algo.a` | 动态 `zpmalloc(32 B)` | 100Hz→**12.5Hz**（每 8 帧均值降采样）：Accel (`g`) + HMC `(x,y,z,w)` | `pitch`（颈部俯仰角，单位：`度 deg`） | `-5` | 注意 HMC 传参顺序与 Head Gesture 不同：此处数组顺序为 `[x, y, z, w]`；每 8 帧（80 ms）更新一次真实角度 |
| **Sedentary Reminder**<br>([sedentary_reminder_wrapper.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/sedentary_reminder/sedentary_reminder_wrapper.c)) | `libbst_algo.a` | 动态 `zpmalloc(512 B)` | 100Hz→**50Hz**（Acc/Gyr 双均值器）：Accel (`g`) + Gyro (`dps`) + HMC `(x,y,z,w)` + `ts_ms` | `sedentary_event` (达阈值触发)<br>`still_ms` (累计静坐时长)<br>内置步数与姿态去抖 | `-5` | Wrapper 默认 `sedentary_threshold_ms = 60000`（60秒演示值）！**量产必须通过 `sedentary_reminder_set_params` 改为如 45~60 分钟（`2700000~3600000 ms`）** |
| **Step Cadence**<br>([step_cadence_wrapper.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/step_cadence/step_cadence_wrapper.c)) | `libbst_algo.a` | 静态全局数组 `g_step_cadence_mem[548]` (`548 B` BSS) | 直接消费片上累计 `step_count` + `ts_ms` | `cadence_spm_average` (全程平均步频)<br>`cadence_spm_window` (近1分钟窗口步频) | `-5` | 必须同时开启 `BMI423_ENABLE_STEP_COUNTER=1`；停止走路超过 `15 秒` 后步频自动归零 |
| **Dual AHRS**<br>([dahrs_wrapper.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/dual_ahrs/dahrs_wrapper.c)) | `libdual_ahrs.a` | 静态全局结构体 `g_dahrs_data`（`uint64_t[1020]` = **`8,160 B` BSS**） | 100Hz 片上 Head Ori 四元数 `(w,x,y,z)` + 蓝牙对齐墙钟 `ho_ts` + 对端 BT 报文 | `centered_head[4]` (`w,x,y,z` 居中融合四元数)；无新姿态时返回 `DAHRS_INTF_NO_POSE (1)` | `-7` | 强依赖：① 左右耳互换 HMC；② 蓝牙有序无丢包通道（≤39B/包，约 10包/s）；③ 共享墙钟误差 ≤1ms（最大 ≤5ms）；④ **多线程互斥锁** |

---

# 第二部分：客户移植五步法 SOP 与工程核查表

## 3.1 Phase 1：硬件原理图与管脚核查清单

在客户反馈“不通”之前，FAE 先让客户硬件/BSP 工程师逐项确认以下 5 点：
1. **供电时序**：`VDD`（1.71V~3.6V）与 `VDDIO`（1.2V 或 1.8V，需与高通 S7 QUPv3 GPIO 电平域一致）上电稳定后至少留足 `2 ms` 再调用 `sensor_hub` 初始化。
2. **I2C 从机地址与上拉电阻**：
   - `SDO` 引脚接地 → 7-bit I2C 地址为 `0x68`（与 `BMI423_I2C_ADDRESS` 默认一致）；若客户硬件将 `SDO` 接 `VDDIO`，地址变为 `0x69`，需同步修改 [bmi423_defs.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_defs.h#L93) 中的 `BMI423_I2C_ADDRESS`。
   - 驱动默认开启 **1 MHz (1000 kHz)** I2C 速率！要求客户检查 `SDA`/`SCL` 外部上拉电阻（1.8V 域推荐 `2.2 kΩ`）及 FPC 走线寄生电容；若波形上升沿过缓，可在 [bmi423_driver.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.h#L106) 将 `BMI423_I2C_SPEED_KHZ` 降为 `400`（注意降速至 400 kHz 后必须关闭高频日志，详见第 4.9 节）。
3. **SPI 模式核查（若采用 4 线 SPI）**：`CSB` 独立接高通 PIO，QUPv3 配置为 SPI Mode 0，速率 `5 MHz`。
4. **中断管脚核查（关键陷阱！）**：确认原理图连接的是 BMI423 的 **`INT1` 还是 `INT2`**！原厂 `v1.1.5` 代码硬编码了 `INT1`（`s->int_ctrl` 赋值被注释），**若客户硬件接在 `INT2`，必须打上配套补丁 [bmi423_fae_reference_fixes.patch](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/docs/bmi423_fae_reference_fixes.patch) 中的 Fix #7**！
5. **芯片贴片方向（Axis Mounting）**：确认左右耳 PCB 上 BMI423 Pin 1 朝向，明确单耳空间音频 `spatial_audio_sensor_orientation()` 轴向映射矩阵及 HMC 半自动校准向量 `BMI423_SEMI_CALIBRATION_VECTOR_X_0/1/2`。

---

## 3.2 Phase 2：高通 ADK 框架补丁（`framework_modify.patch`）逐文件拆解与内存预算

客户拿到的 [framework_modify.patch](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/framework_modify.patch) 基于高通标准参考工程生成，实际客户 ADK 往往已做过定制，直接 `git apply` 可能冲突。

> [!WARNING]
> **原厂 `framework_modify.patch` 编码陷阱（UTF-16LE）**：经二进制审计，原厂交付包中的 `drivers/framework_modify.patch`（34,506 字节）是在 Windows PowerShell 下重定向生成的 **UTF-16LE（含 `FF FE` BOM 与大量 `0x00` 字节）** 文件！客户若直接在 Linux / Git Bash 执行 `git apply drivers/framework_modify.patch` 会立即报错 `error: No valid patches in input`。若需命令行打补丁，必须先转码为 UTF-8（如 `iconv -f UTF-16LE -t UTF-8 drivers/framework_modify.patch > framework_utf8.patch`），或直接按下方 **6 个目标文件职责** 手工对照合入：

| ADK 目标文件 | 必合等级 | 修改实质与移植要点 |
| :--- | :--- | :--- |
| `sensor_hub/framework/sensor.c` | **必合（红线）** | 将 `SENSOR_CTRL_TASK_STACK_SIZE` 从 `(256)` 改为 `(1024)`，防止 RAM Patch 下载与 `temp_buf[128]` 爆栈。 |
| `sensor_hub/framework/sensor_hub.h` | **必合（红线）** | 在 `union fifo_item_t` 中新增 `ts_xyz3_quaternion_temp_int32`（ID `0x84`）与 `ts_xyz2_temp_int32`（ID `0x85`）两个枚举类型宏。 |
| `app/app/sensor_chain.h` / `sensor_chain.c` | **必合（按需裁剪）** | 将 `sensor_lsm6ds()` 替换为 `sensor_bmi423()`，配置 `BMI423_ODR_IN_HZ_100` 与中断引脚；并在 `sensor_create_lsm6ds_chain()` 尾部总线已上电后初始化所需算法。 |
| `app/app/sensor_spatial_audio/sensor_spatial_audio.c` | **使用单耳空间音频必合** | 适配 `0x84` 数据结构，并用片上 Q24 四元数 `quant_w/x/y/z` 覆盖 `FusionAhrs` 输出（**务必同步修正 L215 `accel_conv` 24-bit 除数缺陷**，见 Fix #1）。 |
| `app/app/sensor_production_test/production_test_sensorss.c` | **产测必合** | 产测链路将 `sensor_lsm6ds()` 替换为 `sensor_bmi423()`。 |
| `app/app/app_main.c` | **参考示例** | 在 `SENSOR_MESSAGE_DATA_READY` 循环中从软件 FIFO 取出 `data_element` 分发给空间音频及各算法 `*_process()`，处理完调用 `sensor_data_flush()`。 |

### QCC722x 内存池（`pmalloc`）与静态 RAM 预算核算表
高通 QCC722x 不使用标准 C `malloc`，而是使用固定规格块池 `pmalloc`（超限即触发 `PANIC_HYDRA_PRIVATE_MEMORY_EXHAUSTION`）：
- **Sensor Hub 软件 FIFO 与原始缓冲区**：
  - 非 FIFO 模式（`0x84`）：单元素约 `56 B` × `7` 个 = `392 B`（落入 `512B` 或 `832B` 池）；原始读缓冲 `40 B`。
  - 硬件 FIFO 模式（`0x85`）：单元素 `32 B` × `25` 个 = `800 B`（精准卡入 **`832B` `pmalloc` 池**）；原始读缓冲 `4 * 24 + 2 = 98 B`（若调大 `BMI423_EXPECTED_FIFO_FRAMES`，不可超过 **`1208B` `pmalloc` 池**，即最多不超过 `(1208 - 2) / 24 = 50` 帧，且 `BMI423_SENSOR_CONFIG_FIFO_MAX_ELEMENTS` 不可超过 `26`！）。
- **Host 算法总 RAM 开销（全开约 `9.6 KB`）**：
  - BSS 静态占用：`step_cadence` (`548 B`) + `dual_ahrs` (`8,160 B`) = **`8,708 B`**（若客户不用 Dual AHRS，**切勿把 `dahrs_wrapper.c` 编入工程**，立省 `8.16 KB` SRAM！）。
  - `zpmalloc` 动态占用：`head_gesture`（数百字节）+ `activity_recognition` (`156 B`) + `neck_monitor` (`32 B`) + `sedentary_reminder` (`512 B`) ≈ **`1 KB`**。

### 构建系统（Makefile / CMake / x2p）编译与链接配置要点
- **头文件搜索路径（Include Paths）**：添加 `drivers/`、`drivers/bmi423_api/`、`algorithms/bosch_common/` 以及客户所选算法的 `algorithms/<algo>/`。
- **宏定义（Defines）**：调测单耳桩模式时可临时加 `-DDAHRS_STANDALONE_SIM`（编译 `dahrs_stub.c`）；**正式合入双耳蓝牙工程时必须移除 `-DDAHRS_STANDALONE_SIM` 且不编译 `dahrs_stub.c`**。
- **静态库链接**：添加 `-L<path>/algorithms -lbst_algo -ldual_ahrs -lm`（不用双耳融合则不链 `-ldual_ahrs`）。

---

## 3.3 Phase 3：功能裁剪（`bmi423_config.h`）、物理单位换算公式与 HMC 掉电恢复

### 1. `bmi423_config.h` 量产裁剪对照表
原厂包默认打开了大量调试开关，**量产固件切忌原样照搬**！

| 宏开关名称 | 原厂默认值 | 量产推荐值 | 裁剪说明与连锁影响 |
| :--- | :---: | :---: | :--- |
| `BMI423_SHOW_DATA_LOG` | `1` | **`0`（必关）** | 开启后每 10ms（100Hz）狂打 3~4 行浮点转换/原始数据日志，极易拖慢 `SENSDATA` 导致软件 FIFO 满丢帧及功耗飙升 |
| `BMI423_DUMP_REGISTER` | `1` | **`0`（建议关）** | 每次上电连续读 35 个寄存器并打印 35 行日志，拉长开机时间约 15~30ms；仅在 Bring-up / 排障阶段开启 |
| `BMI423_DEBUG_HEAD_GESTURE` | `0` | **`0`（严禁开）** | 开启后上电硬灌测试死值四元数覆盖真实 HMC |
| `BMI423_ENABLE_HEARTBEAT` | `0` | **`1`（强烈建议开）** | 开启 10 倍周期（100Hz 下 100ms）中断超时看门狗，ESD 静电干扰导致中断挂死时可自动清锁存恢复 |
| `BMI423_ENABLE_FIFO` | `0` | **`0`** | 保持 `0` 以加载 `0x3C00` TAP 版固件并兼容全部 Host 算法 |
| `BMI423_SUPPORT_ALGORITHM` | `1` | 按需（用算法必置 `1`） | 控制驱动是否编译软件锁寄存器读写隧道接口 |
| `BMI423_ENABLE_HEAD_ORIENTATION` | `1` | 按需（空间音频/摇头/颈椎/久坐/双耳必置 `1`） | 控制片上头部四元数、29-bit 陀螺零偏与 HMC 逻辑 |
| `BMI423_ENABLE_STEP_COUNTER` | `1` | 按需（计步/步频必置 `1`） | 若置 `0`，需合入参考补丁 Fix #2 否则 `bmi423_driver.c` L1575 编译报错 |
| `BMI423_ENABLE_TAP` | `1` | 按需 | 控制片上单/双/三击敲击检测 |

### 2. 应用层标准物理单位换算公式大全（直接复制给客户）
当客户自研算法或上层应用直接读取 `fifo_item_t`（`const fifo_item_t *item`，`0x84` 结构 `item->ts_xyz3_quaternion_temp_int32`）时，严格按以下公式换算：

- **加速度（24-bit 有符号，$\pm 8g$，`x[1], y[1], z[1]`）**：
  $$a_{\text{g}} = \text{raw\_acc} \times \frac{8 \times 2.0}{2^{24}} = \text{raw\_acc} \times \frac{16.0}{16{,}777{,}216.0}, \qquad a_{\text{m/s}^2} = a_{\text{g}} \times 9.80665$$
- **角速度（24-bit 有符号，$\pm 4000\,\text{dps}$，`x[0], y[0], z[0]`）**：
  $$\omega_{\text{dps}} = \text{raw\_gyr} \times \frac{4000 \times 2.0}{2^{24}}, \qquad \omega_{\text{rad/s}} = \omega_{\text{dps}} \times \frac{\pi}{180.0}$$
- **片上陀螺零偏补偿（29-bit 有符号，$\pm 4000\,\text{dps}$，`x[2], y[2], z[2]`）**：
  $$\omega_{\text{bias, dps}} = \text{raw\_offset} \times \frac{4000 \times 2.0}{2^{29}}, \qquad \omega_{\text{calibrated, dps}} = \omega_{\text{dps}} - \omega_{\text{bias, dps}}$$
- **片上头部姿态四元数（Q24 有符号，`quant_w, quant_x, quant_y, quant_z`）**：
  $$q_w = \frac{\text{quant\_w}}{2^{24}}, \quad q_x = \frac{\text{quant\_x}}{2^{24}}, \quad q_y = \frac{\text{quant\_y}}{2^{24}}, \quad q_z = \frac{\text{quant\_z}}{2^{24}}$$
- **芯片温度（Q8 有符号，`temp`）**：
  $$T(^\circ\text{C}) = \frac{\text{temp}}{256.0}$$

### 3. HMC 校准参数 NVM/Flash 掉电保存与开机免校准恢复标准流程
BMI423 内部无用户可写掉电保持区，断电或软复位后 HMC 回归默认值。量产耳机必须实现“**首次校准落盘，后续开机静默回灌**”：
1. **首次佩戴校准并落盘**：
   - 调用 `sensor_configure(id, SENSOR_BMI423_HEAD_ORIENTATION_CALIBRATE, BMI423_HEAD_ORIENTATION_AUTOMATE_CALIBRATION)`（或产线/佩戴半自动 `SEMI_AUTOMATE_CALIBRATION`）；
   - 若为全自动模式，App 收到 `SENSOR_BMI423_HMC_CALIB`（`event == BMI423_HMC_CALIB_EVT_DO_NOD`）时播放语音提示引导用户点头；
   - 配置调用返回 `TRUE` 后，调用 `sensor_bmi423_get_hmc_params(id, &hmc_out)` 读出 16 字节 `struct bmi423_hmc_output { int32_t x, y, z, w; }`，写入高通 PSKey / NVM Flash。
2. **后续每次出盒开机恢复**：
   - 在 BMI423 完成 `sensor_bmi423_on` 上电、且**在调用 `head_gesture_init` / `neck_monitor_init` / `sedentary_reminder_init` / `dual_ahrs_wrapper_init` 之前**（因为这些算法的 `init` 会立即读取 `s->hmc_data`！）：
   - 从 PSKey 读出已保存的 `hmc_out`（校验非全 0），依次调用：
     ```c
     sensor_bmi423_set_hmc_params(sensor_id, &saved_hmc);
     sensor_configure(sensor_id, SENSOR_BMI423_HEAD_ORIENTATION_CALIBRATE,
                      BMI423_HEAD_ORIENTATION_MANUAL_CALIBRATION);
     ```
   - **注意**：原厂代码存在“第二次手动校准不生效”的 Bug（`if (!s->triggered_hmc)`），请务必合入参考补丁 Fix #5。

---

## 3.4 Phase 4：双耳融合算法（Dual AHRS）真机产品化改造必做清单

原厂包默认通过 `DAHRS_STANDALONE_SIM` 桩代码（[dahrs_stub.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/dual_ahrs/dahrs_stub.c)）做单板空跑演示。指导客户合入真实 TWS 左右耳工程时，必须逐条落实以下 **6 项产品化改造**：

1. **移除 `DAHRS_STANDALONE_SIM` 宏并实现真实 `customer_get_time_map()`**：
   - 利用高通 TWS 蓝牙 Piconet Wallclock API（如 `RtimeWallClockGetStateForSink`）填充 `local_ref_us`（本地系统微秒时钟）与 `wallclock_ref_us`（双耳共享蓝牙墙钟微秒值），返回 `TRUE`；当单耳佩戴或 TWS 尚未建立墙钟同步时返回 `FALSE`。
   - **精度红线**：左右耳墙钟映射相对误差目标 **$\le 1\text{ ms}$**，绝对上限 **$\le 5\text{ ms}$**（超差会导致双耳姿态融合发散或判离群）。
   - **单耳空间音频解耦**：务必合入参考补丁 Fix #3，防止 `wall_clock_valid == FALSE` 时驱动将单耳四元数清零！
2. **左右耳开机互换 HMC 安装四元数**：
   - `dual_ahrs_wrapper_init(sensor_id, is_left, &peer_mounting_quat, send_fn, ctx)` 需要同时知道本耳（从驱动 `s->hmc_data` 自动获取）与**对耳**（`peer_mounting_quat`）的 HMC 四元数，且 `is_left` 左耳传 `1`、右耳传 `0`。TWS 组队成功后，左右耳需先通过 Earbud Peer Signalling 交换各自的 16 字节 `bmi423_hmc_output` 再初始化 Dual AHRS。
3. **非阻塞有序蓝牙发送回调 `send_fn`**：
   - 单包最大长度 `DAHRS_INTF_MAX_MESSAGE_SIZE = 39` 字节，发送频率约 `10 Hz`（~400 B/s）。
   - 承载链路必须保证 **按序送达（In-order）、不静默拼接两包**（L2CAP /高通 Marshalled Peer Message Channel 均可），且 `send_fn` 必须**非阻塞异步入队**，严禁在回调内阻塞等待蓝牙 ACK。
4. **强制加互斥锁（Mutex）保护多线程并发（极高频踩坑点！）**：
   - `dual_ahrs_wrapper_process()` 运行在传感器数据消费任务（100 Hz），而 `dual_ahrs_wrapper_process_peer_message()` 通常在蓝牙 RX 消息任务中被触发，两者底层共同读写同一个全局非线程安全实例 `g_dahrs_data.dahrs_instance`！客户必须在 `dahrs_wrapper` 外层加一把 FreeRTOS Mutex 串行化所有 `dual_ahrs_wrapper_*` 调用。
5. **双耳 `session_id` 严格同步复位**：
   - 每次调用 `dahrs_intf_init()` 内部会自动递增 `session_id`，协议层会丢弃旧 `session_id` 报文。因此当发生单耳入盒重出盒、蓝牙断连重连、或重新执行 HMC 校准时，**必须通知左右耳成对重新调用 `dual_ahrs_wrapper_init()`**，不可只重置单边！
6. **运行期动态调参限制**：
   - 初始化完成后进入运行态时，`dahrs_intf_set_config_struct` **仅允许动态修改 `smoothing_sec` 和 `peer_timeout_us`**；若试图在运行期修改其他静态配置字段，库会直接拒绝并返回 `DAHRS_INTF_E_BUSY (-4)`。

---

## 3.5 Phase 5：量产上线验收 Checklist

- [ ] 上电日志打印 `BMI423 SENSOR INITIAL version 1.1.5`、`Check ram patch version pass`（`0x3C00`），无任何 `[BOSCH][ERR]`。
- [ ] 水平静置桌面时，加速度 Z 轴换算值约为 $+1.0g$（原始值约 $+1{,}048{,}576$ LSB），X/Y 接近 $0g$；陀螺三轴静止零偏扣除后接近 $0\,\text{dps}$。
- [ ] 连续佩戴晃动、敲击、出入盒开关机循环 100 次，无 `PANIC_HYDRA_PRIVATE_MEMORY_EXHAUSTION`、无 `SENSCTRL` 栈溢出、无中断停摆。
- [ ] 所有启用的 Host 算法 `*_init()` 均返回 `0`（无 `-5` / `-7` License 报错）。
- [ ] HMC 校准后重启耳机，通过 Manual 模式回灌 PSKey 参数，摇头/点头手势与颈椎角度无需重校准即刻准确生效。
- [ ] 量产构建已确认 `BMI423_SHOW_DATA_LOG = 0`、`BMI423_DUMP_REGISTER = 0`、`BMI423_DEBUG_HEAD_GESTURE = 0`、`BMI423_ENABLE_HEARTBEAT = 1`。

---
# 第三部分：源码隐藏缺陷审计、客户排障矩阵与寄存器字典

## 4. 源码深度审计：10 个隐藏缺陷与设计隐患（P0 / P1 / P2）

在对 `v1.1.5` 全量源码逐行审计后，共定位出 **10 处客户集成与量产中极易踩坑的代码缺陷**。其中 **#1 ~ #8 已全部制作成独立标准补丁 [bmi423_fae_reference_fixes.patch](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/docs/bmi423_fae_reference_fixes.patch)**（不污染原厂原始交付文件，FAE 可按需指导客户合入）。

### 缺陷总览与补丁映射表

| 编号 | 严重度 | 所在文件与精确行号 | 缺陷简述 | 客户侧外显故障现象 | 参考补丁对应项 |
| :---: | :---: | :--- | :--- | :--- | :---: |
| **#1** | **P0** | [framework_modify.patch](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/framework_modify.patch#L287) (`sensor_spatial_audio.c`) | ① `accel_conv` 仍沿用 LSM6DS 16-bit 除数 `(1<<15)`；② 补丁文件本身误存为 UTF-16LE 编码 | ① 喂给 `FusionAhrs` 的加速度幅值暴增 **256 倍**（$1g \rightarrow 256g$）；② `git apply` 直接报无效补丁 | **Fix #1（附 ADK 补丁片段）** |
| **#2** | **P0** | [bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1575) | `bmi423_set_step_counter_param(s)` 漏加 `#if BMI423_ENABLE_STEP_COUNTER` 保护 | 客户将 `BMI423_ENABLE_STEP_COUNTER` 设为 `0` 裁剪计步器时**直接编译失败** | **Fix #2** |
| **#3** | **P0** | [bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L95-L97) & [L2198-L2208](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2198-L2208) & [L2403-L2425](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2403-L2425) | 移除 `DAHRS_STANDALONE_SIM` 后驱动缺少 `customer_get_time_map` 声明；且 `wall_clock_valid==FALSE` 时把四元数清零 | ① 移除仿真宏后驱动编译报错；② **单耳佩戴或蓝牙未同步墙钟时单耳空间音频四元数恒为 0 彻底失效！** | **Fix #3** |
| **#4** | **P0** | [bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1761-L1772) | `BMI423_ENABLE_HEAD_ORIENTATION==1` 分支漏调 `bmi423_match_odr()`，把十进制频率值（如 `100`）直接当寄存器枚举写入 | 运行期调用 `SENSOR_CONFIG_DATA_RATE` 动态改采样率会写入非法寄存器值 `0x64` 触发 `ERR_REG` 配置错误 | **Fix #4** |
| **#5** | **P1** | [bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1084-L1101) | ① Manual 校准被 `if (!s->triggered_hmc)` 拦截；② 状态机轮询 `for (;;)` 无超时退出机制 | ① 第二次手动更新 HMC 参数完全不生效；② 用户校准一直不点头或状态卡死时 **`SENSCTRL` 任务永久死循环卡死** | **Fix #5** |
| **#6** | **P1** | [bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2311) & [L2359-L2364](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2359-L2364) | Any/No-Motion 触发后直接向 `0x36` 写全零 `{0x36, 0x0, 0x0}` 而非读-改-写 | **一旦触发过一次 Any-Motion 或 No-Motion，片上 TAP 敲击中断映射被静默抹除，敲击永久失灵！** | **Fix #6** |
| **#7** | **P1** | [bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L350-L393), [L835-L855](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L835-L855), [L2032](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2032), [L2090](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2090) | `//s->int_ctrl = value;` 被注释，且中断配置、映射与 `INT_STATUS` 读取全部硬编码 `INT1` | 客户原理图若将中断脚连到 BMI423 的 **`INT2`**，配置返回成功但物理引脚永远无中断输出 | **Fix #7** |
| **#8** | **P1** | [bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1696-L1715) | `sensor_bmi423_off` 未关闭 Step Counter / TAP 特性，且强制执行 `s->fifo_mode = FALSE` | ① 关机休眠存在额外微安级漏电风险；② 硬件 FIFO 模式下经历一次 `off -> on` 后退化为非 FIFO 模式 | **Fix #8** |
| **#9** | **P2** | [bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2115-L2148) & [bmi423_config.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_config.h#L31-L43) | 100Hz 下每 10ms 提交 10 笔 I2C 事务，叠加默认 `SHOW_DATA_LOG=1` 且 `HEARTBEAT=0` | 若客户把 I2C 降为 400kHz 且未关日志，易出现 `FIFO full, dropping oldest data` 告警或静电锁死 | 配置项治理 |
| **#10** | **P2** | [bosch_common_utils.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/bosch_common/bosch_common_utils.c#L32) & 各 `*_wrapper.c` | 全局单实例变量无重入保护；仅 `head_gesture_init` 临时切 `SENSOR_POWER_SAVE`，其余 5 个算法未统一 | ① Dual AHRS 跨线程调用未加锁会导致内部状态踩内存；② 不同低功耗时序下初始化其余算法行为不一致 | 架构集成约束 |

---

### 核心 P0 / P1 缺陷逐条深度解析

#### 缺陷 #1（P0）：`sensor_spatial_audio.c` 遗留 16-bit 加速度量程换算系数
- **代码证据**：在 [framework_modify.patch](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/framework_modify.patch#L285-L287) 中：
  ```c
  sensor_get_configuration(imu, SENSOR_CONFIG_BMI423_ACCEL_G, &full_scale_accel); // 返回 8
  accel_conv = (float)full_scale_accel / (float)(1<<15); /* we are using 16 bits */
  ```
- **技术剖析**：虽然当前补丁在 L295~L298 用片上 `quant_w/x/y/z` 覆盖了 `FusionAhrsGetQuaternion(&ahrs)` 的最终四元数，但 `FusionAhrsUpdateNoMagnetometer()` 仍在每帧运行，且若客户注释掉覆盖行改用高通原生 `FusionAhrs` 融合，24-bit 原始加速度（静止 $1g \approx 1{,}048{,}576$）乘以 `8 / 32768` 会得到 **$256.0g$**！正确公式必须为 `(float)(full_scale_accel * 2.0f) / (float)(1 << 24)`。

#### 缺陷 #3（P0）：单耳空间音频被 `wall_clock_valid` 误杀 & 移除 `DAHRS_STANDALONE_SIM` 编译失败
- **代码证据**：在 [bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2419-L2425) 中：
  ```c
  if (!wall_clock_valid) {
      fi_ptr->ts_xyz3_quaternion_temp_int32.quant_w = 0;
      ... // x, y, z 全部置 0！
  }
  ```
- **技术剖析**：`wall_clock_valid` 代表“左右耳蓝牙共享墙钟是否就绪”，它只应该门控 **双耳融合算法 Dual AHRS**（实际上 [dahrs_wrapper.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/dual_ahrs/dahrs_wrapper.c#L236) 已经专门检查了 `if (!fifo_data->...ho_valid) return -1;`）。而驱动粗暴地把 `quant_w/x/y/z` 清零后，当用户**只戴一只耳机（单耳入耳模式）**或 TWS 刚开机尚未同步墙钟时，`sensor_spatial_audio.c` 拿到的四元数恒为 `(0,0,0,0)`，单耳空间音频完全瘫痪！此外，在 [sensor_bmi423_process_fifo_data](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2200-L2203) 中未判断 `wall_clock_valid` 就直接读取未初始化栈变量 `map_ts`，存在随机时间戳污染。
- **修复方案（Fix #3）**：保留 `quant_w/x/y/z` 原样输出供单耳空间音频使用，仅用 `ho_valid = wall_clock_valid` 和 `ho_ts = wall_clock_valid ? (ts + offset_ts) : 0` 门控双耳算法；同时在未定义 `DAHRS_STANDALONE_SIM` 时提供 `customer_time_map_t` 类型声明与 `__attribute__((weak))` 默认弱符号兜底，保证单耳/双耳工程均零警告编译通过。

#### 缺陷 #5（P1）：HMC 手动校准二次失效与 `SENSCTRL` 无限轮询死锁风险
- **代码证据**：[bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L1084-L1101)。
- **技术剖析**：
  1. `if (!s->triggered_hmc)` 本意是给 `SENSOR_BMI423_ENABLE_DISABLE_HEAD_ORIENTATION` 复用的，但写在 `bmi423_trigger_head_orientation_calibration` 内部后，只要校准成功过一次（`s->triggered_hmc == TRUE`），应用层后续通过 `sensor_bmi423_set_hmc_params` 更新参数再触发 `MANUAL_CALIBRATION` 时，根本不会调用 `bmi423_set_hmc_input()` 写入芯片！
  2. `for (;;)` 循环每次 `bmi423_delay_us(5000)` 阻塞当前 `SENSCTRL` 任务。在 `AUTOMATE` 模式下，如果芯片进入 `STATIC_COMPLETED` 等待用户点头，而用户把耳机摘下放桌上一直不点头，`calib_status` 永远保持 `2`，**整个 Sensor Hub 的控制任务 `SENSCTRL` 将永久挂死**，后续一切传感器开关机命令全部卡死在消息队列中！
- **修复方案（Fix #5）**：移除 `if (!s->triggered_hmc)` 限制，并为轮询循环增加 `30 秒`（`6000 * 5ms`）安全超时保护，超时后优雅退出并恢复 DRDY 中断映射。

#### 缺陷 #6（P1）：Any-Motion / No-Motion 触发后静默破坏 TAP 敲击中断
- **代码证据**：[bmi423_driver.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2311) 定义了 `static uint8_t unmap_generic_int[3] = {0x36, 0x0, 0x0};`，并在 L2360 直接写入寄存器 `0x36`（`INT_MAP_FEAT_ENG`）。
- **技术剖析**：寄存器 `0x36` 同时承载了 `gen_int_map`（bit 2:3）与 **`tap_int_map`（bit 4:5）**！直接向 `0x36` 写 `0x0000` 会把 `tap_int_map` 一并清零。客户现象极其隐蔽：“刚开机敲击好好的，耳机静置放桌上一会儿（触发了 No-Motion）再戴上，敲击就彻底没反应了！”
- **修复方案（Fix #6）**：改调已有的读-改-写函数 `bmi423_map_generic_interrupt(s, FALSE)`，精准只清 `gen_int_map` 位域。

#### 缺陷 #7（P1）：`INT2` 引脚支持半途而废（注意 QUPv3 异步指针生命周期！）
- **技术剖析**：启用 `s->int_ctrl`（`1`=INT1，`2`=INT2）时有一个极深的高通底层陷阱：在 [sensor_bmi423_read_setup](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.c#L2090) 中，`sensor_add_transfer(sensor_id, &int_status_reg, ...)` 是**异步排队**，框架只保存发送缓冲区指针直到 DMA 结束。因此修复时**绝不能**把 `int_status_reg` 改成普通栈局部变量，必须定义为两个 `static const uint8_t` 常量（`0x18` 与 `0x19`）再按 `s->int_ctrl` 选择指针（详见参考补丁 Fix #7）。

---

## 5. 客户常见软件问题 12 大场景排障矩阵

| 序号 | 客户报障现象 | 高概率根因排序 | 关键日志 / 寄存器核查证据 | FAE 标准解决动作 |
| :---: | :--- | :--- | :--- | :--- |
| **1** | **上电初始化失败，报 Chip ID 错误 (`rslt = -3`)** | ① I2C 地址接成 `0x69`（SDO 接高）；<br>② 1MHz I2C 上拉过弱波形畸变；<br>③ 客户自写底层漏掉 2B Dummy | 日志出现 `BMI423 soft reset failed or init failed: -3` 或 `-2`；读 `0x00` 非 `0x00AB` | 核查原理图 `SDO` 电平；先将 `BMI423_I2C_SPEED_KHZ` 改为 `400` 验证通信；用示波器确认 `VDD/VDDIO` 电平。 |
| **2** | **开机直接死机重启（FreeRTOS Panic / Stack Overflow）** | ① 未合入 `sensor.c` 的 `SENSCTRL` 栈扩容（仍为 `256`）；<br>② 调大 FIFO 帧数撑爆 `pmalloc` 池 | Core dump 指向 `SENSCTRL` 任务栈越界或 `PANIC_HYDRA_PRIVATE_MEMORY_EXHAUSTION` | 检查 ADK `sensor_hub/framework/sensor.c` 确保 `SENSOR_CTRL_TASK_STACK_SIZE` 为 `1024`；核查软件 FIFO 元素大小。 |
| **3** | **RAM Patch 校验失败 (`Check ram patch version failed`)** | ① QUPv3 单包写长度限制小于 `64+1` 字节；<br>② 软复位后 `5ms` 或启动后 `10ms` 延时被客户改短；<br>③ 混用了旧版头文件版本宏 | 日志打印 `Check ram patch version failed` 或 `BMI423 RAM Patch Load Failed`；读 `0x3F` 非 `0x0001` | 将 `BMI423_MAX_READ_WRITE_LENGTH` 降为 `32` 重试；确认 `time_wait` 延时准确；核对 `0x3C00`（非FIFO）/ `0x3800`（FIFO）。 |
| **4** | **上电成功但一直无数据上报（收不到 `DATA_READY`）** | ① 硬件接了 `INT2`（触发缺陷 #7）；<br>② 高通 PIO 管脚号配错或被其他模块复用；<br>③ 边沿中断丢失锁死 | 无 `bmi423, ts ...` 日志；Dump 寄存器看 `0x33` (`IO_INT_CTRL`)、`0x34` (`INT_CONF`)、`0x35` (`INT_MAP_HW`) | 若接 `INT2` 合入补丁 Fix #7；保持 `use_level_triggered_gpio_int = 1`；开启 `BMI423_ENABLE_HEARTBEAT = 1`。 |
| **5** | **算法 `*_init()` 返回 `-5`（或 Dual AHRS 返回 `-7`）** | ① 在传感器总线上电前调用了 `*_init()`；<br>② `BMI423_SUPPORT_ALGORITHM` 被设为 `0`；<br>③ `set_sensor_id` 传入了错误 ID | 日志打印 `initialization result: -5`（或 `-7`）以及 `[BOSCH-ALGO][ERR] bmi423_comm_read: FAILED` | 确保在 `sensor_create_lsm6ds_chain` 总线上电成功之后再调用 `*_init()`，且 `BMI423_SUPPORT_ALGORITHM = 1`。 |
| **6** | **单耳佩戴时空间音频完全不动（四元数恒为 0）** | 触发**缺陷 #3**：单耳或蓝牙未组队时 `customer_get_time_map` 返回 `FALSE`，驱动把 `quant_w/x/y/z` 强制清零 | `Head orientation` 原始打印非零，但 `fifo_item_t.quant_*` 全为 `0` | 立即合入参考补丁 **Fix #3**，解耦单耳四元数与双耳墙钟标志。 |
| **7** | **单/双/三击敲击（TAP）完全不触发，或用一会儿后突然失灵** | ① 开了 `BMI423_ENABLE_FIFO = 1`（加载了无 TAP 的 `0x3800` 固件）；<br>② 触发过 Any/No-Motion 抹除了 `0x36`（**缺陷 #6**） | Dump 寄存器 `0x21` bit 9~11 是否为 1；`0x36` (`INT_MAP_FEAT_ENG`) 是否被清成 `0x0000` | 确保 `BMI423_ENABLE_FIFO = 0`；合入参考补丁 **Fix #6**。 |
| **8** | **摇头/点头手势（Head Gesture）完全识别不到或方向颠倒** | ① 未执行 HMC 校准或开机未回灌 HMC（`s->hmc_data` 全 0）；<br>② 先调了 `head_gesture_init` 后回灌 HMC | 日志中 `HMC correction 0 0 0 0`；手势 ID 恒为 `0` 或点头误判为摇头 | 严格按 3.3 节顺序：**先上电 → 回灌 Manual HMC → 再调用 `head_gesture_init()`**。 |
| **9** | **触发 HMC 自动校准后，整个传感器控制卡死无响应** | 触发**缺陷 #5**：用户未做点头动作，`bmi423_trigger_head_orientation_calibration` 卡死在 `for (;;)` | 日志停留在 `Do a nod movement`，之后一切 `sensor_configure` 均无返回 | 合入参考补丁 **Fix #5**（增加 30s 超时退出，且修复二次 Manual 校准不写入问题）。 |
| **10** | **Dual AHRS 持续报 `wall clock not ready` 或双耳融合姿态跳变/乱飞** | ① `customer_get_time_map` 误差 > 5ms；<br>② 单耳重连后只重置了一边导致 `session_id` 失配；<br>③ 双线程未加 Mutex 并发踩内存 | 日志刷 `[BOSCH-ALGO][WARN] Head orientation wall clock not ready!` 或 `DAHRS step failed` | 校验双耳蓝牙墙钟抖动 $\le 1\text{ms}$；重连时双耳同步重调 `dual_ahrs_wrapper_init`；外层加互斥锁保护。 |
| **11** | **日志频繁打印 `FIFO full, dropping oldest data`** | ① 开启了 `BMI423_SHOW_DATA_LOG = 1` 阻塞日志过多；<br>② App 消费任务被耗时操作卡住超过 `70ms`（7 帧 × 10ms） | 日志出现 `[BOSCH][WARN] sensor X FIFO full, dropping oldest data` | 关闭 `BMI423_SHOW_DATA_LOG`；排查 `app_sensor_task_handler` 中是否有阻塞蓝牙发送或 Flash 写操作。 |
| **12** | **开启硬件 FIFO 模式运行约 11 分钟后，算法时间戳异常（旧版遗留）** | 客户合入了 `< v1.1.4` 的旧版 `bmi423_driver.c`（24-bit `sensor_time * 625` 32 位乘法溢出） | 每隔约 `655 秒`（或 `1.05 秒`）时间戳发生非预期回跳 | 核对 `bmi423_driver_version.h` 确保为 `v1.1.5`（已采用 `uint64_t fifo_time_carry` 修复）。 |

---

## 6. FAE 抓 Log 规范与 `#DUMP REG#` 寄存器速查字典

### 6.1 日志过滤关键字与运行期触发寄存器 Dump 方法
指导客户使用高通 Hydracore / pydbg 工具抓 Log 时，确保开启 `DEBUG_LOG_LEVEL_INFO` 并按以下 3 个前缀检索：
- **`[BOSCH]`**：驱动层全部生命周期、错误码与寄存器快照（定义于 [bmi423_driver.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_driver.h#L80-L84)）。
- **`[BOSCH-ALGO]`**：6 大算法封装层与软件锁通信错误（定义于 [bosch_common_utils.h](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/algorithms/bosch_common/bosch_common_utils.h#L47-L51)）。
- **`#DUMP REG#`**：当 `BMI423_DUMP_REGISTER = 1` 时，不仅上电末尾会自动打印一次，FAE 还可以让客户在故障发生瞬间在代码中动态调用一行命令实时抓取现场：
  ```c
  sensor_configure(bmi423_sensor_id, SENSOR_CONFIG_BMI423_DUMP_REGISTER, 1);
  ```
  注意打印格式为：`#DUMP REG# @0x%02x <0x%02x%02x> ret %d`，尖括号内为 **16-bit 小端拼合后的十六进制字**（高字节在前 `data[1]`，低字节在后 `data[0]`，`ret 0` 代表总线读取成功）。

### 6.2 `bmi423_dump_register` 关键寄存器黄金基准值（Golden Values）速查表

以下基准值对应默认量产推荐态（**非 FIFO 模式 `BMI423_ENABLE_FIFO=0`、100 Hz、Head Orientation + Step Counter + TAP 全开、INT1 推挽高电平锁存**）：

| 寄存器地址 | 寄存器名称 | 正常期望值（参考） | 关键位域含义与异常诊断指南 |
| :---: | :--- | :---: | :--- |
| **`0x00`** | `CHIP_ID` | `<0x00ab>` | BMI423 唯一芯片标识。若为 `0x0000` 或 `0xffff` 说明总线物理不通或 Dummy 字节错位。 |
| **`0x07`** | `ERR_REG` | **`<0x0000>`** | **首要排障寄存器！** bit0=`fatal_err`，bit2=`acc_conf_err`，bit3=`gyr_conf_err`，bit6=`nvm_prog_err`。非 0 必有非法配置（如缺陷 #4 写错 ODR）。 |
| **`0x08`** | `STATUS` | `<0x00c0>` / `<0x00e0>` | bit5=`drdy_temp`，bit6=`drdy_gyr`，bit7=`drdy_acc`。判断传感器模拟前端是否正在产出新采样。 |
| **`0x1B`** | `FEATURE_STATUS_0` | 动态变化 | bit3=`anymo`，bit4=`nomo`，bit7=`single_tap`，bit8=`double_tap`，bit9=`triple_tap`。 |
| **`0x20`** | `FEATURE_IO_1` | `<0x0xxx>` | Feature Engine 状态交互字 1（修改后需写 `0x22=1` 同步）。 |
| **`0x21`** | `FEATURE_IO_2` | **`<0x0ee3>`**（全开参考） | **特性总开关快照**：bit0=`nomo`，bit1=`anymo`，bit5=`step_cnt`，bit6=`step_det`，bit9=`1-tap`，bit10=`2-tap`，bit11=`3-tap`，bit13=`gyr_off_calib`，bit14=`head_ori`（以 [bmi423_head_motion_reg.c](file:///c:/customer/Shokz/Amazon/QCS7-BMI423-I2C-WINGING-AMAZON_v1.1.5_BFT-12132-beta/drivers/bmi423_api/bmi423_head_motion_reg.c) 位域为准）。若某功能不工作，先看对应位是否为 1！ |
| **`0x23`** | `FIFO_FILL_LVL` | 非FIFO `<0x0000>` | 硬件 FIFO 当前堆积字数（Word）。若持续涨满 `0x0200`（512 words = 1KB）说明主机未及时读取。 |
| **`0x26`** | `ACC_CONF` | **`<0x4038>`** | 低字节 bit0:3=`acc_odr`（`0x8`=100Hz，`0xA`=400Hz），bit4:6=`acc_range`（`0x3`=±8g）；高字节 bit4:6=`acc_mode`（`0x4`=NORM 正常连续模式，`0x0`=OFF）。 |
| **`0x27`** | `GYR_CONF` | **`<0x4058>`** | 低字节 bit0:3=`gyr_odr`（`0x8`=100Hz），bit4:6=`gyr_range`（`0x5`=±4000dps）；高字节 bit4:6=`gyr_mode`（`0x4`=NORM，`0x0`=OFF）。 |
| **`0x30`** | `FIFO_WATERMARK` | 非FIFO `<0x0000>` | 硬件 FIFO 水位线（Word 为单位，1 Word = 2 Bytes；4 帧 × 24B = 96B = `0x0030` Words）。 |
| **`0x31`** | `FIFO_CONF` | 非FIFO `<0x0000>` | 硬件 FIFO 开关与通道选择（Acc/Gyr/SensorTime）。 |
| **`0x33`** | `IO_INT_CTRL` | **`<0x0009>`** (INT1) | INT1/INT2 电气属性：INT1 bit0=`lvl`(1=高有效)，bit1=`od`(0=推挽)，bit3=`output_en`(1=使能输出)；INT2 位于高字节 bit8~11。若为 `0x0001` 说明未开 `output_en`！ |
| **`0x34`** | `INT_CONF` | **`<0x0001>`** (Latched) | bit0:1=`int1_mode`（`0x1`=Latched 锁存，`0x3`=Pulsed Long）；bit2:3=`int2_mode`。 |
| **`0x35`** | `INT_MAP_HW` | **`<0x0005>`** (DRDY→INT1) | 硬件中断路由：bit0:1=`acc_drdy`（`1`=INT1，`2`=INT2），bit2:3=`gyr_drdy`，bit6:7=`fifo_wm`。若为 `0x0000` 说明中断被解绑未恢复（如 HMC 校准异常中断）！ |
| **`0x36`** | `INT_MAP_FEAT_ENG` | `<0x0010>` (TAP→INT1) | *(注：原厂 `reg_map[]` 漏列了 `0x36`，排查敲击/运动唤醒建议补入)* bit2:3=`gen_int_map`，bit4:5=`tap_int_map`。 |
| **`0x3A`** | `FEAT_ENG_GLOB_CTRL` | **`<0x0003>`** (非FIFO)<br>`<0x2003>` (FIFO) | 低字节 `0x03` 表示 Feature Engine 已使能启动；高字节 `0x20` 表示划分 1KB SRAM 给硬件 FIFO。 |
| **`0x3F`** | `FEAT_ENG_STATUS` | **`<0x0001>`** | **Feature Engine 存活标志！** bit0=`feat_eng_init_stat` 必须为 `1`（且 bit1 `halted` 为 `0`），否则片上固件未跑起来（四元数、计步、敲击全死）。 |
| **`0x7B`** | `LEGACY_CONF` | `<0x0000>` | 默认 `0` 表示处于 **24-bit 高精度扩展模式**（非 16-bit Legacy 截断模式）。 |
| **`0x7C`** | `PWR_CONF` | `<0x0000>` / `<0x0001>` | 高级省电配置（RAM Patch 下载与正常工作期间需确保芯片未处于深度挂起丢 RAM 状态）。 |
