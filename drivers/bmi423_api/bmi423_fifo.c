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
 * Note: Parts of the code in this file are from GenAI GitHub Copilot​
 */

/**
 * @file       bmi423_fifo.c
 * @date       2026-10-30
 * @version    V2.9.0
 *
 */

/******************************** HEADER FILES ********************************/

#include "bmi423_fifo.h"

/************************ STATIC FUNCTION DECLARATIONS ************************/

/**
 * @brief This API is to compute the FIFO frame length based on the FIFO configuration.
 *
 * @param[in] fifo_conf   : Pointer to FIFO configuration structure
 * @param[in,out] fifo    : Pointer to FIFO structure; frame length and count are updated
 * @param[in] dev         : Pointer to device structure
 * @param[in] legacy_mode : Set to 1 for legacy frame sizes, 0 for non-legacy
 *
 * @return Result of API execution status
 */
static int8_t compute_fifo_frame_length(const struct bmi423_fifo_conf *fifo_conf,
                                        struct bmi423_fifo *fifo,
                                        uint8_t legacy_mode);

/**
 * @brief This API is to fix the sign of the input data
 *
 * @param[in] inval : Input data
 *
 * @return Result of the sign fix
 */
static int32_t fix_sign(uint32_t inval);

/**
 * @brief This API is to fix the sign of the input data
 *
 * @param[in] inval : Input data
 *
 * @return Result of the sign fix
 */
static int16_t fix_sign_legacy(uint16_t inval);

/**
 * @brief This API is to convert the FIFO ODR code to its frequency, in integer milli-Hz.
 *
* This function takes an ODR code (as defined by the sensor's register map) and resolves
 * the actual output data rate in Hertz. The mapping between ODR codes and frequencies is
 * typically sensor-specific and should be implemented according to the device datasheet.
 *
 * @param[in] odr : The ODR code (usually from a sensor register) to be converted.
 * @param[out] fifo_odr_mhz : Resolved output data rate, in milli-Hz (Hz * BMI423_ODR_SCALE_FACTOR).
 *
 * @return Status of execution.
 * @retval BMI423_OK -> odr was found and *fifo_odr_mhz holds the resolved value.
 * @retval BMI423_E_INVALID_ODR -> odr does not match any entry in the mapping table.
 */
static int8_t get_fifo_odr_scaled(uint8_t odr, uint32_t *fifo_odr_mhz);

/*********************** USER FUNCTION DEFINITIONS ****************************/

/*!
 * @brief This API is to read a caller-specified number of bytes from the FIFO, for chunked reads.
 */
int8_t bmi423_fifo_chunk_read(const struct bmi423_fifo_conf *fifo_conf,
                              struct bmi423_fifo *fifo,
                              const struct bmi423_dev *dev)
{
    /* Status of API are returned to this variable. */
    int8_t rslt = BMI423_OK;

    /* Variable to hold the FIFO data register address */
    uint8_t fifo_data_address = BMI423_REG_USR_FIFO_DATA;

    /* Null pointer check */
    if ((NULL == fifo_conf) || (NULL == fifo) || (NULL == dev))
    {
        rslt = BMI423_E_NULL_PTR;
    }
    else
    {
        if (fifo->fifo_chunk_size == 0)
        {
            rslt = BMI423_E_INVALID_LENGTH;
        }
        else if ((fifo->fifo_chunk_size + dev->dummy_byte) > fifo->fifo_buffer_size)
        {
            /* Reject the read instead of overrunning fifo->fifo_buffer if the requested chunk
            * exceeds the buffer the caller allocated to hold one chunk */
            rslt = BMI423_E_FIFO_INVALID_BUFF_SIZE;
        }
        else
        {
            /* SPI requires the read bit set in the address byte */
            if (BMI423_SPI_INTF == dev->intf)
            {
                fifo_data_address = fifo_data_address | BMI423_SPI_RD_MASK;
            }

            /* Read this chunk of FIFO data from the sensor; the FIFO read pointer keeps advancing
            * across separate bus transactions, so chunked reads are equivalent to one bulk read */
            rslt = dev->bus_read(fifo_data_address,
                                 fifo->fifo_buffer,
                                 (fifo->fifo_chunk_size + dev->dummy_byte),
                                 dev->intf_ptr);

            /* Map any communication failure to the standard error code */
            if (BMI423_INTF_RET_SUCCESS != rslt)
            {
                rslt = BMI423_E_COM_FAIL;
            }
        }
    }

    /* Return the API execution status */
    return rslt;
}

/*!
 * @brief This API is to calculate non-legacy FIFO frame length and buffer capacity.
 */
int8_t bmi423_compute_fifo_frame_length(struct bmi423_fifo_conf *fifo_conf,
                                        struct bmi423_fifo *fifo,
                                        struct bmi423_dev *dev)
{
    /* Status of API are returned to this variable. */
    int8_t rslt = BMI423_OK;

