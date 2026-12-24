# BMI423 双击延迟：Debug 日志与配置修改说明

## 1. 目的和结论

请韶音在**测试固件**中采集同一时间轴上的加速度波形、BMI423 敲击事件以及上层响应时间，并尝试 ACC ±16g、200 Hz，以定位双击体验较慢的环节。本文仅为修改建议，当前驱动和算法文件未修改。

**重要前置条件：不能仅将 `G8` 改成 `G16`。** 本驱动包 `drivers/bmi423_api/bmi423_defs.h:3120` 注释明确写明 ±16g 仅在 `legacy_range_conf` 使能时可用；`drivers/bmi423_api/bmi423_reg.h:3422` 说明 legacy 模式同时将 ACC、GYRO 的输出位宽由常规 24 bit 限制为 16 bit，并影响 FIFO 帧格式。当前驱动和算法按 24 bit 数据处理。请先向 Bosch 确认该芯片、RAM patch、tap/头追功能组合在 legacy 模式下的支持情况，以及非 FIFO 数据寄存器的具体对齐方式；确认并适配后，才能认为 ±16g 方案可用于正式对比。**不要仅修改量程宏或直接把所有 `24` 改成 `16`。**

在上述问题确认前，可先保持原有 ±8g，只实施 200 Hz 和日志采集，获取不依赖 legacy 的诊断数据；这只是临时诊断，不满足最终 ±16g 测试目标。

## 2. 对现有日志的观察

分析对象：`耳1.txt`，日志中的函数行号与当前驱动源码行号不同，实施时请以函数名及客户实际集成版本为准。

1. 文件中检索到两条 `Single Tap Interrupt Trigger!!!`（约第 4618、5188 行），其后各有一条 `BMI423 Sensor tap detected`；**未检索到双击、三击事件或三轴加速度采样日志**。因此无法从这份文件计算“第二次敲击到双击上报”的时间，更无法认定延迟根因。
2. 这两条客户事件日志的 `int=0x400 feature=0xc0`，与当前代码中 tap 中断 bit 10、single bit 7 的判断一致；但不应据此推断双击被芯片漏检，实际操作及客户版本尚不明确。
3. 大量连续 PIO 时间戳之间约为 10,040（例如 `457636311` 到 `457646351`）；若客户平台确认其单位为微秒，则约为 10.04 ms，对应约 100 Hz。中断可能混有其他来源，不能仅凭间隔认定配置或每一条中断都是 ACC DRDY；应以寄存器回读和连续数据共同确认。
4. 最左侧 `14:47:31:135158` 等时间多行重复，可能受采集/传输批处理影响，不适合作为逐次事件发生时间。`sensor:` 数值、PIO `ts` 与上层时间的单位、起点及同源性也应由平台确认。

## 3. 测量点和统一时间

建议记录以下信息，测试左右耳时每条均带 `sensor_id` 或左右耳标识，保证同一耳的数据可关联：

| 标记 | 位置 | 要记录什么 |
|---|---|---|
| ACC | 非 FIFO 数据处理完成解析处 | PIO/框架时间戳、芯片 24-bit sensor time、X/Y/Z 原始值、有效格式及量程 |
| TAP | tap 状态判定后、`sensor_send_event` 前 | 框架时间戳、`int_status`、`feature_status`、判定类型 |
| SEND | `sensor_send_event` 调用前后 | 上报调用的发生时间、返回值；调用前保存类型，不在发送后解引用 `msg` |
| APP | 客户实际接收 `SENSOR_BMI423_TAP` 的回调 | 接收时间、耳侧、事件类型 |
| ACTION | 实际触发播放/暂停等动作处 | 动作时间、动作类型及结果；如需衡量用户可感知响应，再记录实际音频/控制输出时间 |

