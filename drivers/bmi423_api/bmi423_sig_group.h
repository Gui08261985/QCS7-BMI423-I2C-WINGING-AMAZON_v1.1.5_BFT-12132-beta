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
* @file       bmi423_sig_group.h
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
*
*/

#ifndef _BMI423_SIG_GROUP_H
#define _BMI423_SIG_GROUP_H

/*! CPP guard */
#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#include "bmi423_common.h"

/******************************************************************************/
/********* Structures for handling optimized signal register content **********/
/******************************************************************************/
/*! @brief Structure holding interrupt configuration */
struct bmi423_interrupt_config
{
    /*! Interrupt output drive */
    uint8_t interrupt_out_drive;

    /*! Interrupt output mode */
    uint8_t interrupt_mode;

    /*! Interrupt output level */
    uint8_t interrupt_level;

    /*! Interrupt output enable */
    uint8_t interrupt_en_out;

};

/*! @brief Structure to define interrupt configuration and its identifier */
struct bmi423_interrupt_config_types
{
    /*! Interrupt configuration identifier */
    uint8_t identifier;

    /*! Interrupt configuration */
    struct bmi423_interrupt_config interrupt_config;

};

/*! @brief Structure holding accelerometer configuration (non-legacy mode) */
struct bmi423_accel_config
{
    /*! Output data rate of the accelerometer */
    uint8_t output_data_rate;

    /*! Mode of the accelerometer */
    uint8_t mode;

    /*! Bandwidth of the accelerometer */
    uint8_t bandwidth;

    /*! Number of samples to be averaged */
    uint8_t sample_average_number;

    /*! Range of the accelerometer (non-legacy mode) */
    uint8_t range;

};

/*! @brief Structure to define accelerometer configuration (non-legacy mode) and its identifier */
struct bmi423_accel_config_types
{
    /*! Accelerometer configuration (non-legacy mode) identifier */
    uint8_t identifier;

    /*! Accelerometer configuration (non-legacy mode) */
    struct bmi423_accel_config accel_config;

};

/*! @brief Structure holding accelerometer configuration (legacy mode) */
struct bmi423_accel_config_legacy
{
    /*! Output data rate of the accelerometer */
    uint8_t output_data_rate;

    /*! Mode of the accelerometer */
    uint8_t mode;

    /*! Range of the accelerometer (legacy mode) */
    uint8_t range;

    /*! Bandwidth of the accelerometer */
    uint8_t bandwidth;

    /*! Number of samples to be averaged */
    uint8_t sample_average_number;

};

/*! @brief Structure to define accelerometer configuration (legacy mode) and its identifier */
struct bmi423_accel_config_legacy_types
{
    /*! Accelerometer configuration (legacy mode) identifier */
    uint8_t identifier;

    /*! Accelerometer configuration (legacy mode) */
    struct bmi423_accel_config_legacy accel_config_legacy;

};

/*! @brief Structure holding rate configuration (non-legacy mode) */
struct bmi423_rate_config
{
    /*! Range of the rate (non-legacy mode) */
    uint8_t range;

    /*! Mode of the rate */
    uint8_t mode;

    /*! Number of samples to be averaged */
    uint8_t sample_average_number;

    /*! Output data rate of the rate */
    uint8_t output_data_rate;

    /*! Bandwidth of the rate */
    uint8_t bandwidth;

};

/*! @brief Structure to define rate configuration (non-legacy mode) and its identifier */
struct bmi423_rate_config_types
{
    /*! Rate configuration (non-legacy mode) identifier */
    uint8_t identifier;

    /*! Rate configuration (non-legacy mode) */
    struct bmi423_rate_config rate_config;

};

/*! @brief Structure holding rate configuration (legacy mode) */
struct bmi423_rate_config_legacy
{
    /*! Range of the rate (legacy mode) */
    uint8_t range;

    /*! Mode of the rate */
    uint8_t mode;

    /*! Number of samples to be averaged */
    uint8_t sample_average_number;

    /*! Output data rate of the rate */
    uint8_t output_data_rate;

    /*! Bandwidth of the rate */
    uint8_t bandwidth;

};

/*! @brief Structure to define rate configuration (legacy mode) and its identifier */
struct bmi423_rate_config_legacy_types
{
    /*! Rate configuration (legacy mode) identifier */
    uint8_t identifier;

    /*! Rate configuration (legacy mode) */
    struct bmi423_rate_config_legacy rate_config_legacy;

};

/******************************************************************************/
/************** Structures for handling signal register content ***************/
/******************************************************************************/
/*! @brief Structure holding sensor errors */
struct bmi423_error
{
    /*! Fatal Error, chip is not in operational state (Boot-, power-system). This flag will be reset only by
     * power-on-reset or softreset. */
    uint8_t fatal_error;

    /*! Unsupported accelerometer configuration set by user. This flag will be reset when configuration has been
     * corrected. */
    uint8_t accel_config_error;

    /*! Unsupported rate configuration set by user. This flag will be reset when configuration has been corrected. */
    uint8_t rate_config_error;

};

/*! @brief Structure holding interrupt output mode */
struct bmi423_interrupt_mode
{
    /*! Interrupt output mode */
    uint8_t interrupt_mode_1;

    /*! Interrupt output mode */
    uint8_t interrupt_mode_2;

};

/*! @brief Structure holding interrupt output level */
struct bmi423_interrupt_level
{
    /*! Interrupt output level */
    uint8_t interrupt_level_1;

    /*! Interrupt output level */
    uint8_t interrupt_level_2;

};

/*! @brief Structure holding interrupt output drive */
struct bmi423_interrupt_out_drive
{
    /*! Interrupt output drive */
    uint8_t interrupt_out_drive_1;

    /*! Interrupt output drive */
    uint8_t interrupt_out_drive_2;

};

/*! @brief Structure holding interrupt output enable */
struct bmi423_interrupt_out_en
{
    /*! Interrupt output enable */
    uint8_t interrupt_output_en_1;

    /*! Interrupt output enable */
    uint8_t interrupt_output_en_2;

};

/*! @brief Structure holding accelerometer filter configuration */
struct bmi423_accel_filter_config
{
    /*! Accelerometer IIR filter order */
    uint8_t accel_filter_order;

    /*! Set accelerometer saturation */
    uint8_t accel_saturation_ctrl;

};

/*! @brief Structure holding user accelerometer configuration (non-legacy mode) */
struct bmi423_accel_config_user
{
    /*! Output data rate of the accelerometer */
    uint8_t accel_output_data_rate_user;

    /*! Range of the accelerometer (non-legacy mode) */
    uint8_t accel_range_user;

    /*! Bandwidth of the accelerometer */
    uint8_t accel_bandwidth_user;

    /*! Number of samples to be averaged */
    uint8_t accel_sample_average_number_user;

    /*! Mode of the accelerometer */
    uint8_t accel_mode_user;

    /*! Accelerometer IIR filter order */
    uint8_t accel_filter_order;

    /*! Accelerometer saturation flag enable */
    uint8_t acc_sat_flag_en;

};

/*! @brief Structure holding user accelerometer configuration (legacy mode) */
struct bmi423_accel_config_legacy_user
{
    /*! Output data rate of the accelerometer */
    uint8_t accel_output_data_rate_user;

    /*! Range of the accelerometer (legacy mode) */
    uint8_t accel_range_legacy_user;

    /*! Bandwidth of the accelerometer */
    uint8_t accel_bandwidth_user;

    /*! Number of samples to be averaged */
    uint8_t accel_sample_average_number_user;

    /*! Mode of the accelerometer */
    uint8_t accel_mode_user;

    /*! Accelerometer IIR filter order */
    uint8_t accel_filter_order;

};

/*! @brief Structure holding alternate accelerometer configuration (non-legacy) */
struct bmi423_accel_config_alternate
{
    /*! Output data rate of the accelerometer */
    uint8_t accel_output_data_rate_alternate;

    /*! Range of the accelerometer */
    uint8_t accel_range_alternate;

    /*! Bandwidth of the accelerometer */
    uint8_t accel_bandwidth_alternate;

    /*! Number of samples to be averaged */
    uint8_t accel_sample_average_number_alternate;

    /*! Mode of the accelerometer */
    uint8_t accel_mode_alternate;

};

/*! @brief Structure holding alternate accelerometer configuration */
struct bmi423_accel_config_legacy_alternate
{
    /*! Output data rate of the accelerometer */
    uint8_t accel_output_data_rate_alternate;

    /*! Range of the accelerometer */
    uint8_t accel_range_alternate;

    /*! Bandwidth of the accelerometer */
    uint8_t accel_bandwidth_alternate;

    /*! Number of samples to be averaged */
    uint8_t accel_sample_average_number_alternate;

    /*! Mode of the accelerometer */
    uint8_t accel_mode_alternate;

};

