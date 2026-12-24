/**
* Copyright (c) 2026 Bosch Sensortec GmbH. All rights reserved.
*
* BSD-3-Clause
*
* Redistribution and use in source and binary forms, with or without
* modification, are permitted provided that the following conditions are met:
*
* 1. Redistributions of source code must retain the above copyright
*    notice, this list of conditions and the following disclaimer.
*
* 2. Redistributions in binary form must reproduce the above copyright
*    notice, this list of conditions and the following disclaimer in the
*    documentation and/or other materials provided with the distribution.
*
* 3. Neither the name of the copyright holder nor the names of its
*    contributors may be used to endorse or promote products derived from
*    this software without specific prior written permission.
*
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
* "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
* LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
* FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
* COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
* INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
* (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
* SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
* HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
* STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
* IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
* POSSIBILITY OF SUCH DAMAGE.
*
*/

/**
* @file       bmi423_fifo.h
* @date       2026-10-30
* @version    V2.9.0
*
*/

#ifndef _BMI423_FIFO_H
#define _BMI423_FIFO_H

/*! CPP guard */
#ifdef __cplusplus
extern "C" {
#endif

/****************************** HEADER FILES **********************************/

#ifdef __KERNEL__
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/math64.h>
#else
#include <stdint.h>
#include <stddef.h>
#endif
#ifdef __KERNEL__
#ifndef UINT16_MAX
#define UINT16_MAX  65535U
#endif
#ifndef UINT32_MAX
#define UINT32_MAX  4294967295U
#endif
#endif

#include "bmi423_defs.h"
#include "bmi423_common.h"
#include "bmi423_reg.h"

/**************************** MACRO DEFINITIONS *******************************/

/* Macro to define the error code of division by zero */
#define BMI423_E_DIV_BY_ZERO                                 INT8_C(-23)

/* Legacy enable code */
#define BMI423_LEGACY_ENABLE                                 UINT8_C(1)
#define BMI423_LEGACY_DISABLE                                UINT8_C(0)

/* ODR scale factor: 1000 (Hz to milli-Hz) */
#define BMI423_ODR_SCALE_FACTOR                              UINT16_C(1000)

/*! Payload length of Header data */
#define BMI423_FIFO_HEAD_LEN                                 UINT8_C(2)

/*! Non-legacy accelerometer payload length, in bytes */
#define BMI423_FIFO_ACCEL_LEN                                UINT8_C(10)

/*! Legacy accelerometer payload length, in bytes */
#define BMI423_FIFO_ACCEL_LEG_LEN                            UINT8_C(6)

/*! Non-legacy gyroscope payload length, in bytes */
#define BMI423_FIFO_GYRO_LEN                                 UINT8_C(10)

/*! Legacy gyroscope payload length, in bytes */
#define BMI423_FIFO_GYRO_LEG_LEN                             UINT8_C(6)

/*! Payload length of Temp data */
#define BMI423_FIFO_TEMP_LEN                                 UINT8_C(2)

/*! Payload length of Sensor Time Header data */
#define BMI423_FIFO_SENS_TIME_HEAD_LEN                       UINT8_C(2)

/*! Payload length of Sensor Time data */
#define BMI423_FIFO_SENS_TIME_LEN                            UINT8_C(2)

/*! Maximum payload length of fifo frame for non-legacy data */
#define BMI423_FIFO_MAX_FRAME_LEN                            UINT8_C(BMI423_FIFO_HEAD_LEN + BMI423_FIFO_ACCEL_LEN + \
                                                                     BMI423_FIFO_GYRO_LEN + BMI423_FIFO_TEMP_LEN + \
                                                                     BMI423_FIFO_SENS_TIME_HEAD_LEN + \
                                                                     BMI423_FIFO_SENS_TIME_LEN)

/*! Maximum payload length of fifo frame for legacy data */
#define BMI423_FIFO_MAX_FRAME_LEG_LEN                        UINT8_C(BMI423_FIFO_HEAD_LEN + BMI423_FIFO_ACCEL_LEG_LEN + \
                                                                     BMI423_FIFO_GYRO_LEG_LEN + BMI423_FIFO_TEMP_LEN + \
                                                                     BMI423_FIFO_SENS_TIME_HEAD_LEN + \
                                                                     BMI423_FIFO_SENS_TIME_LEN)

/*! Mask and position macros for Accel update status in FIFO header */
#define BMI423_FIFO_HEADER_ACC_UPD_MSK                       UINT16_C(0x0001)
#define BMI423_FIFO_HEADER_ACC_UPD_POS                       UINT16_C(0x00)