- 所有 **SEND、APP、ACTION** 尽可能使用同一个已确认的单调时钟，并在记录产生时取时间，标明单位、位宽和回卷规则。当前驱动包没有可确认的“读取当前单调时间”API；请使用客户 QCS7 平台已验证的 API，不要把 `sensor_get_timestamp()` 当成当前执行时间。
- 当前 `sensor_bmi423_int_handler()` 使用 `sensor_get_pio_timestamp()` 取得 PIO 时间后写入框架，`sensor_bmi423_process_data()` 中 `sensor_get_timestamp()` 取得的是保存的框架时间；它是关联时间，不一定是当前 tap 中断的专属时间。DRDY 与 tap 共用中断、连续中断或异步读期间可能覆盖时间戳，须结合实际框架调度验证匹配关系。
- `imu_time_data.sensor_time` 是芯片时钟，非 FIFO 中当前代码没有把它和主机时间同步；不能直接用它减主机事件时间。FIFO 路径代码按 `39.0625 us/tick` 转换，24 bit 回卷约 655.36 秒；非 FIFO 的 tick 及读数对应关系仍须结合芯片文档/实测确认。
- 若日志前缀 `sensor:` 已经由平台确认是**记录产生时**的同一单调时钟，可以用其比较各日志的时间；否则需要平台在上述位置显式打点。PC 收到日志的时间不是有效替代。
- 用 ACC 波形辨认两次冲击的近似时刻 `T1`、`T2`，分别计算 `T2-T1`、`TAP-T2`、`APP-SEND`、`ACTION-APP`、`ACTION-T2`。只有时钟已同步、事件对应关系已确认时才能相减；200 Hz 的 5 ms 离散采样、滤波/带宽、峰值辨识和时钟映射均带来误差。需要精确物理敲击时刻时，使用外部同步触发或同步视频/示波器。

## 4. 配置 200 Hz

### 4.1 默认采样率

`drivers/bmi423_config.h:63` 中当前非 FIFO 分支为 100 Hz；本次使用 tap 路径，请保持 `BMI423_ENABLE_FIFO 0`，将非 FIFO 分支修改为：

```c
#if BMI423_ENABLE_FIFO
#define BMI423_SAMPLE_RATE                  (400)
#else
#define BMI423_SAMPLE_RATE                  (200)
#endif
```

不要只设置 `BMI423_HEAD_ORIENTATION_SAMPLE_RATE`：它是头姿功能配置，不等同于 ACC ODR。此驱动的 `bmi423_set_sensor_odr_config()` 同时对 ACC 和 GYRO 设置同一个 ODR，因此这里会使两者均为 200 Hz，头追相关模块的输入节奏、功耗和带宽均需回归。

`sensor_bmi423_on()` 根据 `s->interval` 调用 `bmi423_match_odr()`，200 Hz 对应 `BMI423_USR_ACC_CONF_ACC_ODR_HZ200`、寄存器字段值 `0x09`。如客户集成层通过 `SENSOR_CONFIG_BMI423_INTERVAL` 或 `SENSOR_CONFIG_DATA_RATE` 设置了其他速率，也需检查实际调用和开机顺序，最终以回读为准；不要把 `200` 当作寄存器字段直接写入。

### 4.2 修正运行时 ODR 字段转换

当前 `drivers/bmi423_driver.c:1761` 的 `bmi423_handle_odr_request()` 在 `BMI423_ENABLE_HEAD_ORIENTATION=1` 且传感器已开启时，将 `s->interval` 固定为 `BMI423_SAMPLE_RATE`，但后续却直接把未转换的请求值 `value` 传给接受**寄存器编码**的 `bmi423_set_sensor_odr_config()`。因此需要将现有条件编译块：

```c
#if BMI423_ENABLE_HEAD_ORIENTATION
    s->interval = BMI423_SAMPLE_RATE;
#else
    s->interval = value;
    value = bmi423_match_odr(value);
#endif
```

替换为：

```c
#if BMI423_ENABLE_HEAD_ORIENTATION
    s->interval = BMI423_SAMPLE_RATE;
#else
    s->interval = value;
#endif
    value = bmi423_match_odr(s->interval);
```

保留原来的 OFF 分支、返回值及出错处理；该修改只解决调用方输入 Hz 与寄存器编码不一致的问题。检查客户版本是否已有同等修复，避免重复修改。调用方和算法对实际 ODR 的假设需保持一致。

## 5. 配置 ±16g：确认后在隔离测试固件实施

### 5.1 先确认格式及功能兼容

请 Bosch 确认以下内容后再按 5.2 设置：

1. 当前芯片版本和 hearable RAM patch 是否允许 legacy 模式下同时使用 tap、head orientation、step counter，是否有运行顺序或功能限制；特别是设置后 feature engine 是否报告错误。
2. legacy 模式下 `ACC_DATA_X_LSB` 起始的非 FIFO 输出具体字节布局、符号扩展和对齐方式，以及现有 30 字节读取和 `bmi423_combine_imu_time_data()` 是否仍正确；GYRO 同样确认。**不能仅依据字段名推断是低 16 位还是高 16 位。**
3. legacy 开启、ACC/GYRO 改配置的许可顺序、是否需暂停传感器/feature，以及需要的稳定等待时间。以下为修改点示意，实际顺序以 Bosch 书面确认和客户平台要求为准。

