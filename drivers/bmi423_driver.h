/*******************************************************************************
 * Copyright (c) 2026, Bosch Sensortec GmbH
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *     1. Redistributions of source code must retain the above copyright
 *      notice, this list of conditions and the following disclaimer.
 *     2. Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the distribution.
 *     3. Neither the name of Bosch Sensortec GmbH nor the
 *       names of its contributors may be used to endorse or promote products
 *       derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *******************************************************************************/
/**
 * @cond COPYRIGHT
 * @copyright Copyright (c) 2022-2025 Qualcomm Technologies International, Ltd. \n
 *      All Rights Reserved. \n
 *      Confidential and Proprietary - Qualcomm Technologies International, Ltd.
 * @endcond
*/

/**
 * @headerfile bmi423_driver.h
*/

#ifndef SENSOR_BMI423_DRIVER_H
#define SENSOR_BMI423_DRIVER_H

/* BSP */
#include <hw/sensor.h>

/* Framework */
#include <sensor_hub.h>
#include "bmi423_api/bmi423_fifo.h"
#include "bmi423_api/bmi423_head_motion_reg.h"
#include "bmi423_config.h"

typedef struct __attribute__((packed)) bmi423_head_orientation_data {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t w;
} bmi423_head_orientation_data_t;

typedef struct cache_non_fifo_data
{
    bmi423_head_orientation_data_t orientation_data;
    int32_t gyro_calibrator_offset[3];
    uint32_t step_count;
    sensor_time_t ho_ts;
    bool ho_valid;
} cache_non_fifo_data_t;

typedef enum bmi423_sensor_type
{
    BMI423_ACCEL = 0x1,
    BMI423_GYRO = 0x2
} bmi423_sensor_type_t;

void sensor_bmi423_get_cache_data(sensor_id_t sensor_id, cache_non_fifo_data_t *cache_data);
bool sensor_bmi423_is_fifo_mode(sensor_id_t sensor_id);

sensor_id_t sensor_bmi423(void);

#if BMI423_ENABLE_HEAD_ORIENTATION
void sensor_bmi423_set_hmc_params(sensor_id_t sensor_id, struct bmi423_hmc_output *hmc_data);

void sensor_bmi423_get_hmc_params(sensor_id_t sensor_id, struct bmi423_hmc_output *hmc_data);
#endif

#define BMI423_LOG_ERROR(format, ...) DEBUG_LOG_ERROR("[BOSCH][ERR][%s:%d]"format, __func__, __LINE__,  ##__VA_ARGS__)
#define BMI423_LOG_WARN(format, ...) DEBUG_LOG_WARN("[BOSCH][WARN][%s:%d]"format, __func__, __LINE__,  ##__VA_ARGS__)
#define BMI423_LOG_INFO(format, ...) DEBUG_LOG_INFO("[BOSCH][INFO][%s:%d]"format, __func__, __LINE__,  ##__VA_ARGS__)
#define BMI423_LOG_DEBUG(format, ...) DEBUG_LOG_DEBUG("[BOSCH][DEBUG][%s:%d]"format, __func__, __LINE__,  ##__VA_ARGS__)
#define BMI423_LOG_VERBOSE(format, ...) DEBUG_LOG_VERBOSE("[BOSCH][VERBOSE][%s:%d]"format, __func__, __LINE__,  ##__VA_ARGS__)

#define BMI423_RETURN_ON_FAIL_BOOL(ret, prompt) \
    do { \
        if (ret != BMI423_OK) { \
            BMI423_LOG_ERROR(prompt "rslt %d", ret); \
            return FALSE; \
        } \
    } while(0)

#define BST_GET_VAL_BITBLOCK(val, start, end) (((val)>>(start)) & ((1<<(end - start + 1))-1))
#define BST_GET_VAL_BIT(val, bit) (((val) >> (bit)) & 0x01)
#define BST_SET_VAL_BIT(val, bit)      (val | (1 << bit))

#define BMI423_ACCEL_SCALE_VALUE(range) (range * 2 * 9.80665f / (1 << 24))

#define BMI423_GYRO_RANGE                     (4000)
#define BMI423_SIGNIFICANT_BITS_GYRO          (24)
#define TO_MDPS(dps) ((dps) * 1000)

#define BMI423_GYRO_CALIBRATOR_OFFSET_RANGE   (4000)
#define BMI423_GYRO_CALIBRATOR_OFFSET_SIGNIFICANT_BITS (29)

#define BMI423_ACC_RANGE                      (8)
#define BMI423_SIGNIFICANT_BITS_ACC           (24)

#define BMI423_I2C_SPEED_KHZ (1000)

#define SENSOR_BMI423_MOTION    (SENSOR_DRIVER_MESSAGE_BASE + 0x10)
#define SENSOR_BMI423_TAP       (SENSOR_DRIVER_MESSAGE_BASE + 0x100)
#define SENSOR_BMI423_HMC_CALIB (SENSOR_DRIVER_MESSAGE_BASE + 0x20)

typedef enum
{
    BMI423_HMC_CALIB_EVT_DO_NOD = 2,   /*!< Static part done, user must nod */
} bmi423_hmc_calib_event_t;

typedef struct
{
    uint8_t event;                     /*!< bmi423_hmc_calib_event_t */
} sensor_bmi423_hmc_calib_t;

typedef struct 
{
    unsigned trigger_motion:2;         /*!< Set to 1 motion detection trigger 2 no motion trigger*/
} sensor_bmi423_motion_t;

typedef struct
{
    unsigned trigger_tap:2;
} sensor_bmi423_tap_t;

#define BMI423_TRIGGER_ANY_MOTION_EVENT     (1)
#define BMI423_TRIGGER_NO_MOTION_EVENT      (2)