/*! Mask and position macros for Gyro update status in FIFO header */
#define BMI423_FIFO_HEADER_GYR_UPD_MSK                       UINT16_C(0x0002)
#define BMI423_FIFO_HEADER_GYR_UPD_POS                       UINT16_C(0x01)

/*! Mask and position macros for Temperature update status in FIFO header */
#define BMI423_FIFO_HEADER_TEMP_UPD_MSK                      UINT16_C(0x0004)
#define BMI423_FIFO_HEADER_TEMP_UPD_POS                      UINT16_C(0x02)

/*! Mask and position macros for Auxiliary update status in FIFO header */
#define BMI423_FIFO_HEADER_AUX_UPD_MSK                       UINT16_C(0x0008)
#define BMI423_FIFO_HEADER_AUX_UPD_POS                       UINT16_C(0x03)

/*! Mask and position macros for Time-only status in FIFO header */
#define BMI423_FIFO_HEADER_TIME_ONLY_MSK                     UINT16_C(0x0010)
#define BMI423_FIFO_HEADER_TIME_ONLY_POS                     UINT16_C(0x04)

/*! Mask and position macros for Sensor Time update status in FIFO header */
#define BMI423_FIFO_HEADER_SENS_TIME_MSK                     UINT16_C(0xFF00)
#define BMI423_FIFO_HEADER_SENS_TIME_POS                     UINT16_C(0x08)

/*! Mask and position macros for FIFO header frame */
#define BMI423_FIFO_HEADER_FRAME_MSK                         UINT16_C(0x00FF)
#define BMI423_FIFO_HEADER_FRAME_POS                         UINT16_C(0x00)

/*! Maximum size of FIFO buffer */
#define BMI423_FIFO_MAX_BUFFER_SIZE                          UINT16_C(4096)

/*
* The sensor's dedicated time-stamp frame only appears in the FIFO once it has been "over-read",
* i.e. once the host keeps reading past the existing frames while the sensor keeps writing new ones.
* If the host reads data slower than the sensor fills the FIFO, extra bytes must be read (on top of
* the normal data) to reach this over-read point and get the time-stamp.
* This macro defines how many extra bytes to allocate for that purpose, sized for the
* worst case: the highest supported ODR (1600 Hz for bulk read) over the supported bus speed, I2C at 400 kHz.
* If you use a different ODR or bus speed, this value may need to be recalculated.
*/
#define BMI423_FIFO_ADD_BUFFER_SIZE                          UINT16_C(30000)

/*!
* Note: The time to read one byte over I2C/SPI
*       is based on the supported I2C/SPI frequency of 4kHz/4MHz
*       If user is using a different supported frequency,
*       the time to read one byte over I2C/SPI should be calculated accordingly.
*/

/* Time to read one byte over I2C in nanoseconds */
#define BMI423_FIFO_READ_BYTE_TIME_4KHZ_NS                   UINT32_C(22800)

/* Time to read one byte over SPI in nanoseconds */
#define BMI423_FIFO_READ_BYTE_TIME_4MHZ_NS                   UINT32_C(2280)

/* Time to process one FIFO frame in nanoseconds */

/*
* Note:  This time value is arrived by measuring the time taken to parse and print one FIFO frame,
*        the value is averaged over multiple iterations.
*/

/* Time to process one frame when both accel and gyro is enabled */
#define BMI423_FIFO_TIME_TO_PROCESS_ONE_FRAME_ACC_GYR_NS     UINT32_C(870000)

/* Time to process one frame when either accel or gyro is enabled */
#define BMI423_FIFO_TIME_TO_PROCESS_ONE_FRAME_ACC_OR_GYR_NS  UINT32_C(620000)

/* Scaled FIFO ODR values by 1000 for fixed point calculation */
#define BMI423_FIFO_SCALE_ODR_0P78                           UINT32_C(780)
#define BMI423_FIFO_SCALE_ODR_1P56                           UINT32_C(1560)
#define BMI423_FIFO_SCALE_ODR_3P125                          UINT32_C(3125)
#define BMI423_FIFO_SCALE_ODR_6P25                           UINT32_C(6250)
#define BMI423_FIFO_SCALE_ODR_12P5                           UINT32_C(12500)
#define BMI423_FIFO_SCALE_ODR_25                             UINT32_C(25000)
#define BMI423_FIFO_SCALE_ODR_50                             UINT32_C(50000)
#define BMI423_FIFO_SCALE_ODR_100                            UINT32_C(100000)
#define BMI423_FIFO_SCALE_ODR_200                            UINT32_C(200000)
#define BMI423_FIFO_SCALE_ODR_400                            UINT32_C(400000)
#define BMI423_FIFO_SCALE_ODR_800                            UINT32_C(800000)
#define BMI423_FIFO_SCALE_ODR_1K6                            UINT32_C(1600000)
#define BMI423_FIFO_SCALE_ODR_3K2                            UINT32_C(3200000)
#define BMI423_FIFO_SCALE_ODR_6K4                            UINT32_C(6400000)