/*! @brief Structure holding output data rate of the accelerometer */
struct bmi423_accel_output_data_rate
{
    /*! Output data rate of the accelerometer */
    uint8_t accel_output_data_rate_user;

    /*! Output data rate of the accelerometer */
    uint8_t accel_output_data_rate_alternate;

};

/*! @brief Structure holding range of the accelerometer (non-legacy mode) */
struct bmi423_accel_range
{
    /*! Range of the accelerometer (non-legacy mode) */
    uint8_t accel_range_user;

    /*! Range of the accelerometer */
    uint8_t accel_range_alternate;

};

/*! @brief Structure holding range of the accelerometer (legacy mode) */
struct bmi423_accel_range_legacy
{
    /*! Range of the accelerometer (legacy mode) */
    uint8_t accel_range_legacy_user;

    /*! Range of the accelerometer (legacy mode) */
    uint8_t accel_range_legacy_alternate;

};

/*! @brief Structure holding bandwidth of the accelerometer */
struct bmi423_accel_bandwidth
{
    /*! Bandwidth of the accelerometer */
    uint8_t accel_bandwidth_user;

    /*! Bandwidth of the accelerometer */
    uint8_t accel_bandwidth_alternate;

};

/*! @brief Structure holding number of samples to be averaged of the accelerometer */
struct bmi423_accel_sample_average_number
{
    /*! Number of samples to be averaged */
    uint8_t accel_sample_average_number_user;

    /*! Number of samples to be averaged */
    uint8_t accel_sample_average_number_alternate;

};

/*! @brief Structure holding mode of the accelerometer */
struct bmi423_accel_mode
{
    /*! Mode of the accelerometer */
    uint8_t accel_mode_user;

    /*! Mode of the accelerometer */
    uint8_t accel_mode_alternate;

};

/*! @brief Structure holding acceleration in x-, y-, and z-Axis */
struct bmi423_accel_data
{
    /*! Acceleration in the x-axis */
    int32_t accel_data_x;

    /*! Acceleration in the y-axis */
    int32_t accel_data_y;

    /*! Acceleration in the z-axis */
    int32_t accel_data_z;

};

/*! @brief Structure holding acceleration in x-, y-, and z-Axis */
struct bmi423_accel_data_sat_flag
{
    /*! Acceleration in the x-axis */
    int32_t accel_data_x;

    /*! Saturation flag for the x-axis */
    uint8_t acc_sat_flag_x;

    /*! Acceleration in the y-axis */
    int32_t accel_data_y;

    /*! Saturation flag for the y-axis */
    uint8_t acc_sat_flag_y;

    /*! Acceleration in the z-axis */
    int32_t accel_data_z;

    /*! Saturation flag for the z-axis */
    uint8_t acc_sat_flag_z;

};

/*! @brief Structure holding acceleration in x-, y-, and z-Axis, compact 24 bit */
struct bmi423_accel_data_compact
{
    /*! Acceleration in the x-axis */
    int32_t accel_data_compact_x;

    /*! Acceleration in the y-axis */
    int32_t accel_data_compact_y;

    /*! Acceleration in the z-axis */
    int32_t accel_data_compact_z;

};

/*! @brief Structure holding legacy acceleration in x-, y-, and z-Axis */
struct bmi423_accel_data_legacy
{
    /*! Legacy acceleration in the x-axis */
    int16_t accel_data_legacy_x;

    /*! Legacy acceleration in the y-axis */
    int16_t accel_data_legacy_y;

    /*! Legacy acceleration in the z-axis */
    int16_t accel_data_legacy_z;

};

/*! @brief Structure holding accelerometer offset parameter for ±32 g range */
struct bmi423_accel_offset_32g
{
    /*! Accelerometer offset parameter in the x-axis for ±32 g range */
    int8_t accel_offset_x_32g;

    /*! Accelerometer offset parameter in the y-axis for ±32 g range */
    int8_t accel_offset_y_32g;

    /*! Accelerometer offset parameter in the z-axis for ±32 g range */
    int8_t accel_offset_z_32g;

};

/*! @brief Structure holding accelerometer offset parameter for ±8 g range */
struct bmi423_accel_offset_8g
{
    /*! Accelerometer offset parameter in the x-axis for ±8 g range */
    int8_t accel_offset_x_8g;

    /*! Accelerometer offset parameter in the y-axis for ±8 g range */
    int8_t accel_offset_y_8g;

    /*! Accelerometer offset parameter in the z-axis for ±8 g range */
    int8_t accel_offset_z_8g;

};

/*! @brief Structure holding temperature independent gain correction for accelerometer */
struct bmi423_accel_gain_correction_s0
{
    /*! Temperature independent gain correction in x-axis for accelerometer */
    int8_t accel_gain_correction_s0_x;

    /*! Temperature independent gain correction in y-axis for accelerometer */
    int8_t accel_gain_correction_s0_y;

    /*! Temperature independent gain correction in z-axis for accelerometer */
    int8_t accel_gain_correction_s0_z;

};

/*! @brief Structure holding rate filter configuration */
struct bmi423_rate_filter_config
{
    /*! Rate IIR filter order */
    uint8_t rate_filter_order;

    /*! Set rate saturation */
    uint8_t rate_saturation_ctrl;

};

/*! @brief Structure holding user rate configuration (non-legacy mode) */
struct bmi423_rate_config_user
{
    /*! Output data rate of the rate */
    uint8_t rate_output_data_rate_user;

    /*! Range of the rate (non-legacy mode) */
    uint8_t rate_range_user;

    /*! Bandwidth of the rate */
    uint8_t rate_bandwidth_user;

    /*! Number of samples to be averaged */
    uint8_t rate_sample_average_number_user;

    /*! Mode of the rate */
    uint8_t rate_mode_user;

    /*! Rate IIR filter order */
    uint8_t rate_filter_order;

    /*! Rate saturation flag enable */
    uint8_t rate_sat_flag_en;

};

/*! @brief Structure holding user rate configuration (legacy mode) */
struct bmi423_rate_config_legacy_user
{
    /*! Output data rate of the rate */
    uint8_t rate_output_data_rate_user;

    /*! Range of the rate (legacy mode) */
    uint8_t rate_range_legacy_user;

    /*! Bandwidth of the rate */
    uint8_t rate_bandwidth_user;

    /*! Number of samples to be averaged */
    uint8_t rate_sample_average_number_user;

    /*! Mode of the rate */
    uint8_t rate_mode_user;

    /*! Rate IIR filter order */
    uint8_t rate_filter_order;

};

/*! @brief Structure holding alternate accelerometer configuration (non-legacy mode) */
struct bmi423_rate_config_alternate
{
    /*! Output data rate of the rate */
    uint8_t rate_output_data_rate_alternate;

    /*! Range of the rate (non-legacy mode) */
    uint8_t rate_range_alternate;

    /*! Bandwidth of the rate */
    uint8_t rate_bandwidth_alternate;

    /*! Number of samples to be averaged */
    uint8_t rate_sample_average_number_alternate;

    /*! Mode of the rate */
    uint8_t rate_mode_alternate;

};

/*! @brief Structure holding alternate accelerometer configuration (legacy mode) */
struct bmi423_rate_config_legacy_alternate
{
    /*! Output data rate of the rate */
    uint8_t rate_output_data_rate_alternate;

    /*! Range of the rate (legacy mode) */
    uint8_t rate_range_legacy_alternate;

    /*! Bandwidth of the rate */
    uint8_t rate_bandwidth_alternate;

    /*! Number of samples to be averaged */
    uint8_t rate_sample_average_number_alternate;

    /*! Mode of the rate */
    uint8_t rate_mode_alternate;

};

/*! @brief Structure holding output data rate of the rate */
struct bmi423_rate_output_data_rate
{
    /*! Output data rate of the rate */
    uint8_t rate_output_data_rate_user;

    /*! Output data rate of the rate */
    uint8_t rate_output_data_rate_alternate;

};

/*! @brief Structure holding range of the rate (non-legacy mode) */
struct bmi423_rate_range
{
    /*! Range of the rate (non-legacy mode) */
    uint8_t rate_range_user;

    /*! Range of the rate (non-legacy mode) */
    uint8_t rate_range_alternate;

};

/*! @brief Structure holding range of the rate (legacy mode) */
struct bmi423_rate_range_legacy
{
    /*! Range of the rate (legacy mode) */
    uint8_t rate_range_legacy_user;

    /*! Range of the rate (legacy mode) */
    uint8_t rate_range_legacy_alternate;

};

/*! @brief Structure holding bandwidth of the rate */
struct bmi423_rate_bandwidth
{
    /*! Bandwidth of the rate */
    uint8_t rate_bandwidth_user;

