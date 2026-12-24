# BMI423 Qualcomm S7 Driver

## Reference_information
## Reference_information

### Driver debug
- Activity recognition
- Step counter
- Head gesture
- Head orientation

### Changes in This Release
Copy the `drivers` folder to `<ADK_ROOT>/sensor/qcc722x/sensor_hub/drivers/`.
Copy the `algorithms` folder to `<ADK_ROOT>/sensor/qcc722x/sensor_hub/algorithms/`.


#### 2. Integrate Platform Code
Apply the platform modifications in the `sdk` folder to the corresponding files under:
```
<ADK_ROOT>/sensor/qcc722x/
```
See the [Framework Modifications](#framework-modifications) section for detailed integration instructions.


### Important Notes
1. The IMU data reported by the driver is raw and must be scaled by the application.
2. The accelerometer scale factor is $\frac{range \times 2 \times G}{2^{24}}$, where `range` is the value returned by the driver in response to `SENSOR_CONFIG_BMI423_ACCEL_G`, and `G` is the gravitational acceleration. The scaled unit is $m/s^2$.
3. The gyroscope scale factor is the value returned by the driver in response to `SENSOR_CONFIG_GYRO_SCALE`. It is in Q10 format, so the application must first convert it to a floating-point value. The unit is $mdps/lsb$.
4. The `ts_xyz3_quaternion_temp_int32` structure stores head orientation values. See [Framework Modifications](#framework-modifications) for details.
5. Temperature is reported in Q8 format in degrees Celsius. The application must convert it to a floating-point value.
6. The driver uses a level-triggered interrupt by default. Some interrupts may be missed when using rising-edge triggering.
7. Any Motion and No Motion detection are disabled by default. Enable them by sending the `SENSOR_CONFIG_BMI423_MOTION_DETECT_MODE` and `SENSOR_CONFIG_BMI423_NO_MOTION_MODE` configurations. Once a motion event is triggered, both features are disabled.
8. Any Motion and No Motion detection each have three configurable parameters. Update the following macro definitions in `<ADK_ROOT>/sensor/qcc722x/sensor_hub/drivers/bmi423_config.h`:

```c
/* no motion params */
#define BMI423_NO_MOTION_SAMPLE_RATE BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO_HZ200
#define BMI423_NO_MOTION_DURATION 0xa
#define BMI423_NO_MOTION_WAIT_TIME 0x3

/* any motion params */
#define BMI423_ANY_MOTION_SAMPLE_RATE BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO_HZ200
#define BMI423_ANY_MOTION_DURATION 0xa
#define BMI423_ANY_MOTION_WAIT_TIME 0x3
```
9. See [Head Orientation Calibration](#head-orientation-calibration) for the calibration procedure and HMC parameter APIs.
10. When head orientation is enabled (macro `BMI423_ENABLE_HEAD_ORIENTATION`), the sensor ODR is fixed at `BMI423_SAMPLE_RATE`, which is 100 Hz by default.
11. The driver also supports FIFO mode, see [FIFO Mode](#fifo-mode). FIFO mode is disabled by default and is not recommended for normal use.


### Head Orientation Calibration
Enable head orientation support with `BMI423_ENABLE_HEAD_ORIENTATION`. Include `bmi423_driver.h` and use the sensor ID returned by `sensor_bmi423()`.


#### Automatic Calibration
Send `SENSOR_BMI423_HEAD_ORIENTATION_CALIBRATE` with `BMI423_HEAD_ORIENTATION_AUTOMATE_CALIBRATION` as its value. After the command succeeds, the driver has read the HMC parameters from the sensor; retrieve the cached values with `sensor_bmi423_get_hmc_params()`:
```c
struct bmi423_hmc_output hmc_params = {0};
sensor_status_t status = sensor_configure(
   sensor_id,
   SENSOR_BMI423_HEAD_ORIENTATION_CALIBRATE,
   (uint32_t)BMI423_HEAD_ORIENTATION_AUTOMATE_CALIBRATION);

if (status == SENSOR_STATUS_SUCCESS) {
   sensor_bmi423_get_hmc_params(sensor_id, &hmc_params);
}
```

When calibration reaches the nod step, the driver sends a `SENSOR_BMI423_HMC_CALIB` event with `sensor_bmi423_hmc_calib_t.event` set to `BMI423_HMC_CALIB_EVT_DO_NOD` to prompt the user to nod.


#### Manual Calibration
To apply externally provided HMC correction values, first place them in `struct bmi423_hmc_output` and call `sensor_bmi423_set_hmc_params()`. Then send `SENSOR_BMI423_HEAD_ORIENTATION_CALIBRATE` with `BMI423_HEAD_ORIENTATION_MANUAL_CALIBRATION` to write the values to the sensor and complete calibration:
```c
struct bmi423_hmc_output hmc_params = {
   .hmc_output_x = hmc_x,
   .hmc_output_y = hmc_y,
   .hmc_output_z = hmc_z,
   .hmc_output_w = hmc_w,
};

sensor_bmi423_set_hmc_params(sensor_id, &hmc_params);
sensor_status_t status = sensor_configure(
   sensor_id,
   SENSOR_BMI423_HEAD_ORIENTATION_CALIBRATE,
   (uint32_t)BMI423_HEAD_ORIENTATION_MANUAL_CALIBRATION);
```

`sensor_bmi423_set_hmc_params()` and `sensor_bmi423_get_hmc_params()` only copy values to or from the driver's in-memory HMC structure; neither function communicates with the sensor. The calibration configuration command is required to perform the sensor operation. Once calibration succeeds, the driver automatically reads the HMC parameters back from the sensor into its structure, so `sensor_bmi423_get_hmc_params()` can be used to retrieve the resulting values.


### FIFO Mode
FIFO mode is controlled by the following macro in `bmi423_config.h`. It is disabled by default:
```c
#define BMI423_ENABLE_FIFO 0
```
Set `BMI423_ENABLE_FIFO` to `1` to enable it. FIFO data can consume a large amount of memory. The data type used to store and report FIFO data is described in [Framework Modifications](#framework-modifications).

**Limitations when FIFO mode is enabled:**
- The TAP feature is **not available**.
- The other algorithms (activity recognition, step counter, head gesture, neck monitor, sedentary reminder, step cadence, Dual AHRS) are not adapted to FIFO mode yet, so their outputs are **not reliable**.

**Related parameters in `bmi423_config.h`:**
```c
#if BMI423_ENABLE_FIFO
#define BMI423_SAMPLE_RATE                  (400)
#else
#define BMI423_SAMPLE_RATE                  (100)
#endif
#define BMI423_EXPECTED_FIFO_FRAMES         (4)
#define BMI423_FIFO_REDUNDANT_FRAMES        (0)
```
| Macro | Default | Description |
| --- | --- | --- |
| `BMI423_SAMPLE_RATE` | 400 Hz with FIFO, 100 Hz without FIFO | Sensor ODR. Enabling FIFO sets it to 400 Hz by default. It can be modified. Accel and gyro are fixed to the same rate. |
| `BMI423_EXPECTED_FIFO_FRAMES` | 4 | FIFO watermark in frames. An interrupt is generated each time the FIFO holds this many frames, so the interrupt rate is `BMI423_SAMPLE_RATE / BMI423_EXPECTED_FIFO_FRAMES`. With the defaults, $400 / 4 = 100$ Hz. |
| `BMI423_FIFO_REDUNDANT_FRAMES` | 0 | Number of extra frames read on every interrupt. The watermark stays at `BMI423_EXPECTED_FIFO_FRAMES`, and each interrupt reads `BMI423_EXPECTED_FIFO_FRAMES + BMI423_FIFO_REDUNDANT_FRAMES` frames. With `0`, only the watermark frames are read. |


### Dual AHRS Algorithm

#### Overview
Dual AHRS (dual-earbud head tracking) fuses the head orientation reported by the BMI423 in each earbud and outputs a single head pose, in a shared reference frame. The result is the `centered_head` quaternion (`[w, x, y, z]`, `float[4]`), which is already recentered and can be used directly for spatial audio rendering. Compared with single-earbud head orientation, it tolerates one earbud being worn differently, adjusted or removed, and it supports recentering.

Requirements:
- Both earbuds must run the same build of the algorithm library.
- Both earbuds must have calibrated head orientation (see [Head Orientation Calibration](#head-orientation-calibration)) with `BMI423_ENABLE_HEAD_ORIENTATION` enabled.
- The two earbuds must share a time base (see [Time Mapping](#time-mapping)); the timestamps of the two earbuds should agree within 1 ms and must agree within 5 ms. The algorithm does not estimate clock offset or drift.
- A Bluetooth link between the earbuds is needed to exchange algorithm messages (at most `DAHRS_INTF_MESSAGE_MAX_BYTES` = 39 bytes each, typically 14 to 20 bytes, about 10 messages and 0.2 KB per second in each direction). Messages must be delivered in order; a link delay below 100 ms is fine, and peer samples more than 600 ms off are discarded. Lost messages are tolerated.
- The input is the head orientation output of the BMI423 (100 Hz by default; the algorithm accepts 25 to 200 Hz with consecutive samples at most 50 ms apart).

The wrapper is in `algorithms/dual_ahrs/dahrs_wrapper.h`. It is a singleton, so only one instance exists per earbud.


#### Simulation Macro DAHRS_STANDALONE_SIM
`DAHRS_STANDALONE_SIM` is only for bench testing on a single earbud without a peer. When defined, `dahrs_stub.c` supplies a dummy send function and a fixed time map, and the algorithm runs in stand-alone mode.

**Do not define `DAHRS_STANDALONE_SIM` in real use.** Remove the following line from `sensor_hub/Sconscript` (it is only present for the simulation build):
```python
env.AppendUnique(CPPDEFINES=['DAHRS_STANDALONE_SIM'])
```
Without the macro, `dahrs_stub.h` and `dahrs_stub.c` are not compiled, so the functions below must be implemented by the customer in the sensor hub.


#### Functions to Implement

##### Time Mapping
Declared in `dahrs_stub.h` (the declarations are only visible under `DAHRS_STANDALONE_SIM`; copy them into your own header for real use):
```c
typedef struct {
   uint32_t local_ref_us;      /* Sensor hub time */
   uint32_t wallclock_ref_us;  /* Time shared by both earbuds */
} customer_time_map_t;

bool customer_get_time_map(customer_time_map_t *map);
```
- `local_ref_us` is the sensor hub time and `wallclock_ref_us` is the time synchronized between the two earbuds, both sampled at the same instant.
- `customer_get_time_map()` fills `map` (output parameter) and returns `TRUE` when the time of the two earbuds is synchronized. It returns `FALSE` when the two earbuds cannot be synchronized (for example, no link yet).
- The driver calls it for every sample. It converts the sample timestamp with `sensor_hub_time + (wallclock_ref_us - local_ref_us)`. While it returns `FALSE`, samples are marked invalid (`ho_valid` = false) and `dual_ahrs_wrapper_process()` ignores them and returns an error.


##### Sending Data to the Peer
```c
typedef void (*dual_ahrs_send_fn)(void *context, const uint8_t *message, uint16_t size);
```
- Implement this function to send `message` (`size` bytes) to the other earbud over Bluetooth. `context` is the pointer given as `send_context` in `dual_ahrs_wrapper_init()`, for example the Bluetooth connection or channel handle.
- Register it with `dual_ahrs_wrapper_init()`. The wrapper calls it from inside `dual_ahrs_wrapper_process()` and `dual_ahrs_wrapper_process_peer_message()` whenever there is a message to send. `message` is only valid during the call, so send or copy it immediately and do not block.


##### Receiving Data from the Peer
When the earbud receives a message sent by the other earbud's send function, call `dual_ahrs_wrapper_process_peer_message()` with the received bytes unchanged.


#### Calling Sequence
```mermaid
flowchart TD
    A[Both earbuds calibrated, peer hmc exchanged] --> B[dual_ahrs_wrapper_init]
    B --> C[dual_ahrs_wrapper_set_configuration, optional]
    C --> D[Per FIFO item: dual_ahrs_wrapper_process]
    D --> E[Bluetooth RX: dual_ahrs_wrapper_process_peer_message]
    D --> F[Re-pair / reset: dual_ahrs_wrapper_init again]
```


##### dual_ahrs_wrapper_init
```c
int8_t dual_ahrs_wrapper_init(sensor_id_t sensor_id,
                              bool is_primary,
                              const struct bmi423_hmc_output *peer_mount,
                              dual_ahrs_send_fn send_fn,
                              void *send_context);
```
| Parameter | Description |
| --- | --- |
| `sensor_id` | Sensor ID returned by `sensor_bmi423()`. |
| `is_primary` | `1` if this earbud is the primary earbud, otherwise `0`. The two earbuds must use different values. |
| `peer_mount` | The raw HMC parameters (`struct bmi423_hmc_output`) read from the peer earbud's sensor, which the customer must get from the peer over Bluetooth. Must not be `NULL`. |
| `send_fn` | Bluetooth send function, see [Sending Data to the Peer](#sending-data-to-the-peer). Must not be `NULL`. |
| `send_context` | Context passed to `send_fn`. |

- The HMC of this earbud is read by the wrapper with `sensor_bmi423_get_hmc_params()`, so **head orientation calibration must have completed before calling init**, otherwise the mount is wrong. Obtain the peer HMC the same way on the other earbud (`sensor_bmi423_get_hmc_params()`) and send it over.
- Call it once after calibration and after the peer HMC is known. It can be called repeatedly: call it again whenever a reset is needed, for example when the user re-pairs the earbuds, the peer changes, the Bluetooth link is rebuilt or either earbud is recalibrated. Every call starts a new session, clears the internal state and discards learned state such as the neutral.
- The session ID is generated inside the wrapper and increases by one on every call. Messages with a different session ID are dropped. Therefore **both earbuds must call `dual_ahrs_wrapper_init()` the same number of times since boot**; whenever one earbud reboots or re-initializes, re-initialize the other earbud too, otherwise no peer message is accepted.
- Do not change the HMC while tracking; after a new calibration, call init again.
- Messages from the peer received before the first valid local sample are dropped.
- Returns `DAHRS_INTF_OK` on success. On the first successful call the software lock is released through the BMI423 handshake; a failure returns `DAHRS_INTF_E_LICENSE`.
- Initialization example for real use (no `DAHRS_STANDALONE_SIM`):
```c
struct bmi423_hmc_output peer_mount = { /* hmc received from the peer earbud */ };
int8_t rslt = dual_ahrs_wrapper_init(sensor_id, is_primary, &peer_mount, my_bt_send, &my_bt_ctx);
```


##### dual_ahrs_wrapper_process
```c
int8_t dual_ahrs_wrapper_process(const fifo_item_t *fifo_data, float centered_head[4]);
```
- Call it for every FIFO item reported by the BMI423 (see `sensor_send_dahrs_data()` in [Framework Modifications](#framework-modifications)). The driver output rate is `BMI423_SAMPLE_RATE` (100 Hz by default).
- It may call `send_fn` internally.
- Return values:

| Return value | Meaning |
| --- | --- |
| `DAHRS_INTF_OK` (0) | There is a new pose. Read it from `centered_head`. |
| `DAHRS_INTF_NO_POSE` (1) | No new usable pose. |
| Negative value | Error. Includes `-1` for a `NULL` argument or invalid time (see [Time Mapping](#time-mapping)), and `DAHRS_INTF_E_*` codes from the algorithm. |


##### dual_ahrs_wrapper_process_peer_message
```c
int8_t dual_ahrs_wrapper_process_peer_message(const uint8_t *message, uint16_t size);
```
- Call it when a Bluetooth message from the other earbud is received. It does not output a pose; the pose is output by `dual_ahrs_wrapper_process()`.
- It may call `send_fn` internally to send a reply.
- Call it from the same task context as `dual_ahrs_wrapper_process()`, or protect both with the same lock, because they share one algorithm instance.
- Messages that are outdated, malformed or from a different session are rejected by the algorithm, which is harmless. Returns `DAHRS_INTF_OK` or a negative error.


##### dual_ahrs_wrapper_set_configuration
```c
int8_t dual_ahrs_wrapper_set_configuration(const dual_ahrs_wrapper_tuning_config_t *config);
```
- Optional. Defaults are used when it is never called. Passing `NULL` restores the default values.
- Tunable parameters (`dual_ahrs_wrapper_tuning_config_t`): `peer_timeout_us`, `smoothing_sec`, `recenter_still_sec`, `recenter_transition_sec`, `recenter_tolerance_rad`, `fast_rate_hz`.
- Meaning and defaults:

| Parameter | Default | Meaning |
| --- | --- | --- |
| `peer_timeout_us` | 3000000 | Without data from the peer for this long, the status reports `peer_lost`. Tracking continues. |
| `smoothing_sec` | 0.025 | Output smoothing time constant; `0` disables smoothing. |
| `recenter_still_sec` | 5 | Stillness time before automatic recentering; `0` disables it. |
| `recenter_transition_sec` | 2 | Duration of the glide to a new neutral. |
| `recenter_tolerance_rad` | 5 degrees | Head sway still counted as stillness. |
| `fast_rate_hz` | 10 | Message rate used while starting, during fast head motion or while an earbud is handled (10 to 100). Must be the same on both earbuds. A higher value gives faster recovery after handling but needs more link traffic (about 20 bytes per message). |

- The earbud mount (`peer_mount` and this earbud's HMC), `is_primary` and the session cannot be changed here. To change them, call `dual_ahrs_wrapper_init()` again.
- Before the first sample or message (right after `dual_ahrs_wrapper_init()`) all six parameters can be changed. After the first `dual_ahrs_wrapper_process()` or `dual_ahrs_wrapper_process_peer_message()` call, **only `smoothing_sec` and `peer_timeout_us` can be changed**; a request that changes any other parameter returns `DAHRS_INTF_E_BUSY` and nothing is changed. Because the six values are always set together, keep the other four values equal to the current ones when changing these two (read them with `dual_ahrs_wrapper_get_configuration()`), and note that passing `NULL` (defaults) also fails with `DAHRS_INTF_E_BUSY` if any of the four differs from the current value. To change the other parameters at run time, call `dual_ahrs_wrapper_init()` again and set them before processing.
- Use `dual_ahrs_wrapper_get_configuration()` to read the current configuration (`dahrs_intf_config_t`).


##### dual_ahrs_wrapper_recenter
```c
int8_t dual_ahrs_wrapper_recenter(void);
```
- Sets the current head direction as the new forward direction (zero point), so that `centered_head` becomes the identity for the current pose.
- It can be called on either earbud; the new neutral is delivered to the other earbud through the messages, so both earbuds stay consistent. It returns `DAHRS_INTF_OK` when accepted.
- The algorithm also recenters automatically when the head remains still, according to `recenter_still_sec`, `recenter_transition_sec` and `recenter_tolerance_rad`.


##### Other Functions
- `dual_ahrs_wrapper_get_status()`: returns `dahrs_intf_status_t`, for example whether the peer is lost (`peer_lost`), counters of used, foreign, outdated and malformed messages, and the current message rates. Useful for debugging.


#### Notes
1. Exactly one earbud is primary: use `is_primary = 1` on one and `0` on the other. Each earbud passes the peer's HMC and both use the same library build.
2. Link loss: once the earbuds have exchanged their first samples, if no peer message is received for `peer_timeout_us`, `dual_ahrs_wrapper_get_status()` reports `peer_lost`, and both earbuds keep returning `DAHRS_INTF_OK` with their own sensor and the last common neutral. The two poses may drift apart slowly while the link is down and converge again when messages return.
3. Handling: while one earbud is touched or adjusted, both poses follow the other earbud. The pose is back within about 1 s after handling ends with typical link delays; recovery may take longer under heavy Bluetooth jitter, and a gesture-based recovery may leave some residual roll.
4. Start-up: `dual_ahrs_wrapper_process()` returns `DAHRS_INTF_NO_POSE` until both earbuds have exchanged their first samples. Keep the renderer at its last pose or neutral in the meantime.
5. Each call to `dual_ahrs_wrapper_process()` with a valid sample returns immediately; it never waits for the peer. Calls on the wrapper must be serialized (one task or a mutex).
6. With no independent head reference, a common rotation of both earbuds cannot be distinguished from head motion.


### Framework Modifications
Modify the following files:
```
app/app/app_main.c
app/app/sensor_chain.c
app/app/sensor_chain.h
app/app/sensor_production_test/production_test_sensorss.c
app/app/sensor_spatial_audio/sensor_spatial_audio.c
sensor_hub/Sconscript
sensor_hub/framework/sensor.c
sensor_hub/framework/sensor_hub.h
```
1. In `app_main.c`:
   - Add the following algorithm wrapper headers:
```c
#include <head_gesture_detector_wrapper.h>
#include <activity_recognition_wrapper.h>
#include <neck_monitor_wrapper.h>
#include <sedentary_reminder_wrapper.h>
#include <step_cadence_wrapper.h>
#include <dahrs_wrapper.h>
```
   - Add the following three static functions to process algorithm output:
```c
static void sensor_send_head_gesture_detector_data(const fifo_item_t *data_element)
{
    static uint8_t logging_every = 100;
    static uint8_t logging_count = 0;
    uint8_t gesture_id;
    int8_t rslt = head_gesture_process(data_element, &gesture_id);
    if (rslt != HEADGESTURE_OK) {
        DEBUG_LOG_ERROR("head gesture process error %d", rslt);
    }
    if (logging_count % logging_every == 0)
    {
        DEBUG_LOG_INFO("app_main.c head gesture id %d", gesture_id);
        logging_count = 0;
    }
    logging_count++;
    /* here send data to APPS */
}

static void sensor_send_activity_recognition_data(const fifo_item_t *data_element)
{
    uint8_t activity_id;
    uint8_t activity_updated;
    int8_t rslt = activity_recognition_process(data_element, &activity_id, &activity_updated);
    if (rslt != PAICE_INTF_OK) {
        DEBUG_LOG_ERROR("activity recognition process error %d", rslt);
    }

    DEBUG_LOG_INFO("app_main.c activity id %d updated %d", activity_id, activity_updated);

    /* here send data to APPS */
}

static void sensor_send_step_counter_data(const fifo_item_t *data_element)
{
    static uint32_t history_step = 0;
    uint32_t step_count = 0;
    step_count = data_element->ts_xyz3_quaternion_temp_int32.step_count;
    if (history_step != step_count) {
        history_step = step_count;
        DEBUG_LOG_ERROR("app_main.c step %d", step_count);
    }
    /* here send data to APPS */
}
```
   - Add data-processing functions for the additional algorithms:
     - `sensor_send_neck_monitor_data` calls `neck_monitor_process(data_element, &pitch)` and reports the estimated pitch.
     - `sensor_send_sedentary_reminder_data` calls `sedentary_reminder_process(data_element, &output)` and handles `output.sedentary_event` and `output.still_ms`.
     - `sensor_send_step_cadence_data` calls `step_cadence_process(data_element, &output, &updated)` to obtain cadence updates.
     - `sensor_send_dahrs_data` calls `dual_ahrs_wrapper_process(data_element, centered_head)`. `centered_head` is a `float[4]` quaternion; it is valid only when the return value is `DAHRS_INTF_OK`, and `DAHRS_INTF_NO_POSE` means no new pose is available:
```c
static void sensor_send_dahrs_data(const fifo_item_t *data_element)
{
    float centered_head[4];
    int8_t rslt = DAHRS_INTF_OK;
    memset(centered_head, 0, sizeof(centered_head));

    rslt = dual_ahrs_wrapper_process(data_element, centered_head);
    if (rslt == DAHRS_INTF_NO_POSE) {
        /* No new pose available */
    }

    if (rslt == DAHRS_INTF_OK) {
        /* consume centered head data */
    }
}
```
   - In the sensor task handler, call the following algorithm processing functions after `sensor_send_spatial_audio_data`:
```c
sensor_send_spatial_audio_data(data_element);
sensor_send_head_gesture_detector_data(data_element);
sensor_send_activity_recognition_data(data_element);
sensor_send_neck_monitor_data(data_element);
sensor_send_sedentary_reminder_data(data_element);
sensor_send_step_cadence_data(data_element);
sensor_send_dahrs_data(data_element);
sensor_send_step_counter_data(data_element);
```

2. In `sensor_chain.c`:
   - Add the following algorithm wrapper headers:
```c
#include <head_gesture_detector_wrapper.h>
#include <activity_recognition_wrapper.h>
#include <neck_monitor_wrapper.h>
#include <sedentary_reminder_wrapper.h>
#include <step_cadence_wrapper.h>
#include <dahrs_wrapper.h>
#ifdef DAHRS_STANDALONE_SIM
#include <dahrs_stub.h>
#endif
```
   - Call `sensor_bmi423()` instead of `sensor_lsm6ds()` to create the sensor instance.
   - Use `BMI423_ODR_IN_HZ_100` instead of `LSM6DS_104HZ`, because the BMI423 does not support 104 Hz.
   - Use `SENSOR_CONFIG_BMI423_INT_PIN_CONTROL` instead of `SENSOR_CONFIG_LSM6DS_INT_PIN_CONTROL`.
   - After configuring the sensor power mode, initialize and configure the head gesture detector and activity recognition algorithms:
```c
/* head gesture detector initialization */
int8_t rslt = head_gesture_init(sensor_id_lsm6ds);
DEBUG_LOG_INFO("Head gesture detector initialization result: %d", rslt);

rslt = activity_recognition_init(sensor_id_lsm6ds);
DEBUG_LOG_INFO("Activity recognition initialization result: %d", rslt);

rslt = neck_monitor_init(sensor_id_lsm6ds);
DEBUG_LOG_INFO("Neck monitor initialization result: %d", rslt);

rslt = sedentary_reminder_init(sensor_id_lsm6ds);
DEBUG_LOG_INFO("Sedentary reminder initialization result: %d", rslt);

rslt = step_cadence_init(sensor_id_lsm6ds);
DEBUG_LOG_INFO("Step cadence initialization result: %d", rslt);

/* Dual AHRS initialization */
#ifdef DAHRS_STANDALONE_SIM
struct bmi423_hmc_output peer_mount = {0, 0, 0, 1};
rslt = dual_ahrs_wrapper_init(sensor_id_lsm6ds, 1, &peer_mount, send_dahrs_message_stub, NULL);
DEBUG_LOG_INFO("Dual AHRS initialization result: %d", rslt);
#else
rslt = dual_ahrs_wrapper_init(sensor_id_lsm6ds, 1, &peer_mount, real_send_func, NULL);
#endif

rslt = head_gesture_set_params(NULL); /* Set default params */
DEBUG_LOG_INFO("Head gesture detector set default params result: %d", rslt);

rslt = activity_recognition_set_params(NULL);
DEBUG_LOG_INFO("Activity recognition set default params result: %d", rslt);

rslt = neck_monitor_set_params(NULL);
DEBUG_LOG_INFO("Neck monitor set default params result: %d", rslt);

rslt = sedentary_reminder_set_params(NULL);
DEBUG_LOG_INFO("Sedentary reminder set default params result: %d", rslt);

rslt = step_cadence_set_params(NULL);
DEBUG_LOG_INFO("Step cadence set default params result: %d", rslt);
```

3. In `sensor_chain.h`:
   - Replace the `lsm6ds.h` include with `bmi423_driver.h`:
```c
#include "bmi423_driver.h"
```

4. In `app/app/sensor_production_test/production_test_sensorss.c`:
   - Replace the `lsm6ds.h` include with `bmi423_driver.h`:
```c
#include "bmi423_driver.h"
```
   - Replace the driver entry point `sensor_lsm6ds()` with `sensor_bmi423()`.

5. In `app/app/sensor_spatial_audio/sensor_spatial_audio.c`:
   - Replace `SENSOR_CONFIG_LSM6DS_ACCEL_G` with `SENSOR_CONFIG_BMI423_ACCEL_G`.
   - Add the following helper function to convert Q24 fixed-point values to floating-point values:
```c
static float q24_to_float(int32_t val)
{
    return (float)val / (1 << 24);
}
```
   - Replace all `fifo_data->ts_xyz2_int16_temp` accesses with `fifo_data->ts_xyz3_quaternion_temp_int32` and update the field accesses accordingly. For example, use `x[0]` for gyroscope data, `x[1]` for accelerometer data, and update accesses to `temp` and `ts`.
   - After calling `FusionAhrsGetQuaternion`, replace the quaternion components with the hardware-reported values from the FIFO data:
```c
quaternion.element.w = q24_to_float(fifo_data->ts_xyz3_quaternion_temp_int32.quant_w);
quaternion.element.x = q24_to_float(fifo_data->ts_xyz3_quaternion_temp_int32.quant_x);
quaternion.element.y = q24_to_float(fifo_data->ts_xyz3_quaternion_temp_int32.quant_y);
quaternion.element.z = q24_to_float(fifo_data->ts_xyz3_quaternion_temp_int32.quant_z);
```

6. In `sensor_hub/Sconscript`:
   - Add the `bosch_common` and algorithm include paths:
```python
env.AppendUnique(CPPPATH=['#/sensor_hub/algorithms/bosch_common'])
env.AppendUnique(CPPPATH = ['#/sensor_hub/framework',
                            '#/sensor_hub/drivers',
                            '#/sensor_hub/algorithms/Fusion',
                            '#/sensor_hub/algorithms/head_gesture',
                            '#/sensor_hub/algorithms/activity_recognition',
                            '#/sensor_hub/algorithms/neck_monitor',
                            '#/sensor_hub/algorithms/step_cadence',
                            '#/sensor_hub/algorithms/sedentary_reminder',
                            '#/sensor_hub/algorithms/dual_ahrs'
                            ])
```
   - Link the prebuilt algorithm static libraries:
```python
env.Append(LIBS=[env.File('#/sensor_hub/algorithms/libbst_algo.a'),
                 env.File('#/sensor_hub/algorithms/libdual_ahrs.a')])
```
   - Dual AHRS: `DAHRS_STANDALONE_SIM` is only for standalone simulation, where `dahrs_stub` replaces the peer-message transport. **Do not** add this macro when using Dual AHRS for real; remove the following line from `Sconscript` and provide a real send function to `dual_ahrs_wrapper_init()`:
```python
env.AppendUnique(CPPDEFINES=['DAHRS_STANDALONE_SIM'])
```

7. In `sensor_hub/framework/sensor.c`:
   - Increase the `SENSCTRL` task stack size to `1024`:
```c
#ifndef SENSOR_CTRL_TASK_STACK_SIZE
#define SENSOR_CTRL_TASK_STACK_SIZE (1024)
#endif


void sensor_init(void)
{
    /* Create high priority sensor hub task for bus updates and sensor data processing */
    static StackType_t sensor_data_task_stack[SENSOR_DATA_TASK_STACK_SIZE];
    static StaticTask_t sensor_data_task_tcb;
    sensor_data_task = xTaskCreateStatic(sensor_data_task_handler, "SENSDATA", SENSOR_DATA_TASK_STACK_SIZE,
                                        NULL, 3, sensor_data_task_stack, &sensor_data_task_tcb);

    /* Create low priority sensor hub task for sensor state transitions */
    static StackType_t sensor_control_task_stack[SENSOR_CTRL_TASK_STACK_SIZE];
    static StaticTask_t sensor_control_task_tcb;
    sensor_control_queue = xQueueCreate(8, sizeof(sensor_msg_t *));
    sensor_control_task = xTaskCreateStatic(sensor_control_task_handler, "SENSCTRL", SENSOR_CTRL_TASK_STACK_SIZE,
                                           NULL, 2,
                                           sensor_control_task_stack, &sensor_control_task_tcb);
}
```
   Otherwise, the tasks may not work correctly.

8. In `sensor_hub/framework/sensor_hub.h`:
   - Add the `ts_xyz3_quaternion_temp_int32` structure and its FIFO type macro, `SENSOR_FIFO_TYPE_TS_XYZx3_QUATERNION_INT32_TEMP`. The `ts_xyz2_temp_int32` structure and `SENSOR_FIFO_TYPE_TS_XYZx2_TEMP_INT32` macro define the payload type used in FIFO mode:
```c
struct { sensor_time_t ts; int32_t x[3],y[3],z[3]; int32_t quant_w,quant_x,quant_y,quant_z; int16_t temp; uint32_t step_count; bool ho_valid; sensor_time_t ho_ts;} ts_xyz3_quaternion_temp_int32; /*!< timestamp, quaternion x,y,z,w */
```
```c
#define SENSOR_FIFO_TYPE_TS_XYZx3_QUATERNION_INT32_TEMP SENSOR_FIFO_TYPE(0x84, ts_xyz3_quaternion_temp_int32)
```
   The resulting `fifo_item_t` union looks like this:
```c
typedef union
{
    struct { int16_t x,y,z; } xyz_int16;
    struct { int16_t x[2],y[2],z[2]; } xyz2_int16;
    struct { int16_t x[2],y[2],z[2]; int16_t temp; } xyz2_int16_temp;
    struct { sensor_time_t ts; int16_t x,y,z; } ts_xyz_int16;
    struct { sensor_time_t ts; int16_t x[2],y[2],z[2]; } ts_xyz2_int16;
    struct { sensor_time_t ts; int16_t x[2],y[2],z[2]; int16_t temp; } ts_xyz2_int16_temp;
    struct { sensor_time_t ts; int32_t x[3],y[3],z[3]; int32_t quant_w,quant_x,quant_y,quant_z; int16_t temp; uint32_t step_count; bool ho_valid; sensor_time_t ho_ts;} ts_xyz3_quaternion_temp_int32;
    struct { sensor_time_t ts; int32_t x[2], y[2], z[2]; int16_t temp; bool last_frame; } ts_xyz2_temp_int32;
    uint8_t custom[1];
} fifo_item_t;
```

   Define the FIFO-mode type as follows:
```c
#define SENSOR_FIFO_TYPE_TS_XYZx2_TEMP_INT32 SENSOR_FIFO_TYPE(0x85, ts_xyz2_temp_int32)
```