建议先只测试非 FIFO：`BMI423_ENABLE_FIFO=0`，并确认客户运行时没有设置 `SENSOR_CONFIG_BMI423_DATA_BULK_MODE`。当前 `sensor_bmi423_process_fifo_data()` 也未包含 `sensor_bmi423_process_data()` 中的 tap 事件处理；FIFO 与 tap 的组合不能假设可用。

### 5.2 设备配置修改点

在 `sensor_bmi423_on()` 中，RAM patch 初始化成功后、首次调用 `bmi423_set_sensor_odr_config()` 前，按照 Bosch 确认的安全时序，调用现有 API 设置 legacy 模式，并逐项检查、回读：

```c
uint8_t legacy_mode = 0;
rslt = bmi423_reg_set_legacy_conf(
    BMI423_USR_LEGACY_CONF_LEGACY_RANGE_CONF_LEGACY, &s->dev);
if (rslt != BMI423_OK) {
    BMI423_LOG_ERROR("Set legacy mode failed %d", rslt);
    return SENSOR_STATUS_FAILED;
}
rslt = bmi423_reg_get_legacy_conf(&legacy_mode, &s->dev);
if (rslt != BMI423_OK ||
    legacy_mode != BMI423_USR_LEGACY_CONF_LEGACY_RANGE_CONF_LEGACY) {
    BMI423_LOG_ERROR("Legacy mode readback failed rslt %d mode %u",
                     rslt, (unsigned)legacy_mode);
    return SENSOR_STATUS_FAILED;
}
```

软复位会改变设备状态，因此每次重新初始化均需按已确认时序重新设置并回读；若客户版本有其他复位、重新配置或 alternate configuration，也需确认最终生效状态。

在 `bmi423_set_sensor_odr_config()` 中，仅将：

```c
accel_conf.acc_range = BMI423_USR_ACC_CONF_ACC_RANGE_G8;
```

改为：

```c
accel_conf.acc_range = BMI423_USR_ACC_CONF_ACC_RANGE_G16;
```

保留现有 `acc_odr = odr`、`acc_bw = ...AUTO`、`acc_avg_num = ...AVG1`，不要同时改 tap 参数，以便区分变量。`G16` 字段编码是 `0x03`；与 ODR 字段 `0x09` 是两个独立字段，不要把二者当作完整寄存器值。

### 5.3 同步数据解释及消费者

确认第 5.1 节的真实布局后，选择并贯通**一种**内部数据契约：

- 如果消费者改为使用符号扩展后的 16-bit 数值：±16g 的 ACC 比例为 `16 / 32768 g/LSB`，即 488.28125 µg/LSB；静止单轴约 1g 时绝对值约 2048 LSB。GYRO 当前设置为 ±4000 dps，其对应的 16-bit 比例为 `4000 / 32768 dps/LSB`。应同步适配解析、量程 getter、`BMI423_SIGNIFICANT_BITS_ACC/GYRO`、比例计算和所有直接消费原始数据的代码，并检查 gyro offset 的独立格式，不能把 offset 位宽一起盲改。
- 若 Bosch 确认数据可安全归一化为既有 24-bit 内部契约，则在边界处对有效 16-bit 值做有符号扩展及正确对齐，再保留 24-bit 比例；例如已确认得到 `int16_t v` 后，可用 `(int32_t)v * 256`，避免对负数左移。此方案仍需分别确认 ACC、GYRO 格式和所有消费者。±16g、24-bit 归一化后的静止 1g 约 524288 LSB；这是软件表示，不代表新增了传感器精度。

`drivers/bmi423_driver.h:111` 的 `BMI423_ACC_RANGE` 当前是 8，`sensor_bmi423_get_config()` 会把它作为 `SENSOR_CONFIG_BMI423_ACCEL_G` 返回；实际生效为 ±16g 时应同步更新为 16，并同步检查：

- `BMI423_ACCEL_SCALE_VALUE` 内硬编码的 `1 << 24`、`BMI423_SIGNIFICANT_BITS_ACC`、`BMI423_SIGNIFICANT_BITS_GYRO`、GYRO scale getter。
- `algorithms/activity_recognition/activity_recognition_wrapper.c`、`algorithms/neck_monitor/neck_monitor_wrapper.c`、`algorithms/sedentary_reminder/sedentary_reminder_wrapper.c` 中的量程/位宽比例及采样率；头姿、头势和客户 framework 也需核对 GYRO 原始数据解释。`drivers/framework_modify.patch` 中同样存在消费者，客户实际移植版本可能不同。
- 固定量程声明与实际寄存器、采样格式及运行时请求保持一致。只把 `BMI423_ACC_RANGE` 改 16 而不适配位宽，可能导致波形/算法数值明显错误。