    /*! Bandwidth of the rate */
    uint8_t rate_bandwidth_alternate;

};

/*! @brief Structure holding number of samples to be averaged of the rate */
struct bmi423_rate_sample_average_number
{
    /*! Number of samples to be averaged */
    uint8_t rate_sample_average_number_user;

    /*! Number of samples to be averaged */
    uint8_t rate_sample_average_number_alternate;

};

/*! @brief Structure holding mode of the rate */
struct bmi423_rate_mode
{
    /*! Mode of the rate */
    uint8_t rate_mode_user;

    /*! Mode of the rate */
    uint8_t rate_mode_alternate;

};

/*! @brief Structure holding rate data in x-, y-, and z-Axis */
struct bmi423_rate_data
{
    /*! Rate data in the x-axis */
    int32_t rate_data_x;

    /*! Rate data in the y-axis */
    int32_t rate_data_y;

    /*! Rate data in the z-axis */
    int32_t rate_data_z;

};

/*! @brief Structure holding rate data in x-, y-, and z-Axis with saturation flags enabled */
struct bmi423_rate_data_sat_flag
{
    /*! Rate data in the x-axis */
    int32_t rate_data_x;

    /*! Saturation flag for the x-axis */
    uint8_t rate_sat_flag_x;

    /*! Rate data in the y-axis */
    int32_t rate_data_y;

    /*! Saturation flag for the y-axis */
    uint8_t rate_sat_flag_y;

    /*! Rate data in the z-axis */
    int32_t rate_data_z;

    /*! Saturation flag for the z-axis */
    uint8_t rate_sat_flag_z;

};

/*! @brief Structure holding rate data in x-, y-, and z-Axis, compact 24 bit. */
struct bmi423_rate_data_compact
{
    /*! Rate data in the x-axis */
    int32_t rate_data_compact_x;

    /*! Rate data in the y-axis */
    int32_t rate_data_compact_y;

    /*! Rate data in the z-axis */
    int32_t rate_data_compact_z;

};

/*! @brief Structure holding rate data in x-, y-, and z-Axis */
struct bmi423_rate_data_legacy
{
    /*! Legacy rate data in the x-axis */
    int16_t rate_data_legacy_x;

    /*! Legacy rate data in the y-axis */
    int16_t rate_data_legacy_y;

    /*! Legacy rate data in the z-axis */
    int16_t rate_data_legacy_z;

};

/*! @brief Structure holding rate offset parameter */
struct bmi423_rate_offset
{
    /*! Rate offset parameter in the x-axis */
    int8_t rate_offset_x;

    /*! Rate offset parameter in the y-axis */
    int8_t rate_offset_y;

    /*! Rate offset parameter in the z-axis */
    int8_t rate_offset_z;

};

/*! @brief Structure holding temperature independent gain correction for rate */
struct bmi423_rate_gain_correction_s0
{
    /*! Temperature independent gain correction in x-axis for rate */
    int8_t rate_gain_correction_s0_x;

    /*! Temperature independent gain correction in y-axis for rate */
    int8_t rate_gain_correction_s0_y;

    /*! Temperature independent gain correction in z-axis for rate */
    int8_t rate_gain_correction_s0_z;

};

/*! @brief Structure holding inertial data */
struct bmi423_inertial_data
{
    /*! Acceleration in the x-axis */
    int32_t accel_data_x;

    /*! Acceleration in the y-axis */
    int32_t accel_data_y;

    /*! Acceleration in the z-axis */
    int32_t accel_data_z;

    /*! Rate data in the x-axis */
    int32_t rate_data_x;

    /*! Rate data in the y-axis */
    int32_t rate_data_y;

    /*! Rate data in the z-axis */
    int32_t rate_data_z;

};

/*! @brief Structure holding legacy inertial data */
struct bmi423_inertial_data_legacy
{
    /*! Legacy acceleration in the x-axis */
    int16_t accel_data_legacy_x;

    /*! Legacy acceleration in the y-axis */
    int16_t accel_data_legacy_y;

    /*! Legacy acceleration in the z-axis */
    int16_t accel_data_legacy_z;

    /*! Legacy rate data in the x-axis */
    int16_t rate_data_legacy_x;

    /*! Legacy rate data in the y-axis */
    int16_t rate_data_legacy_y;

    /*! Legacy rate data in the z-axis */
    int16_t rate_data_legacy_z;

};

/*! @brief Structure holding filter configuration for both accelerometer and rate */
struct bmi423_filter_config
{
    /*! Accelerometer IIR filter order */
    uint8_t accel_filter_order;

    /*! Set accelerometer saturation */
    uint8_t accel_saturation_ctrl;

    /*! Rate IIR filter order */
    uint8_t rate_filter_order;

    /*! Set rate saturation */
    uint8_t rate_saturation_ctrl;

};

/*! @brief Structure holding alternate filter configuration for both accelerometer and rate */
struct bmi423_filter_config_alternate
{
    /*! Alternate accelerometer IIR filter order */
    uint8_t accel_filter_order_alternate;

    /*! Alternate rate IIR filter order */
    uint8_t rate_filter_order_alternate;

};

/*! @brief Structure holding enable or disable the possibility to switch to the alternate config for accelerometer and
 * rate */
struct bmi423_alternate_config
{
    /*! Control the possibility to switch to the alternate configuration for accelerometer. */
    uint8_t accel_alternate_config_ctrl;

    /*! Control the possibility to switch to the alternate configuration for rate. */
    uint8_t rate_alternate_config_ctrl;

};

/*! @brief Structure holding */
struct bmi423_alternate_status
{
    /*! Whether the accelerometer config is set to user or alternate configuration */
    uint8_t accel_config_status;

    /*! Whether the rate config is set to user or alternate configuration */
    uint8_t rate_config_status;

};

/*! @brief Structure holding control the DMA transaction */
struct bmi423_dma_ctrl
{
    /*! Command to initialize a read, or write or terminate a DMA transaction */
    uint8_t dma_command;

    /*! Set the dma start address */
    uint16_t dma_start_address;

};

/*! @brief Structure holding accel and rate data in x-, y-, and z-Axis */
struct bmi423_imu_data
{
    /*! Rate data in the x-axis */
    int32_t rate_data_x;

    /*! Rate data in the y-axis */
    int32_t rate_data_y;

    /*! Rate data in the z-axis */
    int32_t rate_data_z;

    /*! Acceleration in the x-axis */
    int32_t accel_data_x;

    /*! Acceleration in the y-axis */
    int32_t accel_data_y;

    /*! Acceleration in the z-axis */
    int32_t accel_data_z;

};

/*! @brief Structure holding accel and rate data in x-, y-, and z-Axis plus sensor time */
struct bmi423_imu_time_data
{
    /*! Sensor time */
    uint32_t sensor_time;

    /*! Rate data in the x-axis */
    int32_t rate_data_x;

    /*! Rate data in the y-axis */
    int32_t rate_data_y;

    /*! Rate data in the z-axis */
    int32_t rate_data_z;

    /*! Acceleration in the x-axis */
    int32_t accel_data_x;

    /*! Acceleration in the y-axis */
    int32_t accel_data_y;

    /*! Acceleration in the z-axis */
    int32_t accel_data_z;

    /*! Temperature data */
    int16_t temp_data;

};

/*! @brief Structure holding acceleration in x-, y-, and z-Axis with saturation flags */
struct bmi423_imu_data_sat_flag
{
    /*! Acceleration in the x-axis */
    int32_t accel_data_x;

    /*! Saturation flag for the x-axis */
    uint8_t acc_sat_flag_x;

    /*! Acceleration in the y-axis */
    int32_t accel_data_y;

    /*! Saturation flag for the y-axis */
    uint8_t acc_sat_flag_y;

    /*! Acceleration in the z-axis */
    int32_t accel_data_z;

    /*! Saturation flag for the z-axis */
    uint8_t acc_sat_flag_z;

    /*! Rate data in the x-axis */
    int32_t rate_data_x;

    /*! Saturation flag for the x-axis */
    uint8_t rate_sat_flag_x;

    /*! Rate data in the y-axis */
    int32_t rate_data_y;

    /*! Saturation flag for the y-axis */
    uint8_t rate_sat_flag_y;

    /*! Rate data in the z-axis */
    int32_t rate_data_z;

    /*! Saturation flag for the z-axis */
    uint8_t rate_sat_flag_z;

};

/*! @brief Structure holding acceleration in x-, y-, and z-Axis with saturation flags */
struct bmi423_imu_time_data_sat_flag
{
    /*! Acceleration in the x-axis */
    int32_t accel_data_x;

    /*! Saturation flag for the x-axis */
    uint8_t acc_sat_flag_x;

    /*! Acceleration in the y-axis */
    int32_t accel_data_y;

