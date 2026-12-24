/**
 * @file        sedentary_reminder_interface.h
 */

#ifndef SEDENTARY_REMINDER_INTERFACE_H_
#define SEDENTARY_REMINDER_INTERFACE_H_

#ifdef __cplusplus
extern "C"
{
#endif

/**********************************************************************************/
/* header includes */
/**********************************************************************************/
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**********************************************************************************/
/* macro definitions */
/**********************************************************************************/
/* Error codes */
#define SEDENTARY_REMINDER_INTF_OK                           INT8_C(0)
#define SEDENTARY_REMINDER_INTF_E_NULL_PTR                   INT8_C(-1)
#define SEDENTARY_REMINDER_INTF_E_INVALID_CONFIG             INT8_C(-2)
#define SEDENTARY_REMINDER_INTF_E_INVALID_INPUT              INT8_C(-3)
#define SEDENTARY_REMINDER_INTF_E_INSUFFICIENT_INSTANCE_SIZE INT8_C(-4)
#define SEDENTARY_REMINDER_INTF_E_INSUFFICIENT_LICENSE       INT8_C(-5)

/*! @brief Bus read/write callback used for the software lock handshake with the sensor */
typedef int8_t (*sedentary_reminder_intf_bus_comm)(uint8_t reg, uint8_t *data, uint8_t len);

/*! Size in bytes of the instance memory (sedentary_reminder_intf_inst_t.mem), 4 byte aligned.
 *  Covers 32 bit targets (432 bytes on ARM Cortex-M) and 64 bit hosts (464 bytes) */
#define SEDENTARY_REMINDER_INTF_INSTANCE_SIZE UINT32_C(512)

/**********************************************************************************/
/* type definitions */
/**********************************************************************************/
/*! @brief Instance memory, allocated by the caller with sedentary_reminder_intf_get_instance_size() bytes, 4 byte aligned */
typedef struct
{
    uint8_t *mem;
} sedentary_reminder_intf_inst_t;

typedef struct
{
    uint8_t major;
    uint8_t minor;
    uint8_t major_bugfix;
} sedentary_reminder_intf_version_t;

/*! @brief One sample at 50Hz; all acceleration, angular rate and HMC components must be finite */
typedef struct
{
    float    accel_g[3];   /**< accelerometer (x, y, z) in g, sensor frame */
    float    gyro_dps[3];  /**< gyroscope (x, y, z) in dps, sensor frame */
    float    hmc[4];       /**< head-mounting-correction quaternion (x, y, z, w) */
    uint32_t timestamp_ms; /**< time of the sample in ms, wraps after 49 days */
} sedentary_reminder_intf_input_t;

/*! @brief Result of one sedentary_reminder_intf_do_step() call */
typedef struct
{
    bool     sedentary_event;    /**< true for one call when the sedentary event must be reported */
    bool     sedentary;          /**< event reported; cleared by confirmed activity or reclined posture */
    bool     activity_confirmed; /**< walking, running or sustained motion is confirmed */
    bool     gesture_suppressed; /**< the gate suppresses the step counter output (head gesture) */
    uint32_t still_ms;           /**< time since the timer started or was reset; 0 while reclined */
} sedentary_reminder_intf_output_t;

/*! @brief Parameters the customer may change; the others keep their defaults. All float values must be finite.
 *         Per-axis arrays are indexed by the dominant head-frame axis: [0] x (nodding), [1] y (tilting), [2] z (shaking). */
typedef struct
{
    uint32_t sedentary_timeout_ms; /**< upright time without activity; > 0, default 60000; reclining resets it */
    float    bias_alpha;           /**< EMA coefficient of the gyroscope offset tracking (high-pass), 0..1 */
    float    accel_dc_alpha;       /**< EMA coefficient of the acceleration DC tracking (posture, motion), 0..1 */
    float    zc_hysteresis_dps;
    float    mean_min_dps[3]; /**< minimum mean angular rate for a gesture per dominant axis in dps, >= 0 */
    float    freq_min_hz[3];  /**< lower edge of the gesture frequency band per dominant axis in Hz, >= 0 */
    float    freq_max_hz;
    uint32_t suppress_hold_ms; /**< suppression duration in ms, 0..INT32_MAX */
    float    motion_min_dps;
    float    motion_min_accel_g;
    uint32_t motion_gap_tolerance_ms;
    uint32_t sustained_motion_ms; /**< 0 disables the sustained motion override */
    float    sustained_freq_max_hz;
    float    posture_upright_enter_g; /**< must be >= posture_upright_exit_g */
    float    posture_upright_exit_g;
    uint32_t posture_debounce_ms;
    uint32_t activity_confirm_ms;
    uint32_t activity_confirm_steps;
    uint32_t activity_gap_tolerance_ms;
    uint16_t envelope_up_thres;   /**< step counter upper envelope threshold (Q11 LSB, 0..INT16_MAX) */
    uint16_t envelope_down_thres; /**< step counter lower envelope threshold (Q11 LSB, 0..INT16_MAX) */
    uint16_t step_buffer_size;    /**< step counter step buffer size (4-bit, <= 15) */
} sedentary_reminder_intf_config_t;

/**********************************************************************************/
/* (extern) variable declarations */
/**********************************************************************************/

/**********************************************************************************/
/* function prototype declarations */
/**********************************************************************************/
/*!
 * @brief Function that provides the size of the internal instance in bytes, includes the step counter state.
 *        To be used for allocating memory for sedentary_reminder_intf_inst_t.mem (4 byte aligned)
 *
 * @return Size of the internal instance in bytes
 */
size_t sedentary_reminder_intf_get_instance_size(void);

/*!
 * @brief Function to get the version of the module
 *
 * @param[out] version : Reference to the structure receiving the version information
 *
 * @return SEDENTARY_REMINDER_INTF_OK on success,
 *         SEDENTARY_REMINDER_INTF_E_NULL_PTR if an input null pointer is detected
 */
int8_t sedentary_reminder_intf_get_version(sedentary_reminder_intf_version_t *version);

/*!
 * @brief Clears both algorithms, loads the default configuration and starts the timer with the first sample
 *
 * @param[in,out] instance : Reference to the structure containing the instance
 *
 * @return SEDENTARY_REMINDER_INTF_OK on success,
 *         SEDENTARY_REMINDER_INTF_E_NULL_PTR if an input null pointer is detected
 */
int8_t sedentary_reminder_intf_init(const sedentary_reminder_intf_inst_t *instance);

/*!
 * @brief Runs the step counter and the sedentary reminder algorithm for one sample and dispatches the outputs.
 *        The event is reported once; confirmed activity or reclined posture rearms it.
 *        The timer stays at zero while reclined and restarts when upright posture is confirmed.
 *        A non-finite sample is rejected without changing the instance or output.
 *
 * @param[in,out] instance : Reference to the structure containing the instance
 * @param[in]     input    : Sensor sample at 50Hz
 * @param[out]    output   : Sedentary state of this sample
 *
 * @return SEDENTARY_REMINDER_INTF_OK on success,
 *         SEDENTARY_REMINDER_INTF_E_NULL_PTR if an input null pointer is detected,
 *         SEDENTARY_REMINDER_INTF_E_INVALID_INPUT if a sensor or HMC component is not finite,
 *         SEDENTARY_REMINDER_INTF_E_INSUFFICIENT_LICENSE if the handshake with the sensor failed
 */
int8_t sedentary_reminder_intf_do_step(const sedentary_reminder_intf_inst_t  *instance,
                                       const sedentary_reminder_intf_input_t *input,
                                       sedentary_reminder_intf_output_t      *output);

/*!
 * @brief Connection with the sensor. sedentary_reminder_intf_do_step() returns
 *        SEDENTARY_REMINDER_INTF_E_INSUFFICIENT_LICENSE until this call succeeded.
 *
 * @param[in] instance  : Reference to the structure containing the instance
 * @param[in] bus_write : Function pointer for the bus write operation
 * @param[in] bus_read  : Function pointer for the bus read operation
 *
 * @return SEDENTARY_REMINDER_INTF_OK on success,
 *         SEDENTARY_REMINDER_INTF_E_NULL_PTR if any pointer is NULL,
 *         SEDENTARY_REMINDER_INTF_E_INSUFFICIENT_LICENSE if the handshake failed
 */
int8_t sedentary_reminder_intf_set_connection(const sedentary_reminder_intf_inst_t *instance,
                                              sedentary_reminder_intf_bus_comm      bus_write,
                                              sedentary_reminder_intf_bus_comm      bus_read);

/*!
 * @brief Function to get the current configuration of the module
 *
 * @param[in]  instance : Reference to the structure containing the instance
 * @param[out] config   : Reference to the structure receiving the configuration
 *
 * @return SEDENTARY_REMINDER_INTF_OK on success,
 *         SEDENTARY_REMINDER_INTF_E_NULL_PTR if an input null pointer is detected
 */
int8_t sedentary_reminder_intf_get_config_struct(const sedentary_reminder_intf_inst_t *instance,
                                                 sedentary_reminder_intf_config_t     *config);

/*!
 * @brief Function to set the configuration of the module. The configuration is validated as a whole and
 *        rejected without any change if a value is out of range.
 *
 * @param[in,out] instance : Reference to the structure containing the instance
 * @param[in]     config   : Reference to the structure containing the configuration
 *
 * @return SEDENTARY_REMINDER_INTF_OK on success,
 *         SEDENTARY_REMINDER_INTF_E_NULL_PTR if an input null pointer is detected,
 *         SEDENTARY_REMINDER_INTF_E_INVALID_CONFIG if a value is out of range
 */
int8_t sedentary_reminder_intf_set_config_struct(const sedentary_reminder_intf_inst_t   *instance,
                                                 const sedentary_reminder_intf_config_t *config);

/**********************************************************************************/
/* inline function definitions */
/**********************************************************************************/

#ifdef __cplusplus
}
#endif

#endif  //_SEDENTARY_REMINDER_INTERFACE_H_

/** @}*/