    /* Null pointer check */
    if (fifo_conf == NULL || fifo == NULL || dev == NULL)
    {
        rslt = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Compute the FIFO frame length and buffer capacity based on the provided configuration for non-legacy */
        rslt = compute_fifo_frame_length(fifo_conf, fifo, BMI423_LEGACY_DISABLE);

    }

    /* Return the API execution status */
    return rslt;
}

/*!
 * @brief This API is to calculate legacy FIFO frame length and buffer capacity.
 */
int8_t bmi423_compute_fifo_frame_length_legacy(struct bmi423_fifo_conf *fifo_conf,
                                               struct bmi423_fifo *fifo,
                                               struct bmi423_dev *dev)
{
    /* Status of API are returned to this variable. */
    int8_t rslt = BMI423_OK;

    if (fifo_conf == NULL || fifo == NULL || dev == NULL)
    {
        rslt = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Compute the FIFO frame length and buffer capacity based on the provided configuration for legacy */
        rslt = compute_fifo_frame_length(fifo_conf, fifo, BMI423_LEGACY_ENABLE);

    }

    /* Return the API execution status */
    return rslt;
}

/*!
 * @brief This API is to copy one FIFO frame, accounting for interface dummy bytes.
 * Note: This API should call only after the FIFO has been read into the buffer.
 */
int8_t bmi423_parse_fifo(uint16_t index,
                         const struct bmi423_fifo *fifo,
                         uint8_t fifo_frame[],
                         const struct bmi423_dev *dev)
{
    /* Status of API are returned to this variable. */
    int8_t rslt = BMI423_OK;

    /* Check for null pointers in the input */
    if ((NULL == fifo) || (NULL == fifo_frame) || (NULL == dev))
    {
        rslt = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Copy exactly one frame's length of bytes, skipping the interface dummy byte */
        for (uint32_t j = 0; j < fifo->fifo_frame_length; j++)
        {
            fifo_frame[j] = fifo->fifo_buffer[j + index + dev->dummy_byte];
        }
    }

    /* Return the API execution status */
    return rslt;
}

/*!
 * @brief This API is to decode a non-legacy FIFO frame into header and sensor data.
 */