#define BMI423_TRIGGER_SINGLE_TAP_EVENT     (1)
#define BMI423_TRIGGER_DOUBLE_TAP_EVENT     (2)
#define BMI423_TRIGGER_TRIPLE_TAP_EVENT     (3)

typedef enum {
    BMI423_NO_MOTION_FEATURE = 0x0,
    BMI423_ANY_MOTION_FEATURE,
    BMI423_HEAD_ORIENTATION_FEATURE,
    BMI423_STEP_COUNTER_FEATURE,
    BMI423_TAP_FEATURE
} bmi423_feature_type_t;

typedef enum {
    BMI423_HEAD_ORIENTATION_AUTOMATE_CALIBRATION = 0x0,
    BMI423_HEAD_ORIENTATION_SEMI_AUTOMATE_CALIBRATION,
    BMI423_HEAD_ORIENTATION_MANUAL_CALIBRATION
} bmi423_head_orientation_calibration_mode_t;

typedef struct __attribute__((packed)) bmi423_semi_cali_vector{
    int32_t x_0;
    int32_t x_1;
    int32_t x_2;
} bmi423_semi_cali_vector_t;

typedef struct __attribute__((packed)) bmi423_manual_cali_vector {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t w;
} bmi423_manual_cali_vector_t;
/**
 * @brief Enumeration for bmi423 key configuration 
 */
enum
{
    SENSOR_CONFIG_BMI423_INTERVAL = SENSOR_CONFIG_DRIVER,    
    SENSOR_CONFIG_BMI423_ACCEL_G,
    SENSOR_CONFIG_BMI423_MOTION_DETECT_MODE,                // 0 - disabled, 1 - enable
    SENSOR_CONFIG_BMI423_NO_MOTION_MODE,                    // 0 - disabled, 1 - enable
    SENSOR_CONFIG_BMI423_INT_PIN_CONTROL,
    SENSOR_CONFIG_BMI423_LEVEL_TRIGGERED_INT,  // 1 - use level triggered gpio int, 0- use normal int
    SENSOR_CONFIG_BMI423_DATA_BULK_MODE,
    SENSOR_BMI423_ACCEL_POWER_MODE = SENSOR_STATUS,
    SENSOR_BMI423_GYRO_POWER_MODE,
#if BMI423_ENABLE_HEAD_ORIENTATION
    SENSOR_BMI423_ENABLE_DISABLE_HEAD_ORIENTATION,
    SENSOR_BMI423_HEAD_ORIENTATION_CALIBRATE,
#endif
#if BMI423_ENABLE_STEP_COUNTER
    SENSOR_BMI423_STEP_COUNTER_ENABLE,
#endif
#if BMI423_ENABLE_TAP
    SENSOR_BMI423_TAP_ENABLE,
#endif
    SENSOR_BMI423_ENABLE_DISABLE_GYRO,
    SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_WRITE,
    SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_READ,
    SENSOR_CONFIG_BMI423_ALGO_GET_SENSOR_VALUE,
    SENSOR_CONFIG_BMI423_DUMP_REGISTER,
};

#define BMI423_MAX_ELEMENTS_TO_READ             (BMI423_EXPECTED_FIFO_FRAMES + BMI423_FIFO_REDUNDANT_FRAMES)
/* 32-byte elements must fit the 832 pmalloc pool; the 1208 pool is taken by the raw buffer */
#define BMI423_SENSOR_CONFIG_FIFO_MAX_ELEMENTS  (25)
struct algo_transfer_data{
    uint8_t len;
    uint8_t reg_addr;
    uint8_t buf[2];
} __attribute__((packed));


#define BMI423_ODR_IN_HZ_OFF                 (0)
#define BMI423_ODR_IN_HZ_25                  (25)
#define BMI423_ODR_IN_HZ_50                  (50)
#define BMI423_ODR_IN_HZ_100                 (100)
#define BMI423_ODR_IN_HZ_200                 (200)
#define BMI423_ODR_IN_HZ_400                 (400)

#define RAM_PATCH_VERSION_REGISTER           (0x01)
#if 0
#define RAM_PATCH_VERSION_H                  (0x28)
#define RAM_PATCH_VERSION_L                  (0x03)
#endif
/* tap / fifo ram patch */ 
#define RAM_PATCH_VERSION_L                  (0x00)
#if BMI423_ENABLE_FIFO
#define RAM_PATCH_VERSION_H                  (0x38) /* FIFO ram patch version */
#else
#define RAM_PATCH_VERSION_H                  (0x3c) /* TAP ram patch version*/
#endif

/* Flag value indicating HMC calibration has failed */
#define BMI423_CALIB_FAILED                 UINT8_C(1)

/* Flag value indicating HMC calibration has started */
#define BMI423_CALIB_STARTED                UINT8_C(1)

#define BMI423_FIFO_HEADER_LEN      (1)
#define BMI423_FIFO_SENSOR_TIME_LEN (3)
#define BMI423_FRAME_LENGTH_WITHOUT_GYRO (BMI423_FIFO_HEADER_LEN + BMI423_FIFO_SENSOR_TIME_LEN + BMI423_FIFO_ACCEL_LEN) /*1byte header + 3bytes sensor time + 10bytes accel */
#define BMI423_FRAME_LENGTH (BMI423_FIFO_HEADER_LEN + BMI423_FIFO_SENSOR_TIME_LEN + BMI423_FIFO_ACCEL_LEN + BMI423_FIFO_GYRO_LEN) /*1byte header + 3bytes sensor time + 10bytes accel + 10bytes gyro */

#endif /* SENSOR_BMI423_DRIVER_H */