/*For Lower ODR Offset is required to attain dedicated sensor time frames */
#define BMI423_FIFO_ADD_FRAME_OFFSET                         UINT8_C(2)

/* Number of nanoseconds per second */
#define BMI423_NSEC_PER_SEC                                  UINT32_C(1000000000)

/* Number of microseconds per second */
#define BMI423_FIFO_MICRO_SEC_PER_SEC                        UINT32_C(1000000)

/* Number of bytes per FIFO word */
#define BMI423_BYTES_PER_FIFO_WORD                           UINT8_C(2)

/* Scale factor to calculate time to fill FIFO buffer */
#define BMI423_FIFO_BUFFER_CALC                              UINT16_C(1000)

/* Bit shift of 8 positions used to assemble multi-byte FIFO data values */
#define BMI423_FIFO_SHIFT_8_BITS                             UINT8_C(8)

/* Bit shift of 16 positions used to assemble multi-byte FIFO data values */
#define BMI423_FIFO_SHIFT_16_BITS                            UINT8_C(16)

/* Limit for signed 24-bit integers */
#define BMI423_SIGNED_24_LIMIT                               INT32_C(8388607)

/* Limit for unsigned 24-bit integers */
#define BMI423_UNSIGNED_24_LIMIT                             UINT32_C(16777216)

/* Limit for signed 16-bit integers */
#define BMI423_SIGNED_16_LIMIT                               INT32_C(32767)

/* Limit for unsigned 16-bit integers */
#define BMI423_UNSIGNED_16_LIMIT                             UINT32_C(65536)

/**************************** STRUCTURE DEFINITION ***************************/

/*! @brief Structure holding FIFO related information */
struct bmi423_fifo
{
    /*! Variable to hold the FIFO Data Buffer */
    uint8_t *fifo_buffer;

    /*! Variable to hold the FIFO Data Buffer size */
    uint16_t fifo_buffer_size;

    /*! Variable to hold the FIFO chunk size */
    uint16_t fifo_chunk_size;

    /*! Variable to hold the FIFO frame length info, based on the enabled FIFO data sources */
    uint16_t fifo_frame_length;

    /*! Variable to hold the FIFO frame count info, based on the enabled FIFO data sources */
    uint16_t fifo_frame_count;

    /*! Variable to hold the available FIFO length, to be parsed */
    uint16_t available_fifo_len;

    /*! Variable to hold additional frames to read to get the dedicated sensor time frame */
    uint32_t additional_frame_to_read;
};

/*! @brief Structure holding FIFO frame header information */
struct bmi423_fifo_frame_header
{
    /*! Variable to hold the accel update status */
    uint8_t acc_upd;

    /*! Variable to hold the gyro update status */
    uint8_t gyr_upd;

    /*! Variable to hold the temperature update status */
    uint8_t temp_upd;

    /*! Variable to hold the auxiliary update status */
    uint8_t aux_upd;

    /*! Variable to hold the time only status */
    uint8_t time_only;

    /*! Variable to hold the frame header */
    uint8_t frame_header;
};

/*! @brief Structure holding ODR register to FIFO ODR mapping */
typedef struct
{
    /*! Variable to hold the ODR register value */
    uint8_t odr_reg_val;

    /*! Variable to hold the FIFO ODR value in milli-Hz */
    uint32_t fifo_odr_val_mhz;
} bmi423_odr_map_t;

/*! @brief Structure holding FIFO frame data */
struct bmi423_fifo_frame_data
{
    /*! Variable to hold the sensor time */
    uint32_t sensor_time;

    /*! Variable to hold the temperature */
    int16_t temperature;

    /*! Variable to hold the accelerometer data x-axis */
    int32_t accel_x;

    /*! Variable to hold the accelerometer data y-axis */
    int32_t accel_y;

    /*! Variable to hold the accelerometer data z-axis */
    int32_t accel_z;

    /*! Variable to hold the gyroscope data x-axis */
    int32_t gyr_x;