    /*! Saturation flag for the y-axis */
    uint8_t acc_sat_flag_y;

    /*! Acceleration in the z-axis */
    int32_t accel_data_z;

    /*! Saturation flag for the z-axis */
    uint8_t acc_sat_flag_z;

    /*! Rate data in the x-axis */
    int32_t rate_data_x;

    /*! Saturation flag for the x-axis */
    uint8_t rate_sat_flag_x;

    /*! Rate data in the y-axis */
    int32_t rate_data_y;

    /*! Saturation flag for the y-axis */
    uint8_t rate_sat_flag_y;

    /*! Rate data in the z-axis */
    int32_t rate_data_z;

    /*! Saturation flag for the z-axis */
    uint8_t rate_sat_flag_z;

    /*! Sensor time */
    uint32_t sensor_time;

};

/*! @brief Structure holding accel and rate legacy data in x-, y-, and z-Axis */
struct bmi423_imu_legacy_data
{
    /*! Legacy rate data in the x-axis */
    int16_t rate_data_legacy_x;

    /*! Legacy rate data in the y-axis */
    int16_t rate_data_legacy_y;

    /*! Legacy rate data in the z-axis */
    int16_t rate_data_legacy_z;

    /*! Legacy acceleration in the x-axis */
    int16_t accel_data_legacy_x;

    /*! Legacy acceleration in the y-axis */
    int16_t accel_data_legacy_y;

    /*! Legacy acceleration in the z-axis */
    int16_t accel_data_legacy_z;

};

/*! @brief Structure holding accel and rate legacy data in x-, y-, and z-Axis plus sensor time */
struct bmi423_imu_time_legacy_data
{
    /*! Legacy sensor time */
    uint32_t sensor_time_legacy;

    /*! Legacy rate data in the x-axis */
    int16_t rate_data_legacy_x;

    /*! Legacy rate data in the y-axis */
    int16_t rate_data_legacy_y;

    /*! Legacy rate data in the z-axis */
    int16_t rate_data_legacy_z;

    /*! Legacy acceleration in the x-axis */
    int16_t accel_data_legacy_x;

    /*! Legacy acceleration in the y-axis */
    int16_t accel_data_legacy_y;

    /*! Legacy acceleration in the z-axis */
    int16_t accel_data_legacy_z;

};

/*! @brief Structure holding control generic interrupts */
struct bmi423_generic_interrupts_ctrl
{
    /*! Control generic interrupt 1 */
    uint8_t generic_interrupt_1_ctrl;

    /*! Control generic interrupt 2 */
    uint8_t generic_interrupt_2_ctrl;

    /*! Control generic interrupt 3 */
    uint8_t generic_interrupt_3_ctrl;

    /*! Control generic interrupt 4 */
    uint8_t generic_interrupt_4_ctrl;

};

/*! @brief Structure holding control tapping */
struct bmi423_tapping_ctrl
{
    /*! Control single tap */
    uint8_t single_tap_ctrl;

    /*! Control double tap */
    uint8_t double_tap_ctrl;

    /*! Control triple tap */
    uint8_t triple_tap_ctrl;

};

/*! @brief Structure holding status of the generic interrupts */
struct bmi423_generic_interrupts_status
{
    /*! Status of generic interrupt 1 */
    uint8_t generic_interrupt_1_status;

    /*! Status of generic interrupt 2 */
    uint8_t generic_interrupt_2_status;

    /*! Status of generic interrupt 3 */
    uint8_t generic_interrupt_3_status;

    /*! Status of generic interrupt 4 */
    uint8_t generic_interrupt_4_status;

};

/*! @brief Structure holding status of tapping */
struct bmi423_tapping_status
{
    /*! Status of single tap */
    uint8_t single_tap_status;

    /*! Status of double tap */
    uint8_t double_tap_status;

    /*! Status of triple tap */
    uint8_t triple_tap_status;

};