int8_t bmi423_parse_fifo_frame(const struct bmi423_fifo_conf *fifo_conf,
                               const uint8_t fifo_frame[],
                               struct bmi423_fifo_frame_header *fifo_frame_header,
                               struct bmi423_fifo_frame_data *fifo_frame_data,
                               const struct bmi423_dev *bmi423)
{
    /* Status of API are returned to this variable. */
    int8_t result = BMI423_OK;

    /* Variable to hold the current byte offset within the frame buffer */
    uint16_t index = 0;

    /* Variable to hold a 16-bit word assembled from two consecutive frame bytes */
    uint16_t reg_value = 0;

    /* Variable to hold the raw unsigned 24-bit accelerometer X sample */
    uint32_t accel_x = 0;

    /* Variable to hold the raw unsigned 24-bit accelerometer Y sample */
    uint32_t accel_y = 0;

    /* Variable to hold the raw unsigned 24-bit accelerometer Z sample */
    uint32_t accel_z = 0;

    /* Variable to hold the raw unsigned 24-bit gyroscope X sample */
    uint32_t gyr_x = 0;

    /* Variable to hold the raw unsigned 24-bit gyroscope Y sample */
    uint32_t gyr_y = 0;

    /* Variable to hold the raw unsigned 24-bit gyroscope Z sample */
    uint32_t gyr_z = 0;

    /* Check for null pointers in the input */
    if ((NULL == fifo_conf) || (NULL == fifo_frame) || (NULL == fifo_frame_header) || (NULL == fifo_frame_data) ||
        (NULL == bmi423))
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Assemble the 2-byte frame header from consecutive bytes (little-endian) */
        reg_value = ((uint16_t)fifo_frame[index + 1] << BMI423_FIFO_SHIFT_8_BITS) | ((uint16_t)fifo_frame[index]);

        /* Extract individual header flag fields using the defined bit-field macros */
        fifo_frame_header->frame_header = BMI423_GET_BITS_POS_0(reg_value, BMI423_FIFO_HEADER_FRAME);
        fifo_frame_header->acc_upd = BMI423_GET_BITS_POS_0(reg_value, BMI423_FIFO_HEADER_ACC_UPD);
        fifo_frame_header->gyr_upd = BMI423_GET_BITS(reg_value, BMI423_FIFO_HEADER_GYR_UPD);
        fifo_frame_header->temp_upd = BMI423_GET_BITS(reg_value, BMI423_FIFO_HEADER_TEMP_UPD);
        fifo_frame_header->aux_upd = BMI423_GET_BITS(reg_value, BMI423_FIFO_HEADER_AUX_UPD);
        fifo_frame_header->time_only = BMI423_GET_BITS(reg_value, BMI423_FIFO_HEADER_TIME_ONLY);
        fifo_frame_data->sensor_time = BMI423_GET_BITS(reg_value, BMI423_FIFO_HEADER_SENS_TIME);

        /* Advance index past the 2-byte header */
        index = index + BMI423_FIFO_HEAD_LEN;

        /* When sensor time is embedded in every frame, read the 2-byte time field and merge with header LSB */
        if (BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_EACH_FRAME == fifo_conf->fifo_sensor_time)
        {
            reg_value = ((uint16_t)fifo_frame[index + 1] << BMI423_FIFO_SHIFT_8_BITS) | ((uint16_t)fifo_frame[index]);
            fifo_frame_data->sensor_time = (reg_value << BMI423_FIFO_SHIFT_8_BITS) | fifo_frame_data->sensor_time;

            /* Increase index past the 2-byte sensor time field */
            index = index + BMI423_FIFO_SENS_TIME_LEN;
        }

        /* A dedicated sensor-time frame carries only the timestamp; skip all sensor data */
        if ((BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_DEDICATED_FRAME == fifo_conf->fifo_sensor_time) &&
            (fifo_frame_header->time_only))
        {
            reg_value = ((uint16_t)fifo_frame[index + 1] << BMI423_FIFO_SHIFT_8_BITS) | ((uint16_t)fifo_frame[index]);
            fifo_frame_data->sensor_time = (reg_value << BMI423_FIFO_SHIFT_8_BITS) | fifo_frame_data->sensor_time;
        }
        else
        {
            /* Parse the temperature data when temperature channel is enabled */
            if (BMI423_USR_FIFO_CONF_FIFO_TEMP_EN_ENABLE == fifo_conf->fifo_temp_en)
            {
                reg_value = ((uint16_t)fifo_frame[index + 1] << BMI423_FIFO_SHIFT_8_BITS) |
                            ((uint16_t)fifo_frame[index]);
                fifo_frame_data->temperature = reg_value;

                /* Increase index past the 2-byte temperature payload */
                index = index + BMI423_FIFO_TEMP_LEN;
            }

            /* Parse the accelerometer data when accelerometer channel is enabled */
            if (BMI423_USR_FIFO_CONF_FIFO_ACC_EN_ENABLE == fifo_conf->fifo_acc_en)
            {
                /* Assemble each 24-bit axis value directly from its 3 consecutive little-endian bytes;
                 * the 10th byte of the accel payload is padding and carries no axis data */
                accel_x = ((uint32_t)fifo_frame[index + 2] << BMI423_FIFO_SHIFT_16_BITS) |
                          ((uint32_t)fifo_frame[index + 1] << BMI423_FIFO_SHIFT_8_BITS) | (uint32_t)fifo_frame[index];
                accel_y = ((uint32_t)fifo_frame[index + 5] << BMI423_FIFO_SHIFT_16_BITS) |
                          ((uint32_t)fifo_frame[index + 4] << BMI423_FIFO_SHIFT_8_BITS) |
                          (uint32_t)fifo_frame[index + 3];
                accel_z = ((uint32_t)fifo_frame[index + 8] << BMI423_FIFO_SHIFT_16_BITS) |
                          ((uint32_t)fifo_frame[index + 7] << BMI423_FIFO_SHIFT_8_BITS) |
                          (uint32_t)fifo_frame[index + 6];

                /* Convert each unsigned 24-bit value to signed int32 and store */
                fifo_frame_data->accel_x = fix_sign(accel_x);
                fifo_frame_data->accel_y = fix_sign(accel_y);
                fifo_frame_data->accel_z = fix_sign(accel_z);

                /* Advance index past the 10-byte non-legacy accel payload */
                index = index + BMI423_FIFO_ACCEL_LEN;
            }

            /* Parse the gyroscope data when gyroscope channel is enabled */
            if (BMI423_USR_FIFO_CONF_FIFO_GYR_EN_ENABLE == fifo_conf->fifo_gyr_en)
            {
                /* Assemble each 24-bit axis value directly from its 3 consecutive little-endian bytes;
                 * the 10th byte of the gyro payload is padding and carries no axis data */
                gyr_x = ((uint32_t)fifo_frame[index + 2] << BMI423_FIFO_SHIFT_16_BITS) |
                        ((uint32_t)fifo_frame[index + 1] << BMI423_FIFO_SHIFT_8_BITS) | (uint32_t)fifo_frame[index];
                gyr_y = ((uint32_t)fifo_frame[index + 5] << BMI423_FIFO_SHIFT_16_BITS) |
                        ((uint32_t)fifo_frame[index + 4] << BMI423_FIFO_SHIFT_8_BITS) | (uint32_t)fifo_frame[index + 3];
                gyr_z = ((uint32_t)fifo_frame[index + 8] << BMI423_FIFO_SHIFT_16_BITS) |
                        ((uint32_t)fifo_frame[index + 7] << BMI423_FIFO_SHIFT_8_BITS) | (uint32_t)fifo_frame[index + 6];

                /* Convert each unsigned 24-bit value to signed int32 and store */
                fifo_frame_data->gyr_x = fix_sign(gyr_x);
                fifo_frame_data->gyr_y = fix_sign(gyr_y);
                fifo_frame_data->gyr_z = fix_sign(gyr_z);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to decode a legacy FIFO frame into header and sensor data.
 */
int8_t bmi423_parse_fifo_frame_legacy(const struct bmi423_fifo_conf *fifo_conf,
                                      const uint8_t fifo_frame[],
                                      struct bmi423_fifo_frame_header *fifo_frame_header,
                                      struct bmi423_fifo_frame_legacy_data *fifo_frame_data_legacy,
                                      const struct bmi423_dev *dev)
{
    /* Status of API are returned to this variable. */
    int8_t result = BMI423_OK;

    /* Index to parse the FIFO data */
    uint16_t index = 0;

    /* Variable to hold a 16-bit word assembled from two consecutive frame bytes */
    uint16_t reg_value = 0;

    /* Variable to hold the raw unsigned 16-bit legacy accelerometer X sample */
    uint16_t legacy_accel_x = 0;

    /* Variable to hold the raw unsigned 16-bit legacy accelerometer Y sample */
    uint16_t legacy_accel_y = 0;

    /* Variable to hold the raw unsigned 16-bit legacy accelerometer Z sample */
    uint16_t legacy_accel_z = 0;

    /* Variable to hold the raw unsigned 16-bit legacy gyroscope X sample */
    uint16_t legacy_gyr_x = 0;

    /* Variable to hold the raw unsigned 16-bit legacy gyroscope Y sample */
    uint16_t legacy_gyr_y = 0;

    /* Variable to hold the raw unsigned 16-bit legacy gyroscope Z sample */
    uint16_t legacy_gyr_z = 0;

    /* Check for null pointers in the input */
    if ((NULL == fifo_conf) || (NULL == fifo_frame) || (NULL == fifo_frame_header) ||
        (NULL == fifo_frame_data_legacy) || (NULL == dev))
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Assemble the 2-byte frame header from consecutive bytes (little-endian) */
        reg_value = ((uint16_t)fifo_frame[index + 1] << BMI423_FIFO_SHIFT_8_BITS) | ((uint16_t)fifo_frame[index]);

        /* Extract individual header flag fields using the defined bit-field macros */
        fifo_frame_header->frame_header = BMI423_GET_BITS_POS_0(reg_value, BMI423_FIFO_HEADER_FRAME);
        fifo_frame_header->acc_upd = BMI423_GET_BITS_POS_0(reg_value, BMI423_FIFO_HEADER_ACC_UPD);
        fifo_frame_header->gyr_upd = BMI423_GET_BITS(reg_value, BMI423_FIFO_HEADER_GYR_UPD);
        fifo_frame_header->temp_upd = BMI423_GET_BITS(reg_value, BMI423_FIFO_HEADER_TEMP_UPD);
        fifo_frame_header->aux_upd = BMI423_GET_BITS(reg_value, BMI423_FIFO_HEADER_AUX_UPD);
        fifo_frame_header->time_only = BMI423_GET_BITS(reg_value, BMI423_FIFO_HEADER_TIME_ONLY);
        fifo_frame_data_legacy->legacy_sensor_time = BMI423_GET_BITS(reg_value, BMI423_FIFO_HEADER_SENS_TIME);

        /* Advance index past the 2-byte header */
        index = index + BMI423_FIFO_HEAD_LEN;

        /* When sensor time is embedded in every frame, read the 2-byte time field and merge with header LSB */
        if (BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_EACH_FRAME == fifo_conf->fifo_sensor_time)
        {
            reg_value = ((uint16_t)fifo_frame[index + 1] << BMI423_FIFO_SHIFT_8_BITS) | ((uint16_t)fifo_frame[index]);
            fifo_frame_data_legacy->legacy_sensor_time = (reg_value << BMI423_FIFO_SHIFT_8_BITS) |
                                                         fifo_frame_data_legacy->legacy_sensor_time;

            /* Increase index past the 2-byte sensor time field */
            index = index + BMI423_FIFO_SENS_TIME_LEN;
        }

        /* A dedicated sensor-time frame carries only the timestamp; skip all sensor data */
        if ((BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_DEDICATED_FRAME == fifo_conf->fifo_sensor_time) &&
            (fifo_frame_header->time_only))
        {
            reg_value = ((uint16_t)fifo_frame[index + 1] << BMI423_FIFO_SHIFT_8_BITS) | ((uint16_t)fifo_frame[index]);
            fifo_frame_data_legacy->legacy_sensor_time = (reg_value << BMI423_FIFO_SHIFT_8_BITS) |
                                                         fifo_frame_data_legacy->legacy_sensor_time;
        }
        else
        {
            /* Parse the temperature data when temperature channel is enabled */
            if (BMI423_USR_FIFO_CONF_FIFO_TEMP_EN_ENABLE == fifo_conf->fifo_temp_en)
            {
                reg_value = ((uint16_t)fifo_frame[index + 1] << BMI423_FIFO_SHIFT_8_BITS) |
                            ((uint16_t)fifo_frame[index]);
                fifo_frame_data_legacy->legacy_temperature = reg_value;

                /* Increase index past the 2-byte temperature payload */
                index = index + BMI423_FIFO_TEMP_LEN;
            }

            /* Parse the accelerometer data when accelerometer channel is enabled */
            if (BMI423_USR_FIFO_CONF_FIFO_ACC_EN_ENABLE == fifo_conf->fifo_acc_en)
            {
                /* Each 16-bit little-endian word directly holds one legacy axis value */
                legacy_accel_x = ((uint16_t)fifo_frame[index + 1] << BMI423_FIFO_SHIFT_8_BITS) |
                                 (uint16_t)fifo_frame[index];
                legacy_accel_y = ((uint16_t)fifo_frame[index + 3] << BMI423_FIFO_SHIFT_8_BITS) |
                                 (uint16_t)fifo_frame[index + 2];
                legacy_accel_z = ((uint16_t)fifo_frame[index + 5] << BMI423_FIFO_SHIFT_8_BITS) |
                                 (uint16_t)fifo_frame[index + 4];

                /* Convert each unsigned 16-bit value to signed int16 and store */
                fifo_frame_data_legacy->legacy_accel_x = fix_sign_legacy(legacy_accel_x);
                fifo_frame_data_legacy->legacy_accel_y = fix_sign_legacy(legacy_accel_y);
                fifo_frame_data_legacy->legacy_accel_z = fix_sign_legacy(legacy_accel_z);

                /* Advance index past the 6-byte legacy accel payload */
                index = index + BMI423_FIFO_ACCEL_LEG_LEN;
            }

            /* Parse the gyroscope data when gyroscope channel is enabled */
            if (BMI423_USR_FIFO_CONF_FIFO_GYR_EN_ENABLE == fifo_conf->fifo_gyr_en)
            {
                /* Each 16-bit little-endian word directly holds one legacy axis value */
                legacy_gyr_x = ((uint16_t)fifo_frame[index + 1] << BMI423_FIFO_SHIFT_8_BITS) |
                               (uint16_t)fifo_frame[index];
                legacy_gyr_y = ((uint16_t)fifo_frame[index + 3] << BMI423_FIFO_SHIFT_8_BITS) |
                               (uint16_t)fifo_frame[index + 2];
                legacy_gyr_z = ((uint16_t)fifo_frame[index + 5] << BMI423_FIFO_SHIFT_8_BITS) |
                               (uint16_t)fifo_frame[index + 4];

                /* Convert each unsigned 16-bit value to signed int16 and store */
                fifo_frame_data_legacy->legacy_gyr_x = fix_sign_legacy(legacy_gyr_x);
                fifo_frame_data_legacy->legacy_gyr_y = fix_sign_legacy(legacy_gyr_y);
                fifo_frame_data_legacy->legacy_gyr_z = fix_sign_legacy(legacy_gyr_z);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to flush queued FIFO data through the FIFO control register.
 */
int8_t bmi423_flush_fifo(struct bmi423_dev *dev)
{
    /* Status of API are returned to this variable. */
    int8_t rslt = BMI423_OK;

    /* Variable to store the register value */
    uint8_t fifo_flush = BMI423_ENABLE;

    if (NULL == dev)
    {
        rslt = BMI423_E_NULL_PTR;
    }

    if (rslt == BMI423_OK)
    {
        /* FLush the FIFO */
        rslt = bmi423_reg_set_fifo_ctrl(fifo_flush, dev);
    }

    /* Return the API execution status */
    return rslt;
}

/**
 * @brief This API computes the additional FIFO frames to over-read, accounting for both the
 *        bus-read time and the host parse+print time.
 *
 */
int8_t bmi423_fifo_compute_frames_to_read(struct bmi423_fifo *fifo,
                                          const struct bmi423_fifo_conf *fifo_conf,
                                          uint8_t odr,
                                          const struct bmi423_dev *dev)
{
    /* Status of API are returned to this variable. */
    int8_t rslt = BMI423_OK;

    /* Variable to hold the time to read one frame */
    uint32_t time_to_read_one_frame = 0;

    /* Variable to hold the number of bytes currently available in the FIFO */
    uint32_t available_bytes = 0;

    /* Variable to hold the time required for the sensor to fill the complete FIFO buffer, in nanoseconds */
    uint64_t time_to_fill_full_buff = 0;

    /* Variable to hold the estimated number of FIFO bytes generated while the current read and process is in progress
     * */
    uint32_t remain_bytes_to_read = 0;

    /* Variable to hold the cumulative number of additional FIFO bytes generated across loop iterations */
    uint64_t additional_bytes_to_read = 0;

    /* Variable to hold the ODR resolved from the register code, in milli-Hz (Hz * BMI423_ODR_SCALE_FACTOR) */
    uint32_t scaled_odr = 0;

    /* Variable to hold the FIFO fill rate (bytes/sec, scaled by BMI423_ODR_SCALE_FACTOR) used for the fill-time
     * calculation */
    uint64_t fifo_fill_rate_scaled = 0;

    /* Variable to hold the calculated additional frame count */
    uint32_t calculated_frames = 0;

    /* Variable to hold time taken to read and process one frame */
    uint32_t time_to_read_process_one_frame = 0;

    /* Variable to hold time taken to read and process complete frame */
    uint64_t total_time_taken_to_read_process = 0;

    /* Null pointer check */
    if ((NULL == fifo) || (NULL == fifo_conf) || (NULL == dev))
    {
        rslt = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Reject a zero frame length because frame-based byte calculations require a non-zero divisor */
        if (fifo->fifo_frame_length == 0)
        {
            /* Reject a zero frame length because frame-based byte calculations require a non-zero divisor */
            rslt = BMI423_E_INVALID_LENGTH;
        }
        else
        {
            /* Resolve the ODR register code to its integer milli-Hz value */
            rslt = get_fifo_odr_scaled(odr, &scaled_odr);

            /*!
            * Note: The time to read one byte over I2C/SPI
            *       is based on the supported I2C/SPI frequency of 4kHz/4MHz
            *       If user is using a different supported frequency,
            *       the time to read one byte over I2C/SPI should be calculated accordingly.
            */

            if (BMI423_OK == rslt)
            {
                /* Use the per-byte read time for I2C or SPI, whichever bus is currently active,
                 * to estimate how long it takes to read one full FIFO frame */
                if (dev->intf == BMI423_I2C_INTF)
                {
                    time_to_read_one_frame = (BMI423_FIFO_READ_BYTE_TIME_4KHZ_NS * fifo->fifo_frame_length);
                }
                else
                {
                    time_to_read_one_frame = (BMI423_FIFO_READ_BYTE_TIME_4MHZ_NS * fifo->fifo_frame_length);
                }

                /* Calculate time taken to read and process one frame based on the sensor source enabled */

                /*
                * Note: Add the time it takes to parse and print one frame, on top of the bus
                * read time, so the total covers reading plus processing the data.
                */
                if (fifo_conf->fifo_acc_en & fifo_conf->fifo_gyr_en)
                {
                    time_to_read_process_one_frame =
                        (time_to_read_one_frame + BMI423_FIFO_TIME_TO_PROCESS_ONE_FRAME_ACC_GYR_NS);
                }
                else
                {
                    time_to_read_process_one_frame =
                        (time_to_read_one_frame + BMI423_FIFO_TIME_TO_PROCESS_ONE_FRAME_ACC_OR_GYR_NS);
                }

                /* Convert the FIFO word count reported by the sensor into a byte count */
                available_bytes = ((uint32_t)fifo->available_fifo_len * BMI423_BYTES_PER_FIFO_WORD);

                /* Calculate the FIFO fill rate (bytes/sec, scaled) from frame length and the resolved ODR */
                fifo_fill_rate_scaled = ((uint64_t)fifo->fifo_frame_length * scaled_odr);

                /* Avoid division by zero if the FIFO fill rate is zero */
                if (fifo_fill_rate_scaled == 0)
                {
                    rslt = BMI423_E_DIV_BY_ZERO;
                }
                else
                {
                    /* Calculate the time required for the sensor to fill the complete FIFO buffer, in nanoseconds */
                    time_to_fill_full_buff =
                        (((uint64_t)BMI423_FIFO_MAX_BUFFER_SIZE * BMI423_NSEC_PER_SEC * BMI423_ODR_SCALE_FACTOR) /
                         fifo_fill_rate_scaled);

                    /* Avoid division by zero if the time to fill the full buffer is zero */
                    if (time_to_fill_full_buff == 0)
                    {
                        rslt = BMI423_E_DIV_BY_ZERO;
                    }
                    else
                    {
                        /* Accumulate extra bytes generated during read/process in progress */
                        while (available_bytes >= fifo->fifo_frame_length)
                        {
                            /* Calculate the time required to read all currently available FIFO bytes */

                            /* Note: Actual computation flow -> total_time_taken_to_read_process =
                            * time_to_read_process_one_frame * (available_bytes / fifo_frame_length) */

                            /* Estimate read/process time proportionally to available FIFO bytes; multiply before dividing to
                            * avoid early truncation. */
                            total_time_taken_to_read_process =
                                (((uint64_t)time_to_read_process_one_frame * available_bytes) /
                                 fifo->fifo_frame_length);

                            /* Calculate bytes arriving during read/process time */
                            remain_bytes_to_read =
                                ((uint32_t)((total_time_taken_to_read_process * BMI423_FIFO_MAX_BUFFER_SIZE) /
                                            time_to_fill_full_buff));

                            /* Accumulate the additional bytes that will arrive during the read/process time */
                            additional_bytes_to_read = (additional_bytes_to_read + remain_bytes_to_read);

                            /* Update available bytes for the next iteration of the loop */
                            available_bytes = remain_bytes_to_read;
                        }

                        /* Convert the accumulated additional FIFO bytes into complete frames */
                        calculated_frames = ((uint32_t)(additional_bytes_to_read / (uint64_t)fifo->fifo_frame_length));

                        /* Compute additional frames to read and assign it into fifo structure */
                        fifo->additional_frame_to_read = (calculated_frames + BMI423_FIFO_ADD_FRAME_OFFSET);
                    }
                }
            }
        }
    }

    return rslt;
}

/*!
 * @brief This API is to align the buffer size to be a multiple of the frame length.
 */
int8_t bmi423_align_fifo_chunk_size(struct bmi423_fifo *fifo)
{
    /* Variable to hold the function return status */
    int8_t rslt = BMI423_OK;

    /* Null pointer check */
    if (fifo == NULL)
    {
        rslt = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Check if buffer size is not aligned to frame length */
        if ((fifo->fifo_chunk_size % fifo->fifo_frame_length) != 0)
        {
            /* Align the fifo chunk size only if chunk has more than one frame */
            if (fifo->fifo_chunk_size > fifo->fifo_frame_length)
            {
                /* Align the buffer size to the next multiple of frame length */
                fifo->fifo_chunk_size = fifo->fifo_chunk_size - (fifo->fifo_chunk_size % fifo->fifo_frame_length);
            }
            else
            {
                /* If chunk size is less than one frame length, assign to one frame lenght */
                fifo->fifo_chunk_size = fifo->fifo_frame_length;
            }
        }
    }

    return rslt;
}

/*!
 * @brief This API is to calculate the remaining bytes and align it with the multiple of frame count.
 */
int8_t bmi423_compute_and_align_remaining_bytes(struct bmi423_fifo *fifo,
                                                struct bmi423_fifo_conf *fifo_conf,
                                                struct bmi423_dev *dev)
{
    /* Variable to hold the execution status of the API */
    int8_t rslt = BMI423_OK;

    /* Variable to hold the real FIFO data bytes available, excluding the dummy byte(s) */
    uint32_t total_bytes = 0;

    /* Variable to hold the bytes parsed so far*/
    uint32_t bytes_parsed = 0;

    /* Null pointer check */
    if ((fifo == NULL) || (fifo_conf == NULL) || (dev == NULL))
    {
        rslt = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Total FIFO data available in buffer, excluding the dummy bytes */
        total_bytes = fifo->fifo_buffer_size - dev->dummy_byte;

        /* Compute the bytes parsed so far */
        bytes_parsed = fifo->fifo_frame_count * fifo->fifo_frame_length;

        /* If the remaining bytes is less than chunk size then compute and align the FIFO chunk size */
        if ((total_bytes - bytes_parsed) < fifo->fifo_chunk_size)
        {
            /* Compute the remaining bytes of the last iteration of FIFO chunk size */
            fifo->fifo_chunk_size = total_bytes - bytes_parsed;

            /* Align the FIFO chunk size to be a multiple of the FIFO frame length */
            rslt = bmi423_align_fifo_chunk_size(fifo);
        }
        /* Check if the remaining bytes are exactly equal to the chunk size minus the additional frame offset */
        else if ((total_bytes - (BMI423_FIFO_ADD_FRAME_OFFSET * fifo->fifo_frame_length) - bytes_parsed) ==
                 fifo->fifo_chunk_size)
        {
            /* Increase the chunk size by one frame length to achieve the over-read condition to obtain the dedicated
             * sensor-time frame */
            if (fifo_conf->fifo_sensor_time == BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_DEDICATED_FRAME)
            {
                fifo->fifo_chunk_size += fifo->fifo_frame_length;
            }
        }
    }

    return rslt;
}

/************************* STATIC FUNCTION DEFINITION *************************/

/*!
 * @brief This internal API is used to compute the FIFO frame length based on the FIFO configuration.
 */
static int8_t compute_fifo_frame_length(const struct bmi423_fifo_conf *fifo_conf,
                                        struct bmi423_fifo *fifo,
                                        uint8_t legacy_mode)
{
    /* Status of API are returned to this variable. */
    int8_t rslt = BMI423_OK;

    /* Array to hold the frame-length data for the non-legacy (24-bit) data mode */
    uint16_t non_legacy_frame_len_data[5] =
    { BMI423_FIFO_HEAD_LEN, BMI423_FIFO_ACCEL_LEN, BMI423_FIFO_GYRO_LEN, BMI423_FIFO_TEMP_LEN,
      BMI423_FIFO_SENS_TIME_LEN };

    /* Array to hold the frame-length data for the legacy (16-bit) data mode */
    uint16_t legacy_frame_len_data[5] =
    { BMI423_FIFO_HEAD_LEN, BMI423_FIFO_ACCEL_LEG_LEN, BMI423_FIFO_GYRO_LEG_LEN, BMI423_FIFO_TEMP_LEN,
      BMI423_FIFO_SENS_TIME_LEN };

    /* Variable to hold a pointer to point frame-length data based on legacy mode selection */
    uint16_t *frame_length_data = NULL;

    /* Check for null pointers in the input */
    if ((NULL == fifo_conf) || (NULL == fifo))
    {
        rslt = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Select the frame-length data that matches the requested mode */
        if (legacy_mode == BMI423_LEGACY_ENABLE)
        {
            frame_length_data = legacy_frame_len_data;
        }
        else
        {
            frame_length_data = non_legacy_frame_len_data;
        }

        /* Check the selected frame-length data pointer before dereferencing it */
        if (NULL == frame_length_data)
        {
            rslt = BMI423_E_NULL_PTR;
        }
        else
        {
            /* Start frame length with the mandatory 2-byte header */
            fifo->fifo_frame_length = frame_length_data[0];

            /* Add accel payload when the accel channel is enabled */
            if (fifo_conf->fifo_acc_en == BMI423_USR_FIFO_CONF_FIFO_ACC_EN_ENABLE)
            {
                fifo->fifo_frame_length = fifo->fifo_frame_length + frame_length_data[1];
            }

            /* Add gyro payload when the gyro channel is enabled */
            if (fifo_conf->fifo_gyr_en == BMI423_USR_FIFO_CONF_FIFO_GYR_EN_ENABLE)
            {
                fifo->fifo_frame_length = fifo->fifo_frame_length + frame_length_data[2];
            }

            /* Add temperature payload when the temperature channel is enabled */
            if (fifo_conf->fifo_temp_en == BMI423_USR_FIFO_CONF_FIFO_TEMP_EN_ENABLE)
            {
                fifo->fifo_frame_length = fifo->fifo_frame_length + frame_length_data[3];
            }

            /* Add sensor-time bytes only when the each-frame mode appends time to every frame */
            switch (fifo_conf->fifo_sensor_time)
            {
                /* Sensor time is disabled; no extra bytes added */
                case BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_OFF:
                    break;

                /* Sensor time is in a separate dedicated frame post the fifo read */
                case BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_DEDICATED_FRAME:
                    break;

                /* Sensor time is appended to each data frame; add the time field bytes */
                case BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_EACH_FRAME:
                    fifo->fifo_frame_length = fifo->fifo_frame_length + frame_length_data[4];
                    break;

                default:
                    rslt = BMI423_E_FIFO_CONFIG;
                    break;
            }
        }
    }

    /* Return the API execution status */
    return rslt;
}

/*!
 * @brief This internal API is to convert a 24-bit FIFO sample to a signed 32-bit value.
 */
static int32_t fix_sign(uint32_t inval)
{
    /* Variable to hold the return value */
    int32_t retval = 0;

    /* Store the input value */
    retval = (int32_t)inval;

    /* Check for the sign bit */
    if (retval > BMI423_SIGNED_24_LIMIT)
    {
        retval = (retval - BMI423_UNSIGNED_24_LIMIT);
    }

    return retval;
}

/*!
 * @brief This internal API is to convert a 16-bit FIFO sample to a signed 16-bit value.
 */
static int16_t fix_sign_legacy(uint16_t inval)
{
    /* Variable to hold the return value */
    int32_t retval = 0;

    /* Store the input in the wider type so bit 15 is still treated as a data bit, not a sign bit */
    retval = (int32_t)inval;

    /* If bit 15 is set the 16-bit value is negative; subtract 2^16 to obtain the signed result */
    if (retval > BMI423_SIGNED_16_LIMIT)
    {
        retval = retval - (int32_t)BMI423_UNSIGNED_16_LIMIT;
    }

    return (int16_t)retval;
}

/*!
 * @brief This internal API is to map a FIFO ODR register value to its frequency, in integer milli-Hz.
 */
static int8_t get_fifo_odr_scaled(uint8_t odr, uint32_t *fifo_odr_mhz)
{
    /* Status of API are returned to this variable. */
    int8_t rslt = BMI423_E_INVALID_ODR;

    /* Iterate through the integer-only ODR mapping table */
    for (size_t i = 0; i < sizeof(bmi423_odr_map) / sizeof(bmi423_odr_map[0]); ++i)
    {
        /* Check if the current entry matches the input ODR value */
        if (bmi423_odr_map[i].odr_reg_val == odr)
        {
            *fifo_odr_mhz = bmi423_odr_map[i].fifo_odr_val_mhz;
            rslt = BMI423_OK;
            break;
        }
    }

    /* Return the API execution status */
    return rslt;
}