    /*! Variable to hold the gyroscope data y-axis */
    int32_t gyr_y;

    /*! Variable to hold the gyroscope data z-axis */
    int32_t gyr_z;
};

/*! @brief Structure holding legacy FIFO frame data */
struct bmi423_fifo_frame_legacy_data
{
    /*! Variable to hold the legacy sensor time */
    uint32_t legacy_sensor_time;

    /*! Variable to hold the legacy temperature */
    uint16_t legacy_temperature;

    /*! Variable to hold the legacy accelerometer data x-axis */
    int16_t legacy_accel_x;

    /*! Variable to hold the legacy accelerometer data y-axis */
    int16_t legacy_accel_y;

    /*! Variable to hold the legacy accelerometer data z-axis */
    int16_t legacy_accel_z;

    /*! Variable to hold the legacy gyroscope data x-axis */
    int16_t legacy_gyr_x;

    /*! Variable to hold the legacy gyroscope data y-axis */
    int16_t legacy_gyr_y;

    /*! Variable to hold the legacy gyroscope data z-axis */
    int16_t legacy_gyr_z;
};

/*! @brief Mapping of ODR register values to integer milli-Hz FIFO ODR values */

static const bmi423_odr_map_t bmi423_odr_map[] = {
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ0P78, BMI423_FIFO_SCALE_ODR_0P78 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ1P56, BMI423_FIFO_SCALE_ODR_1P56 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ3P125, BMI423_FIFO_SCALE_ODR_3P125 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ6P25, BMI423_FIFO_SCALE_ODR_6P25 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ12P5, BMI423_FIFO_SCALE_ODR_12P5 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ25, BMI423_FIFO_SCALE_ODR_25 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ50, BMI423_FIFO_SCALE_ODR_50 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ100, BMI423_FIFO_SCALE_ODR_100 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ200, BMI423_FIFO_SCALE_ODR_200 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ400, BMI423_FIFO_SCALE_ODR_400 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ800, BMI423_FIFO_SCALE_ODR_800 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ1K6, BMI423_FIFO_SCALE_ODR_1K6 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ3K2, BMI423_FIFO_SCALE_ODR_3K2 },
    { BMI423_USR_ACC_CONF_ACC_ODR_HZ6K4, BMI423_FIFO_SCALE_ODR_6K4 }
};

/********************** FUNCTION PROTOTYPE DECLARATIONS ***********************/

/**
 * @brief This API reads a caller-specified number of bytes from the FIFO data register, letting
 *        the host pull the FIFO in smaller chunks instead of one bulk transfer.
 *
 * @param[in] fifo_conf     : Pointer to FIFO configuration structure.
 * @param[in,out] fifo      : Pointer to FIFO structure; fifo->fifo_buffer receives the bytes read.
 * @param[in] dev           : Pointer to the BMI423 device structure.
 *
 * @pre bytes_to_read must not exceed fifo->fifo_data_size.
 *
 * @return Status of execution.
 */
int8_t bmi423_fifo_chunk_read(const struct bmi423_fifo_conf *fifo_conf,
                              struct bmi423_fifo *fifo,
                              const struct bmi423_dev *dev);

/**
 * @brief This API computes the FIFO frame length based on the FIFO configuration.
 *
 * @param[in] fifo_conf Pointer to the BMI423 FIFO configuration structure.
 * @param[in] fifo Pointer to the FIFO application structure.
 * @param[in] dev Pointer to the BMI423 device structure.
 *
 * @return Status of execution.
 */
int8_t bmi423_compute_fifo_frame_length(struct bmi423_fifo_conf *fifo_conf,
                                        struct bmi423_fifo *fifo,
                                        struct bmi423_dev *dev);

/**
 * @brief This API computes the FIFO frame length based on the legacy mode FIFO configuration.
 *
 * @param[in] fifo_conf Pointer to the BMI423 FIFO configuration structure.
 * @param[in] fifo Pointer to the FIFO application structure.
 * @param[in] dev Pointer to the BMI423 device structure.
 *
 * @return Status of execution.
 */
int8_t bmi423_compute_fifo_frame_length_legacy(struct bmi423_fifo_conf *fifo_conf,
                                               struct bmi423_fifo *fifo,
                                               struct bmi423_dev *dev);