**不能据此推断 tap 内部检测必然使用同一原始输出格式，或 ±16g 必然降低延迟。** 测试前后需验证双击识别率、误触率、头追及其他依赖功能。

## 6. 配置回读与错误检查

在最终配置完成并启用 feature 之后，以及每次运行时 ODR/模式更改后，在允许安全读寄存器的上下文使用 `bmi423_reg_get_legacy_conf()`、`bmi423_reg_get_acc_conf()`、`bmi423_reg_get_gyr_conf()`，逐个检查返回值并记录：

```text
BMI423_CFG sid=<id> legacy=<0|1> acc_odr=<hex> acc_range=<hex>
           acc_mode=<hex> acc_bw=<hex> acc_avg=<hex>
           gyr_odr=<hex> gyr_range=<hex> gyr_mode=<hex> fifo=<0|1>
```

字段来自 `struct bmi423_acc_conf` 的 `acc_odr/acc_range/acc_mode/acc_bw/acc_avg_num` 及 `struct bmi423_gyr_conf` 的 `gyr_odr/gyr_range/gyr_mode`，FIFO 可用 `s->fifo_mode`。读取失败必须打印错误码并将该轮标记无效；不要把未成功读取的字段当作配置成功。目标是 `legacy=1`、`acc_odr=0x09`、`acc_range=0x03`、`fifo=0`，GYRO ODR 也应按现有代码为 200 Hz；同时读取并记录芯片错误寄存器及 feature 相关配置错误，检查 alternate 配置是否覆盖 user 配置。**寄存器回读正确不等于已验证输出格式或算法兼容。**

可在初始化完成后用现有 `bmi423_dump_register()` 作为辅助（`BMI423_DUMP_REGISTER=1`），但运行时修改后也应单独回读；请记录 RAM patch/驱动版本及读回错误码。

## 7. 加速度与敲击日志修改

### 7.1 ACC：复用已读取的数据，不额外读取传感器

当前 `BMI423_SHOW_DATA_LOG=1` 且非 FIFO 路径已有 `bmi423, ts ..., ax ...` 日志，客户日志未见该行，需确认实际版本、日志过滤等级及是否丢失。建议在 `sensor_bmi423_process_data()` 内，紧接现有：

```c
(void)bmi423_combine_imu_time_data(&imu_time_data, valid_data_buf);
```

增加或替换现有逐帧日志为以下测试打印，**不要重复两套逐帧 INFO**：

```c
#if BMI423_SHOW_DATA_LOG
        BMI423_LOG_INFO("BMI423_ACC sid=%u pio_ts=%u st_raw=%u ax_raw=%d ay_raw=%d az_raw=%d",
                        (unsigned)sensor_id, (unsigned)ts,
                        (unsigned)imu_time_data.sensor_time,
                        (int)imu_time_data.accel_data_x,
                        (int)imu_time_data.accel_data_y,
                        (int)imu_time_data.accel_data_z);
#endif
```

`ts` 在函数入口已由 `sensor_get_timestamp(sensor_id)` 获取；`st_raw` 是原始芯片时间，不是微秒。`ax_raw/ay_raw/az_raw` 在 legacy 布局验证及解析适配前只能当作当前解析器输出，**不能直接声称物理值正确**。推荐保留原始整数，离线按第 5.3 节实际确认的数据契约转换；附上静止约 1g 的自检。若 `sensor_id_t` 或平台格式化实现与示例不兼容，请按平台既有日志格式调整。

在驱动数据未就绪、转输失败、时间戳被覆盖、读取多个周期漏样时不能把每条记录当作一个准确的 200 Hz 采样点。记录采样序号/丢包数和读取错误；序号应在每个 sensor 实例中维护，避免双耳共用静态计数。若现有接口不能可靠判断有效性，请在日志中明确标记，不要编造有效标志。

### 7.2 TAP：记录实际状态和事件，不改变分类逻辑

在 `sensor_bmi423_process_data()` 的 `#if BMI423_ENABLE_TAP` 块中，保留原 bit 判定和现有 single/double/triple 分支。在三个分支给 `msg->trigger_tap` 赋值后、原有 `sensor_send_event()` 调用前增加：

```c
            unsigned tap_type = msg->trigger_tap;
            BMI423_LOG_INFO("BMI423_TAP sid=%u pio_ts=%u int=0x%04x feat=0x%04x type=%u",
                            (unsigned)sensor_id, (unsigned)ts,
                            (unsigned)int_status_val, (unsigned)feature_status_val,
                            tap_type);
            bool sent = sensor_send_event(sensor_id, SENSOR_BMI423_TAP, msg);
            BMI423_LOG_INFO("BMI423_SEND sid=%u pio_ts=%u type=%u accepted=%u",
                            (unsigned)sensor_id, (unsigned)ts, tap_type,
                            (unsigned)sent);
```