/******************************************************************************/
/********************** Function prototype declarations ***********************/
/******************************************************************************/

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_error bmi423_get_error
 * \code
 * int8_t bmi423_get_error(struct bmi423_error *error, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the sensor errors
 *
 * @param[out] error : Sensor errors
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_error(struct bmi423_error *error, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_interrupt_mode bmi423_get_interrupt_mode
 * \code
 * int8_t bmi423_get_interrupt_mode(struct bmi423_interrupt_mode *interrupt_mode, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt output mode
 *
 * @param[out] interrupt_mode : Interrupt output mode
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_interrupt_mode(struct bmi423_interrupt_mode *interrupt_mode, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_interrupt_mode bmi423_set_interrupt_mode
 * \code
 * int8_t bmi423_set_interrupt_mode(const struct bmi423_interrupt_mode *interrupt_mode, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt output mode
 *
 * @param[out] interrupt_mode : Interrupt output mode
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_interrupt_mode(const struct bmi423_interrupt_mode *interrupt_mode, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_interrupt_level bmi423_get_interrupt_level
 * \code
 * int8_t bmi423_get_interrupt_level(struct bmi423_interrupt_level *interrupt_level, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt output level
 *
 * @param[out] interrupt_level : Interrupt output level
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_interrupt_level(struct bmi423_interrupt_level *interrupt_level, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_interrupt_level bmi423_set_interrupt_level
 * \code
 * int8_t bmi423_set_interrupt_level(const struct bmi423_interrupt_level *interrupt_level, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt output level
 *
 * @param[out] interrupt_level : Interrupt output level
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_interrupt_level(const struct bmi423_interrupt_level *interrupt_level, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_interrupt_out_drive bmi423_get_interrupt_out_drive
 * \code
 * int8_t bmi423_get_interrupt_out_drive(struct bmi423_interrupt_out_drive *interrupt_out_drive, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt output drive
 *
 * @param[out] interrupt_out_drive : Interrupt output drive
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_interrupt_out_drive(struct bmi423_interrupt_out_drive *interrupt_out_drive, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_interrupt_out_drive bmi423_set_interrupt_out_drive
 * \code
 * int8_t bmi423_set_interrupt_out_drive(const struct bmi423_interrupt_out_drive *interrupt_out_drive, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt output drive
 *
 * @param[out] interrupt_out_drive : Interrupt output drive
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_interrupt_out_drive(const struct bmi423_interrupt_out_drive *interrupt_out_drive,
                                      struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_interrupt_out_en bmi423_get_interrupt_out_en
 * \code
 * int8_t bmi423_get_interrupt_out_en(struct bmi423_interrupt_out_en *interrupt_out_en, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt output enable
 *
 * @param[out] interrupt_out_en : Interrupt output enable
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_interrupt_out_en(struct bmi423_interrupt_out_en *interrupt_out_en, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_interrupt_out_en bmi423_set_interrupt_out_en
 * \code
 * int8_t bmi423_set_interrupt_out_en(const struct bmi423_interrupt_out_en *interrupt_out_en, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt output enable
 *
 * @param[out] interrupt_out_en : Interrupt output enable
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_interrupt_out_en(const struct bmi423_interrupt_out_en *interrupt_out_en, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_interrupt_config bmi423_get_interrupt_config
 * \code
 * int8_t bmi423_get_interrupt_config(struct bmi423_interrupt_config_types *config, uint8_t idr_count, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt configuration
 *
 * @param[out] interrupt_config : Interrupt configuration
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_interrupt_config(struct bmi423_interrupt_config_types *config,
                                   uint8_t idr_count,
                                   struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_interrupt_config bmi423_set_interrupt_config
 * \code
 * int8_t bmi423_set_interrupt_config(const struct bmi423_interrupt_config_types *config, uint8_t idr_count, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt configuration
 *
 * @param[out] interrupt_config : Interrupt configuration
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_interrupt_config(const struct bmi423_interrupt_config_types *config,
                                   uint8_t idr_count,
                                   struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_filter_config bmi423_get_accel_filter_config
 * \code
 * int8_t bmi423_get_accel_filter_config(struct bmi423_accel_filter_config *accel_filter_config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer filter configuration
 *
 * @param[out] accel_filter_config : Accelerometer filter configuration
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_filter_config(struct bmi423_accel_filter_config *accel_filter_config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_filter_config bmi423_set_accel_filter_config
 * \code
 * int8_t bmi423_set_accel_filter_config(const struct bmi423_accel_filter_config *accel_filter_config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer filter configuration
 *
 * @param[out] accel_filter_config : Accelerometer filter configuration
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_filter_config(const struct bmi423_accel_filter_config *accel_filter_config,
                                      struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_config_user bmi423_get_accel_config_user
 * \code
 * int8_t bmi423_get_accel_config_user(struct bmi423_accel_config_user *accel_config_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the user accelerometer configuration (non-legacy mode)
 *
 * @param[out] accel_config_user : User accelerometer configuration (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_config_user(struct bmi423_accel_config_user *accel_config_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_config_user bmi423_set_accel_config_user
 * \code
 * int8_t bmi423_set_accel_config_user(const struct bmi423_accel_config_user *accel_config_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the user accelerometer configuration (non-legacy mode)
 *
 * @param[out] accel_config_user : User accelerometer configuration (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_config_user(const struct bmi423_accel_config_user *accel_config_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_config_legacy_user bmi423_get_accel_config_legacy_user
 * \code
 * int8_t bmi423_get_accel_config_legacy_user(struct bmi423_accel_config_legacy_user *accel_config_legacy_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the user accelerometer configuration (legacy mode)
 *
 * @param[out] accel_config_legacy_user : User accelerometer configuration (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_config_legacy_user(struct bmi423_accel_config_legacy_user *accel_config_legacy_user,
                                           struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_config_legacy_user bmi423_set_accel_config_legacy_user
 * \code
 * int8_t bmi423_set_accel_config_legacy_user(const struct bmi423_accel_config_legacy_user *accel_config_legacy_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the user accelerometer configuration (legacy mode)
 *
 * @param[out] accel_config_legacy_user : User accelerometer configuration (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_config_legacy_user(const struct bmi423_accel_config_legacy_user *accel_config_legacy_user,
                                           struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_config_alternate bmi423_get_accel_config_alternate
 * \code
 * int8_t bmi423_get_accel_config_alternate(struct bmi423_accel_config_alternate *accel_config_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the alternate accelerometer configuration (non-legacy)
 *
 * @param[out] accel_config_alternate : Alternate accelerometer configuration (non-legacy)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_config_alternate(struct bmi423_accel_config_alternate *accel_config_alternate,
                                         struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_config_alternate bmi423_set_accel_config_alternate
 * \code
 * int8_t bmi423_set_accel_config_alternate(const struct bmi423_accel_config_alternate *accel_config_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the alternate accelerometer configuration (non-legacy)
 *
 * @param[out] accel_config_alternate : Alternate accelerometer configuration (non-legacy)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_config_alternate(const struct bmi423_accel_config_alternate *accel_config_alternate,
                                         struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_config_legacy_alternate bmi423_get_accel_config_legacy_alternate
 * \code
 * int8_t bmi423_get_accel_config_legacy_alternate(struct bmi423_accel_config_legacy_alternate *accel_config_legacy_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the alternate accelerometer configuration
 *
 * @param[out] accel_config_legacy_alternate : Alternate accelerometer configuration
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_config_legacy_alternate(
    struct bmi423_accel_config_legacy_alternate *accel_config_legacy_alternate,
    struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_config_legacy_alternate bmi423_set_accel_config_legacy_alternate
 * \code
 * int8_t bmi423_set_accel_config_legacy_alternate(const struct bmi423_accel_config_legacy_alternate *accel_config_legacy_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the alternate accelerometer configuration
 *
 * @param[out] accel_config_legacy_alternate : Alternate accelerometer configuration
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_config_legacy_alternate(
    const struct bmi423_accel_config_legacy_alternate *accel_config_legacy_alternate,
    struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_output_data_rate bmi423_get_accel_output_data_rate
 * \code
 * int8_t bmi423_get_accel_output_data_rate(struct bmi423_accel_output_data_rate *accel_output_data_rate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the output data rate of the accelerometer
 *
 * @param[out] accel_output_data_rate : Output data rate of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_output_data_rate(struct bmi423_accel_output_data_rate *accel_output_data_rate,
                                         struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_output_data_rate bmi423_set_accel_output_data_rate
 * \code
 * int8_t bmi423_set_accel_output_data_rate(const struct bmi423_accel_output_data_rate *accel_output_data_rate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the output data rate of the accelerometer
 *
 * @param[out] accel_output_data_rate : Output data rate of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_output_data_rate(const struct bmi423_accel_output_data_rate *accel_output_data_rate,
                                         struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_range bmi423_get_accel_range
 * \code
 * int8_t bmi423_get_accel_range(struct bmi423_accel_range *accel_range, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the range of the accelerometer (non-legacy mode)
 *
 * @param[out] accel_range : Range of the accelerometer (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_range(struct bmi423_accel_range *accel_range, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_range bmi423_set_accel_range
 * \code
 * int8_t bmi423_set_accel_range(const struct bmi423_accel_range *accel_range, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the range of the accelerometer (non-legacy mode)
 *
 * @param[out] accel_range : Range of the accelerometer (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_range(const struct bmi423_accel_range *accel_range, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_range_legacy bmi423_get_accel_range_legacy
 * \code
 * int8_t bmi423_get_accel_range_legacy(struct bmi423_accel_range_legacy *accel_range_legacy, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the range of the accelerometer (legacy mode)
 *
 * @param[out] accel_range_legacy : Range of the accelerometer (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_range_legacy(struct bmi423_accel_range_legacy *accel_range_legacy, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_range_legacy bmi423_set_accel_range_legacy
 * \code
 * int8_t bmi423_set_accel_range_legacy(const struct bmi423_accel_range_legacy *accel_range_legacy, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the range of the accelerometer (legacy mode)
 *
 * @param[out] accel_range_legacy : Range of the accelerometer (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_range_legacy(const struct bmi423_accel_range_legacy *accel_range_legacy,
                                     struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_bandwidth bmi423_get_accel_bandwidth
 * \code
 * int8_t bmi423_get_accel_bandwidth(struct bmi423_accel_bandwidth *accel_bandwidth, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the bandwidth of the accelerometer
 *
 * @param[out] accel_bandwidth : Bandwidth of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_bandwidth(struct bmi423_accel_bandwidth *accel_bandwidth, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_bandwidth bmi423_set_accel_bandwidth
 * \code
 * int8_t bmi423_set_accel_bandwidth(const struct bmi423_accel_bandwidth *accel_bandwidth, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the bandwidth of the accelerometer
 *
 * @param[out] accel_bandwidth : Bandwidth of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_bandwidth(const struct bmi423_accel_bandwidth *accel_bandwidth, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_sample_average_number bmi423_get_accel_sample_average_number
 * \code
 * int8_t bmi423_get_accel_sample_average_number(struct bmi423_accel_sample_average_number *accel_sample_average_number, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the number of samples to be averaged of the accelerometer
 *
 * @param[out] accel_sample_average_number : Number of samples to be averaged of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_sample_average_number(struct bmi423_accel_sample_average_number *accel_sample_average_number,
                                              struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_sample_average_number bmi423_set_accel_sample_average_number
 * \code
 * int8_t bmi423_set_accel_sample_average_number(const struct bmi423_accel_sample_average_number *accel_sample_average_number, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the number of samples to be averaged of the accelerometer
 *
 * @param[out] accel_sample_average_number : Number of samples to be averaged of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_sample_average_number(
    const struct bmi423_accel_sample_average_number *accel_sample_average_number,
    struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_mode bmi423_get_accel_mode
 * \code
 * int8_t bmi423_get_accel_mode(struct bmi423_accel_mode *accel_mode, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the mode of the accelerometer
 *
 * @param[out] accel_mode : Mode of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_mode(struct bmi423_accel_mode *accel_mode, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_mode bmi423_set_accel_mode
 * \code
 * int8_t bmi423_set_accel_mode(const struct bmi423_accel_mode *accel_mode, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the mode of the accelerometer
 *
 * @param[out] accel_mode : Mode of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_mode(const struct bmi423_accel_mode *accel_mode, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_config bmi423_get_accel_config
 * \code
 * int8_t bmi423_get_accel_config(struct bmi423_accel_config_types *config, uint8_t idr_count, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer configuration (non-legacy mode)
 *
 * @param[out] accel_config : Accelerometer configuration (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_config(struct bmi423_accel_config_types *config, uint8_t idr_count, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_config bmi423_set_accel_config
 * \code
 * int8_t bmi423_set_accel_config(const struct bmi423_accel_config_types *config, uint8_t idr_count, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer configuration (non-legacy mode)
 *
 * @param[out] accel_config : Accelerometer configuration (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_config(const struct bmi423_accel_config_types *config, uint8_t idr_count,
                               struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_config_legacy bmi423_get_accel_config_legacy
 * \code
 * int8_t bmi423_get_accel_config_legacy(struct bmi423_accel_config_legacy_types *config, uint8_t idr_count, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer configuration (legacy mode)
 *
 * @param[out] accel_config_legacy : Accelerometer configuration (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_config_legacy(struct bmi423_accel_config_legacy_types *config,
                                      uint8_t idr_count,
                                      struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_config_legacy bmi423_set_accel_config_legacy
 * \code
 * int8_t bmi423_set_accel_config_legacy(const struct bmi423_accel_config_legacy_types *config, uint8_t idr_count, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer configuration (legacy mode)
 *
 * @param[out] accel_config_legacy : Accelerometer configuration (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_config_legacy(const struct bmi423_accel_config_legacy_types *config,
                                      uint8_t idr_count,
                                      struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_data bmi423_get_accel_data
 * \code
 * int8_t bmi423_get_accel_data(struct bmi423_accel_data *accel_data, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in x-, y-, and z-Axis
 *
 * @param[out] accel_data : Acceleration in x-, y-, and z-Axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_data(struct bmi423_accel_data *accel_data, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_data bmi423_get_accel_data_sat_flag_en
 * \code
 * int8_t bmi423_get_accel_data_sat_flag_en(struct bmi423_accel_data_sat_flag *accel_data_sat_flag, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in x-, y-, and z-Axis along with saturation flags
 *
 * @param[out] accel_data_sat_flag : Acceleration in x-, y-, and z-Axis along with saturation flags
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_data_sat_flag_en(struct bmi423_accel_data_sat_flag *accel_data_sat_flag,
                                         struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_data_compact bmi423_get_accel_data_compact
 * \code
 * int8_t bmi423_get_accel_data_compact(struct bmi423_accel_data_compact *accel_data_compact, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in x-, y-, and z-Axis, compact 24 bit
 *
 * @param[out] accel_data_compact : Acceleration in x-, y-, and z-Axis, compact 24 bit
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_data_compact(struct bmi423_accel_data_compact *accel_data_compact, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_data_legacy bmi423_get_accel_data_legacy
 * \code
 * int8_t bmi423_get_accel_data_legacy(struct bmi423_accel_data_legacy *accel_data_legacy, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the legacy acceleration in x-, y-, and z-Axis
 *
 * @param[out] accel_data_legacy : Legacy acceleration in x-, y-, and z-Axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_data_legacy(struct bmi423_accel_data_legacy *accel_data_legacy, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_offset_32g bmi423_get_accel_offset_32g
 * \code
 * int8_t bmi423_get_accel_offset_32g(struct bmi423_accel_offset_32g *accel_offset_32g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset parameter for ±32 g range
 *
 * @param[out] accel_offset_32g : Accelerometer offset parameter for ±32 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_offset_32g(struct bmi423_accel_offset_32g *accel_offset_32g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_offset_32g bmi423_set_accel_offset_32g
 * \code
 * int8_t bmi423_set_accel_offset_32g(const struct bmi423_accel_offset_32g *accel_offset_32g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset parameter for ±32 g range
 *
 * @param[out] accel_offset_32g : Accelerometer offset parameter for ±32 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_offset_32g(const struct bmi423_accel_offset_32g *accel_offset_32g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_offset_8g bmi423_get_accel_offset_8g
 * \code
 * int8_t bmi423_get_accel_offset_8g(struct bmi423_accel_offset_8g *accel_offset_8g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset parameter for ±8 g range
 *
 * @param[out] accel_offset_8g : Accelerometer offset parameter for ±8 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_offset_8g(struct bmi423_accel_offset_8g *accel_offset_8g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_offset_8g bmi423_set_accel_offset_8g
 * \code
 * int8_t bmi423_set_accel_offset_8g(const struct bmi423_accel_offset_8g *accel_offset_8g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset parameter for ±8 g range
 *
 * @param[out] accel_offset_8g : Accelerometer offset parameter for ±8 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_offset_8g(const struct bmi423_accel_offset_8g *accel_offset_8g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_accel_gain_correction_s0 bmi423_get_accel_gain_correction_s0
 * \code
 * int8_t bmi423_get_accel_gain_correction_s0(struct bmi423_accel_gain_correction_s0 *accel_gain_correction_s0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the temperature independent gain correction for accelerometer
 *
 * @param[out] accel_gain_correction_s0 : Temperature independent gain correction for accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_accel_gain_correction_s0(struct bmi423_accel_gain_correction_s0 *accel_gain_correction_s0,
                                           struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_accel_gain_correction_s0 bmi423_set_accel_gain_correction_s0
 * \code
 * int8_t bmi423_set_accel_gain_correction_s0(const struct bmi423_accel_gain_correction_s0 *accel_gain_correction_s0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the temperature independent gain correction for accelerometer
 *
 * @param[out] accel_gain_correction_s0 : Temperature independent gain correction for accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_accel_gain_correction_s0(const struct bmi423_accel_gain_correction_s0 *accel_gain_correction_s0,
                                           struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_filter_config bmi423_get_rate_filter_config
 * \code
 * int8_t bmi423_get_rate_filter_config(struct bmi423_rate_filter_config *rate_filter_config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate filter configuration
 *
 * @param[out] rate_filter_config : Rate filter configuration
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_filter_config(struct bmi423_rate_filter_config *rate_filter_config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_filter_config bmi423_set_rate_filter_config
 * \code
 * int8_t bmi423_set_rate_filter_config(const struct bmi423_rate_filter_config *rate_filter_config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the rate filter configuration
 *
 * @param[out] rate_filter_config : Rate filter configuration
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_filter_config(const struct bmi423_rate_filter_config *rate_filter_config,
                                     struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_config_user bmi423_get_rate_config_user
 * \code
 * int8_t bmi423_get_rate_config_user(struct bmi423_rate_config_user *rate_config_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the user rate configuration (non-legacy mode)
 *
 * @param[out] rate_config_user : User rate configuration (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_config_user(struct bmi423_rate_config_user *rate_config_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_config_user bmi423_set_rate_config_user
 * \code
 * int8_t bmi423_set_rate_config_user(const struct bmi423_rate_config_user *rate_config_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the user rate configuration (non-legacy mode)
 *
 * @param[out] rate_config_user : User rate configuration (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_config_user(const struct bmi423_rate_config_user *rate_config_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_config_legacy_user bmi423_get_rate_config_legacy_user
 * \code
 * int8_t bmi423_get_rate_config_legacy_user(struct bmi423_rate_config_legacy_user *rate_config_legacy_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the user rate configuration (legacy mode)
 *
 * @param[out] rate_config_legacy_user : User rate configuration (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_config_legacy_user(struct bmi423_rate_config_legacy_user *rate_config_legacy_user,
                                          struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_config_legacy_user bmi423_set_rate_config_legacy_user
 * \code
 * int8_t bmi423_set_rate_config_legacy_user(const struct bmi423_rate_config_legacy_user *rate_config_legacy_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the user rate configuration (legacy mode)
 *
 * @param[out] rate_config_legacy_user : User rate configuration (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_config_legacy_user(const struct bmi423_rate_config_legacy_user *rate_config_legacy_user,
                                          struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_config_alternate bmi423_get_rate_config_alternate
 * \code
 * int8_t bmi423_get_rate_config_alternate(struct bmi423_rate_config_alternate *rate_config_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the alternate accelerometer configuration (non-legacy mode)
 *
 * @param[out] rate_config_alternate : Alternate accelerometer configuration (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_config_alternate(struct bmi423_rate_config_alternate *rate_config_alternate,
                                        struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_config_alternate bmi423_set_rate_config_alternate
 * \code
 * int8_t bmi423_set_rate_config_alternate(const struct bmi423_rate_config_alternate *rate_config_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the alternate accelerometer configuration (non-legacy mode)
 *
 * @param[out] rate_config_alternate : Alternate accelerometer configuration (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_config_alternate(const struct bmi423_rate_config_alternate *rate_config_alternate,
                                        struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_config_legacy_alternate bmi423_get_rate_config_legacy_alternate
 * \code
 * int8_t bmi423_get_rate_config_legacy_alternate(struct bmi423_rate_config_legacy_alternate *rate_config_legacy_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the alternate accelerometer configuration (legacy mode)
 *
 * @param[out] rate_config_legacy_alternate : Alternate accelerometer configuration (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_config_legacy_alternate(struct bmi423_rate_config_legacy_alternate *rate_config_legacy_alternate,
                                               struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_config_legacy_alternate bmi423_set_rate_config_legacy_alternate
 * \code
 * int8_t bmi423_set_rate_config_legacy_alternate(const struct bmi423_rate_config_legacy_alternate *rate_config_legacy_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the alternate accelerometer configuration (legacy mode)
 *
 * @param[out] rate_config_legacy_alternate : Alternate accelerometer configuration (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_config_legacy_alternate(
    const struct bmi423_rate_config_legacy_alternate *rate_config_legacy_alternate,
    struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_output_data_rate bmi423_get_rate_output_data_rate
 * \code
 * int8_t bmi423_get_rate_output_data_rate(struct bmi423_rate_output_data_rate *rate_output_data_rate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the output data rate of the rate
 *
 * @param[out] rate_output_data_rate : Output data rate of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_output_data_rate(struct bmi423_rate_output_data_rate *rate_output_data_rate,
                                        struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_output_data_rate bmi423_set_rate_output_data_rate
 * \code
 * int8_t bmi423_set_rate_output_data_rate(const struct bmi423_rate_output_data_rate *rate_output_data_rate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the output data rate of the rate
 *
 * @param[out] rate_output_data_rate : Output data rate of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_output_data_rate(const struct bmi423_rate_output_data_rate *rate_output_data_rate,
                                        struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_range bmi423_get_rate_range
 * \code
 * int8_t bmi423_get_rate_range(struct bmi423_rate_range *rate_range, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the range of the rate (non-legacy mode)
 *
 * @param[out] rate_range : Range of the rate (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_range(struct bmi423_rate_range *rate_range, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_range bmi423_set_rate_range
 * \code
 * int8_t bmi423_set_rate_range(const struct bmi423_rate_range *rate_range, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the range of the rate (non-legacy mode)
 *
 * @param[out] rate_range : Range of the rate (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_range(const struct bmi423_rate_range *rate_range, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_range_legacy bmi423_get_rate_range_legacy
 * \code
 * int8_t bmi423_get_rate_range_legacy(struct bmi423_rate_range_legacy *rate_range_legacy, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the range of the rate (legacy mode)
 *
 * @param[out] rate_range_legacy : Range of the rate (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_range_legacy(struct bmi423_rate_range_legacy *rate_range_legacy, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_range_legacy bmi423_set_rate_range_legacy
 * \code
 * int8_t bmi423_set_rate_range_legacy(const struct bmi423_rate_range_legacy *rate_range_legacy, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the range of the rate (legacy mode)
 *
 * @param[out] rate_range_legacy : Range of the rate (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_range_legacy(const struct bmi423_rate_range_legacy *rate_range_legacy, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_bandwidth bmi423_get_rate_bandwidth
 * \code
 * int8_t bmi423_get_rate_bandwidth(struct bmi423_rate_bandwidth *rate_bandwidth, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the bandwidth of the rate
 *
 * @param[out] rate_bandwidth : Bandwidth of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_bandwidth(struct bmi423_rate_bandwidth *rate_bandwidth, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_bandwidth bmi423_set_rate_bandwidth
 * \code
 * int8_t bmi423_set_rate_bandwidth(const struct bmi423_rate_bandwidth *rate_bandwidth, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the bandwidth of the rate
 *
 * @param[out] rate_bandwidth : Bandwidth of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_bandwidth(const struct bmi423_rate_bandwidth *rate_bandwidth, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_sample_average_number bmi423_get_rate_sample_average_number
 * \code
 * int8_t bmi423_get_rate_sample_average_number(struct bmi423_rate_sample_average_number *rate_sample_average_number, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the number of samples to be averaged of the rate
 *
 * @param[out] rate_sample_average_number : Number of samples to be averaged of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_sample_average_number(struct bmi423_rate_sample_average_number *rate_sample_average_number,
                                             struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_sample_average_number bmi423_set_rate_sample_average_number
 * \code
 * int8_t bmi423_set_rate_sample_average_number(const struct bmi423_rate_sample_average_number *rate_sample_average_number, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the number of samples to be averaged of the rate
 *
 * @param[out] rate_sample_average_number : Number of samples to be averaged of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_sample_average_number(const struct bmi423_rate_sample_average_number *rate_sample_average_number,
                                             struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_mode bmi423_get_rate_mode
 * \code
 * int8_t bmi423_get_rate_mode(struct bmi423_rate_mode *rate_mode, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the mode of the rate
 *
 * @param[out] rate_mode : Mode of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_mode(struct bmi423_rate_mode *rate_mode, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_mode bmi423_set_rate_mode
 * \code
 * int8_t bmi423_set_rate_mode(const struct bmi423_rate_mode *rate_mode, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the mode of the rate
 *
 * @param[out] rate_mode : Mode of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_mode(const struct bmi423_rate_mode *rate_mode, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_config bmi423_get_rate_config
 * \code
 * int8_t bmi423_get_rate_config(struct bmi423_rate_config_types *config, uint8_t idr_count, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate configuration (non-legacy mode)
 *
 * @param[out] rate_config : Rate configuration (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_config(struct bmi423_rate_config_types *config, uint8_t idr_count, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_config bmi423_set_rate_config
 * \code
 * int8_t bmi423_set_rate_config(const struct bmi423_rate_config_types *config, uint8_t idr_count, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the rate configuration (non-legacy mode)
 *
 * @param[out] rate_config : Rate configuration (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_config(const struct bmi423_rate_config_types *config, uint8_t idr_count, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_config_legacy bmi423_get_rate_config_legacy
 * \code
 * int8_t bmi423_get_rate_config_legacy(struct bmi423_rate_config_legacy_types *config, uint8_t idr_count, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate configuration (legacy mode)
 *
 * @param[out] rate_config_legacy : Rate configuration (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_config_legacy(struct bmi423_rate_config_legacy_types *config,
                                     uint8_t idr_count,
                                     struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_config_legacy bmi423_set_rate_config_legacy
 * \code
 * int8_t bmi423_set_rate_config_legacy(const struct bmi423_rate_config_legacy_types *config, uint8_t idr_count, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the rate configuration (legacy mode)
 *
 * @param[out] rate_config_legacy : Rate configuration (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_config_legacy(const struct bmi423_rate_config_legacy_types *config,
                                     uint8_t idr_count,
                                     struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_data bmi423_get_rate_data
 * \code
 * int8_t bmi423_get_rate_data(struct bmi423_rate_data *rate_data, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in x-, y-, and z-Axis
 *
 * @param[out] rate_data : Rate data in x-, y-, and z-Axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_data(struct bmi423_rate_data *rate_data, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_data bmi423_get_rate_data_sat_flag_en
 * \code
 * int8_t bmi423_get_rate_data_sat_flag_en(struct bmi423_rate_data_sat_flag *rate_data_sat_flag, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in x-, y-, and z-Axis along with saturation flags
 *
 * @param[out] rate_data_sat_flag : Rate data in x-, y-, and z-Axis along with saturation flags
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_data_sat_flag_en(struct bmi423_rate_data_sat_flag *rate_data_sat_flag, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_data_compact bmi423_get_rate_data_compact
 * \code
 * int8_t bmi423_get_rate_data_compact(struct bmi423_rate_data_compact *rate_data_compact, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in x-, y-, and z-Axis, compact 24 bit.
 *
 * @param[out] rate_data_compact : Rate data in x-, y-, and z-Axis, compact 24 bit.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_data_compact(struct bmi423_rate_data_compact *rate_data_compact, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_data_legacy bmi423_get_rate_data_legacy
 * \code
 * int8_t bmi423_get_rate_data_legacy(struct bmi423_rate_data_legacy *rate_data_legacy, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in x-, y-, and z-Axis
 *
 * @param[out] rate_data_legacy : Rate data in x-, y-, and z-Axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_data_legacy(struct bmi423_rate_data_legacy *rate_data_legacy, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_offset bmi423_get_rate_offset
 * \code
 * int8_t bmi423_get_rate_offset(struct bmi423_rate_offset *rate_offset, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate offset parameter
 *
 * @param[out] rate_offset : Rate offset parameter
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_offset(struct bmi423_rate_offset *rate_offset, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_offset bmi423_set_rate_offset
 * \code
 * int8_t bmi423_set_rate_offset(const struct bmi423_rate_offset *rate_offset, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the rate offset parameter
 *
 * @param[out] rate_offset : Rate offset parameter
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_offset(const struct bmi423_rate_offset *rate_offset, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_rate_gain_correction_s0 bmi423_get_rate_gain_correction_s0
 * \code
 * int8_t bmi423_get_rate_gain_correction_s0(struct bmi423_rate_gain_correction_s0 *rate_gain_correction_s0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the temperature independent gain correction for rate
 *
 * @param[out] rate_gain_correction_s0 : Temperature independent gain correction for rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_rate_gain_correction_s0(struct bmi423_rate_gain_correction_s0 *rate_gain_correction_s0,
                                          struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_rate_gain_correction_s0 bmi423_set_rate_gain_correction_s0
 * \code
 * int8_t bmi423_set_rate_gain_correction_s0(const struct bmi423_rate_gain_correction_s0 *rate_gain_correction_s0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the temperature independent gain correction for rate
 *
 * @param[out] rate_gain_correction_s0 : Temperature independent gain correction for rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_rate_gain_correction_s0(const struct bmi423_rate_gain_correction_s0 *rate_gain_correction_s0,
                                          struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_inertial_data bmi423_get_inertial_data
 * \code
 * int8_t bmi423_get_inertial_data(struct bmi423_inertial_data *inertial_data, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the inertial data
 *
 * @param[out] inertial_data : Inertial data
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_inertial_data(struct bmi423_inertial_data *inertial_data, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_inertial_data_legacy bmi423_get_inertial_data_legacy
 * \code
 * int8_t bmi423_get_inertial_data_legacy(struct bmi423_inertial_data_legacy *inertial_data_legacy, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the legacy inertial data
 *
 * @param[out] inertial_data_legacy : Legacy inertial data
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_inertial_data_legacy(struct bmi423_inertial_data_legacy *inertial_data_legacy,
                                       struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_filter_config bmi423_get_filter_config
 * \code
 * int8_t bmi423_get_filter_config(struct bmi423_filter_config *filter_config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the filter configuration for both accelerometer and rate
 *
 * @param[out] filter_config : Filter configuration for both accelerometer and rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_filter_config(struct bmi423_filter_config *filter_config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_filter_config bmi423_set_filter_config
 * \code
 * int8_t bmi423_set_filter_config(const struct bmi423_filter_config *filter_config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the filter configuration for both accelerometer and rate
 *
 * @param[out] filter_config : Filter configuration for both accelerometer and rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_filter_config(const struct bmi423_filter_config *filter_config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_filter_config_alternate bmi423_get_filter_config_alternate
 * \code
 * int8_t bmi423_get_filter_config_alternate(struct bmi423_filter_config_alternate *filter_config_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the alternate filter configuration for both accelerometer and rate
 *
 * @param[out] filter_config_alternate : Alternate filter configuration for both accelerometer and rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_filter_config_alternate(struct bmi423_filter_config_alternate *filter_config_alternate,
                                          struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_filter_config_alternate bmi423_set_filter_config_alternate
 * \code
 * int8_t bmi423_set_filter_config_alternate(const struct bmi423_filter_config_alternate *filter_config_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the alternate filter configuration for both accelerometer and rate
 *
 * @param[out] filter_config_alternate : Alternate filter configuration for both accelerometer and rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_filter_config_alternate(const struct bmi423_filter_config_alternate *filter_config_alternate,
                                          struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_alternate_config bmi423_get_alternate_config
 * \code
 * int8_t bmi423_get_alternate_config(struct bmi423_alternate_config *alternate_config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the enable or disable the possibility to switch to the alternate config for accelerometer and rate
 *
 * @param[out] alternate_config : Enable or disable the possibility to switch to the alternate config for accelerometer and rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_alternate_config(struct bmi423_alternate_config *alternate_config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_alternate_config bmi423_set_alternate_config
 * \code
 * int8_t bmi423_set_alternate_config(const struct bmi423_alternate_config *alternate_config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the enable or disable the possibility to switch to the alternate config for accelerometer and rate
 *
 * @param[out] alternate_config : Enable or disable the possibility to switch to the alternate config for accelerometer and rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_alternate_config(const struct bmi423_alternate_config *alternate_config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_alternate_status bmi423_get_alternate_status
 * \code
 * int8_t bmi423_get_alternate_status(struct bmi423_alternate_status *alternate_status, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the
 *
 * @param[out] alternate_status :
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_alternate_status(struct bmi423_alternate_status *alternate_status, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_dma_ctrl bmi423_set_dma_ctrl
 * \code
 * int8_t bmi423_set_dma_ctrl(const struct bmi423_dma_ctrl *dma_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control the DMA transaction
 *
 * @param[out] dma_ctrl : Control the DMA transaction
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_dma_ctrl(const struct bmi423_dma_ctrl *dma_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_imu_data bmi423_get_imu_data
 * \code
 * int8_t bmi423_get_imu_data(struct bmi423_imu_data *imu_data, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accel and rate data in x-, y-, and z-Axis
 *
 * @param[out] imu_data : Accel and rate data in x-, y-, and z-Axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_imu_data(struct bmi423_imu_data *imu_data, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_imu_time_data bmi423_get_imu_time_data
 * \code
 * int8_t bmi423_get_imu_time_data(struct bmi423_imu_time_data *imu_time_data, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accel and rate data in x-, y-, and z-Axis plus sensor time
 *
 * @param[out] imu_time_data : Accel and rate data in x-, y-, and z-Axis plus sensor time
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_imu_time_data(struct bmi423_imu_time_data *imu_time_data, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_imu_data_sat_flag bmi423_get_imu_data_sat_flag_en
 * \code
 * int8_t bmi423_get_imu_data_sat_flag_en(struct bmi423_imu_data_sat_flag *imu_data_sat_flag, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in x-, y-, and z-Axis along with saturation flags
 *
 * @param[out] imu_data_sat_flag : Acceleration in x-, y-, and z-Axis and their saturation flags
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_imu_data_sat_flag_en(struct bmi423_imu_data_sat_flag *imu_data_sat_flag, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_imu_time_data_sat_flag bmi423_get_imu_time_data_sat_flag_en
 * \code
 * int8_t bmi423_get_imu_time_data_sat_flag_en(struct bmi423_imu_time_data_sat_flag *imu_time_data_sat_flag, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in x-, y-, and z-Axis along with saturation flags
 *
 * @param[out] imu_time_data_sat_flag : Acceleration in x-, y-, and z-Axis and their saturation flags
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_imu_time_data_sat_flag_en(struct bmi423_imu_time_data_sat_flag *imu_time_data_sat_flag,
                                            struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_imu_legacy_data bmi423_get_imu_legacy_data
 * \code
 * int8_t bmi423_get_imu_legacy_data(struct bmi423_imu_legacy_data *imu_legacy_data, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accel and rate legacy data in x-, y-, and z-Axis
 *
 * @param[out] imu_legacy_data : Accel and rate legacy data in x-, y-, and z-Axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_imu_legacy_data(struct bmi423_imu_legacy_data *imu_legacy_data, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_imu_time_legacy_data bmi423_get_imu_time_legacy_data
 * \code
 * int8_t bmi423_get_imu_time_legacy_data(struct bmi423_imu_time_legacy_data *imu_time_legacy_data, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accel and rate legacy data in x-, y-, and z-Axis plus sensor time
 *
 * @param[out] imu_time_legacy_data : Accel and rate legacy data in x-, y-, and z-Axis plus sensor time
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_imu_time_legacy_data(struct bmi423_imu_time_legacy_data *imu_time_legacy_data,
                                       struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_generic_interrupts_ctrl bmi423_get_generic_interrupts_ctrl
 * \code
 * int8_t bmi423_get_generic_interrupts_ctrl(struct bmi423_generic_interrupts_ctrl *generic_interrupts_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control generic interrupts
 *
 * @param[out] generic_interrupts_ctrl : Control generic interrupts
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_generic_interrupts_ctrl(struct bmi423_generic_interrupts_ctrl *generic_interrupts_ctrl,
                                          struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_generic_interrupts_ctrl bmi423_set_generic_interrupts_ctrl
 * \code
 * int8_t bmi423_set_generic_interrupts_ctrl(const struct bmi423_generic_interrupts_ctrl *generic_interrupts_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control generic interrupts
 *
 * @param[out] generic_interrupts_ctrl : Control generic interrupts
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_generic_interrupts_ctrl(const struct bmi423_generic_interrupts_ctrl *generic_interrupts_ctrl,
                                          struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_tapping_ctrl bmi423_get_tapping_ctrl
 * \code
 * int8_t bmi423_get_tapping_ctrl(struct bmi423_tapping_ctrl *tapping_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control tapping
 *
 * @param[out] tapping_ctrl : Control tapping
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_tapping_ctrl(struct bmi423_tapping_ctrl *tapping_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_tapping_ctrl bmi423_set_tapping_ctrl
 * \code
 * int8_t bmi423_set_tapping_ctrl(const struct bmi423_tapping_ctrl *tapping_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control tapping
 *
 * @param[out] tapping_ctrl : Control tapping
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_tapping_ctrl(const struct bmi423_tapping_ctrl *tapping_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_generic_interrupts_status bmi423_get_generic_interrupts_status
 * \code
 * int8_t bmi423_get_generic_interrupts_status(struct bmi423_generic_interrupts_status *generic_interrupts_status, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the status of the generic interrupts
 *
 * @param[out] generic_interrupts_status : Status of the generic interrupts
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_generic_interrupts_status(struct bmi423_generic_interrupts_status *generic_interrupts_status,
                                            struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_tapping_status bmi423_get_tapping_status
 * \code
 * int8_t bmi423_get_tapping_status(struct bmi423_tapping_status *tapping_status, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the status of tapping
 *
 * @param[out] tapping_status : Status of tapping
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_tapping_status(struct bmi423_tapping_status *tapping_status, struct bmi423_dev *dev);

#ifdef __cplusplus
}
#endif /* End of CPP guard */

#endif /*_BMI423_SIG_GROUP_H */