/**
 * @brief This API copies one FIFO frame out of fifo->fifo_buffer, skipping the interface dummy byte(s).
 *
 * @param[in] index     : Byte offset of the frame within fifo->fifo_buffer (excluding the dummy byte).
 * @param[in] fifo       Pointer to the FIFO structure; fifo->fifo_frame_length bytes are copied from
 *                       fifo->fifo_buffer starting at index + dev->dummy_byte.
 * @param[out] fifo_frame : Buffer that receives the copied frame; must be at least fifo->fifo_frame_length bytes.
 * @param[in] dev        Pointer to the BMI423 device structure.
 *
 * @return Status of execution.
 */
int8_t bmi423_parse_fifo(uint16_t index,
                         const struct bmi423_fifo *fifo,
                         uint8_t fifo_frame[],
                         const struct bmi423_dev *dev);

/**
 * @brief This API parses and processes the FIFO frame.
 *
 * @param[in] fifo_conf Pointer to the BMI423 FIFO configuration structure.
 * @param[in] fifo_frame Pointer to the FIFO frame.
 * @param[in] fifo_frame_header Pointer to the FIFO frame header.
 * @param[in] fifo_frame_data Pointer to the FIFO frame structure.
 * @param[in] dev Pointer to the BMI423 device structure.
 *
 * @return Status of execution.
 */
int8_t bmi423_parse_fifo_frame(const struct bmi423_fifo_conf *fifo_conf,
                               const uint8_t fifo_frame[],
                               struct bmi423_fifo_frame_header *fifo_frame_header,
                               struct bmi423_fifo_frame_data *fifo_frame_data,
                               const struct bmi423_dev *dev);

/**
 * @brief This API parses and processes the Legacy FIFO frame.
 *
 * @param[in] fifo_conf Pointer to the BMI423 FIFO configuration structure.
 * @param[in] fifo_frame Pointer to the FIFO frame.
 * @param[in] fifo_frame_header Pointer to the FIFO frame header.
 * @param[in] fifo_frame_data_legacy Pointer to the legacy FIFO frame structure.
 * @param[in] dev Pointer to the BMI423 device structure.
 *
 * @return Status of execution.
 */
int8_t bmi423_parse_fifo_frame_legacy(const struct bmi423_fifo_conf *fifo_conf,
                                      const uint8_t fifo_frame[],
                                      struct bmi423_fifo_frame_header *fifo_frame_header,
                                      struct bmi423_fifo_frame_legacy_data *fifo_frame_data_legacy,
                                      const struct bmi423_dev *dev);

/**
 * @brief This API flushes the FIFO buffer in the BMI423 device.
 *
 * @param[in] dev Pointer to the BMI423 device structure.
 *
 * @return Status of execution.
 */
int8_t bmi423_flush_fifo(struct bmi423_dev *dev);

/**
 * @brief This API calculates how many extra FIFO frames the host should read beyond the
 *        available data, so that by the time the read finishes, the dedicated sensor
 *        time-stamp frame has already arrived in the FIFO.
 *
 * @param[in,out] fifo : Pointer to the FIFO structure; fifo->additional_frame_to_read is updated.
 * @param[in,out] fifo_conf : Constant Pointer to the FIFO config structure.
 * @param[in] odr : Output data rate of the accelerometer.
 * @param[in] dev : Pointer to the device structure.
 *
 * @pre fifo->fifo_frame_length must already be set by bmi423_compute_fifo_frame_length() or
 *      bmi423_compute_fifo_frame_length_legacy(), and fifo->available_fifo_len must already be
 *      populated (e.g. via bmi423_reg_get_fifo_fill_lvl()).
 *
 * @return Status of the API execution.
 * @retval BMI423_OK -> Success.
 */
int8_t bmi423_fifo_compute_frames_to_read(struct bmi423_fifo *fifo,
                                          const struct bmi423_fifo_conf *fifo_conf,
                                          uint8_t odr,
                                          const struct bmi423_dev *dev);

/**
 * @brief This API aligns the buffer size to be a multiple of the frame length.
 *
 * @param[in] fifo  FIFO runtime information containing the fifo details.
 *
 * @return Result of API execution status
 */
int8_t bmi423_align_fifo_chunk_size(struct bmi423_fifo *fifo);

/**
 * @brief This API calculates the remaining bytes and aligns it with the multiple of frame count.
 *
 * @param[in] fifo  FIFO runtime information containing the fifo details.
 * @param[in] fifo_conf  FIFO configuration structure.
 * @param[in] dev   Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 */
int8_t bmi423_compute_and_align_remaining_bytes(struct bmi423_fifo *fifo,
                                                struct bmi423_fifo_conf *fifo_conf,
                                                struct bmi423_dev *dev);

#ifdef __cplusplus
}
#endif /* End of CPP guard */

#endif