上述代码**替换**原有的一行 `(void)sensor_send_event(...)`，不要再调用第二次。`type=1/2/3` 对应 single/double/triple。返回值仅表示框架 API 返回的状态，不代表上层已处理完成；调用后 `msg` 的所有权按框架定义处理，上例不再访问 `msg`。如客户平台要求 C90 声明位置或 `sensor_send_event` 签名与当前包不同，请依实际平台调整。

注意 `BMI423_SEND` 内的 `pio_ts` 仍是先前保存的中断关联时间，不是发送时刻；实际 SEND/APP/ACTION 时间使用第 3 节确认的同源当前时钟或可靠日志前缀。上述 TAP 打印位于发送之前，会引入测量扰动：精确比较时应优先采用平台确认安全的轻量时间戳/内存缓冲，稍后异步导出，并做开关日志对照。原代码依次判断 single、double，否则按 triple 分支处理；状态组合/零值也需要结合 `feat` 原始字段分析，不应把默认分支无条件当作芯片明确报告 triple。不要为了调试改变优先级或私自清状态寄存器。

### 7.3 客户应用侧

在客户实际接收 `SENSOR_BMI423_TAP` 的事件处理入口、最终动作执行处各加一条使用同源单调时钟的日志，例如：

```text
BMI423_APP    sid=<id> mono_us=<now> type=<1|2|3>
BMI423_ACTION sid=<id> mono_us=<now> action=<name> result=<result>
```

这是日志格式示意，`<now>` 必须由客户已确认的实际 API 在各位置取值，并确认其与 SEND 记录同源。若发送和接收不在同一时钟域，需建立同步及误差范围；不能直接相减。必要时增加不改变现有消息 ABI 的关联标识，或按耳侧、事件类型及有序时间匹配并注明歧义。不要从事件消息中假设已有时间戳字段。

## 8. 采集与验收

1. 先保存原固件版本、编译选项、寄存器、日志等级；准备：A 原 ±8g/100 Hz，B ±8g/200 Hz，C 已确认兼容的 ±16g/200 Hz。分别同条件测试，才能区分 ODR 与量程影响。若 C 尚未获得 Bosch 兼容确认，应明确标记阻塞，不能拿伪 ±16g 数据替代。
2. 每组分别做静止、单击、双击、三击及非敲击干扰，左右耳分别测试。建议每耳每组至少 30 次有效双击，记录每次成功/漏报/误报，实际次数和动作间隔；包括正常、偏快、偏慢手法，不要只提交成功片段。测试前后以回读验证配置；200 Hz 时无丢样连续 ACC 间隔应接近 5 ms，并报告实际分布与丢样，不要求每一个中断都恰为 5 ms。
3. 每次采集保留操作前至少 1 秒、操作后至少 1 秒的连续 ACC 和完整 TAP/SEND/APP/ACTION；若日志缓冲不足，要扩大采集窗口并上报溢出/丢包，不做抽点。静止三轴幅值和 ±16g 比例依第 5.3 节核验；再测试陀螺仪比例、头追、算法输入与功耗。
4. 对确认可对应的双击，统计第二峰至驱动事件、驱动发送至 APP、APP 至 ACTION、第二峰至 ACTION 的中位数、P90/P95、最大值及样本数；同时记录无事件的漏报。按同一时钟域计算并注明 5 ms 采样和同步误差。不要把本附件里的单击结果当双击延迟。
5. 200 Hz 逐帧文本日志可能造成串口拥塞、调度延迟和丢帧。建议短时抓取或使用有溢出计数的 RAM 环形缓冲批量导出；保留日志开启/关闭对照。可在测试构建中适当抑制原每次 PIO 的 DEBUG 打印，但保留 TAP/SEND 和数据时间关联；不要在中断处理函数内增加逐次大段打印或额外 I2C 访问。
6. 请客户回传：未截断原始日志、驱动及 RAM patch 版本、左右耳标识、编译宏、配置回读及错误码、数据格式/时钟单位说明、实际操作记录、漏报与日志溢出信息，以及本次代码改动。不要更改 tap 的 `wait_for_timeout`、`max_gesture_dur`、阈值或三击使能来“先调快”；这些可能影响识别/误触，待波形与事件链路证据齐全后再由 Bosch 单独评估。
