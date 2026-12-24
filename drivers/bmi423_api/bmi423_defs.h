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
* @file       bmi423_defs.h
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
*
*/

#ifndef _BMI423_DEFS_H
#define _BMI423_DEFS_H

/*! CPP guard */
#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#ifdef __KERNEL__
#include <linux/types.h>
#include <linux/kernel.h>
#else
#include <stdint.h>
#include <stddef.h>
#endif

/******************************************************************************/
/****************************** Common macros *********************************/
/******************************************************************************/
#ifdef __KERNEL__
#if !defined(UINT8_C) && !defined(INT8_C)
#define INT8_C(x)    S8_C(x)
#define UINT8_C(x)   U8_C(x)
#endif

#if !defined(UINT16_C) && !defined(INT16_C)
#define INT16_C(x)   S16_C(x)
#define UINT16_C(x)  U16_C(x)
#endif

#if !defined(INT32_C) && !defined(UINT32_C)
#define INT32_C(x)   S32_C(x)
#define UINT32_C(x)  U32_C(x)
#endif

#if !defined(INT64_C) && !defined(UINT64_C)
#define INT64_C(x)   S64_C(x)
#define UINT64_C(x)  U64_C(x)
#endif
#endif

/*! C standard macros */
#ifndef NULL
#ifdef __cplusplus
#define NULL         0
#else
#define NULL         ((void *)0)
#endif
#endif

/******************************************************************************/
/************************* General macro definitions **************************/
/******************************************************************************/

/*!Suppressing pclint 845. In case of 0, the macro expression does not have any side-effect. */
/*lint -e845*/

/*! Macro to get bits from register data */
#define BMI423_GET_BITS(reg_data, bitname) \
    (((reg_data) & (bitname##_MSK)) >> (bitname##_POS))

/*! Macro to get bit value at position zero of register data */
#define BMI423_GET_BITS_POS_0(reg_data, bitname) \
    ((reg_data) & (bitname##_MSK))

/*! Macro to set bits from register data */
#define BMI423_SET_BITS(reg_data, bitname, data) \
    (((reg_data) & ~(bitname##_MSK)) | (((data) << bitname##_POS) & bitname##_MSK))

/*! Macro to set bit value at position zero of register data */
#define BMI423_SET_BITS_POS_0(reg_data, bitname, data) \
    (((reg_data) & ~(bitname##_MSK)) | ((data) & bitname##_MSK))

/*! Macro to define maximum buffer size of temporary buffer used for serial communication, in bytes */
#define BMI423_MAX_BUFFER_SIZE                           UINT8_C(128)

/*! Macro to define mask address for SPI read/write */
#define BMI423_SPI_RD_MASK                               UINT8_C(0x80)
#define BMI423_SPI_WR_MASK                               UINT8_C(0x7F)

/*! Macro to define I2C address */
#define BMI423_I2C_ADDRESS                               UINT8_C(0x68)

/*! Macro to define Chip ID of BMI423 */
#define BMI423_CHIP_ID                                   UINT16_C(0x00AB)

/******************************************************************************/
/****************** Macros for interface specific definitions *****************/
/******************************************************************************/
/*! Serial communication interface return type */
#ifndef BMI423_INTF_RET_TYPE
#define BMI423_INTF_RET_TYPE                             int8_t
#endif

/*! Serial communication interface success code */
#define BMI423_INTF_RET_SUCCESS                          INT8_C(0)

/******************************************************************************/
/******************** Macros to define API status codes ***********************/
/******************************************************************************/
/*! API success code */
#define BMI423_OK                                        INT8_C(0)
#define BMI423_ENABLE                                    INT8_C(1)
#define BMI423_DISABLE                                   INT8_C(0)

/*! API error status codes */
#define BMI423_E_NULL_PTR                                INT8_C(-1)
#define BMI423_E_COM_FAIL                                INT8_C(-2)
#define BMI423_E_DEV_NOT_FOUND                           INT8_C(-3)
#define BMI423_E_INVALID_INTERRUPT                       INT8_C(-4)
#define BMI423_E_INVALID_LENGTH                          INT8_C(-5)

/*Invalid accel and Gyro Configuration Error codes*/
#define BMI423_E_INVALID_MODE                            INT8_C(-6)
#define BMI423_E_INVALID_AVG_NUM                         INT8_C(-7)
#define BMI423_E_INVALID_BW                              INT8_C(-8)
#define BMI423_E_INVALID_RANGE                           INT8_C(-9)
#define BMI423_E_INVALID_ODR                             INT8_C(-10)

#define BMI423_E_INVALID_CONTEXT_SEL                     INT8_C(-11)
#define BMI423_E_FIFO_CONFIG                             INT8_C(-12)

/*! Error code for invalid input */
#define BMI423_E_INVALID_INPUT                           INT8_C(-13)

/*! Error code for read value mismatch */
#define BMI423_E_READ_VALUE_MISMATCH                     INT8_C(-14)

/*!Error code for gyroscope configuration error */
#define BMI423_E_GYRO_CONFIG_ERR                         INT8_C(-15)

/*!Error code for accelerometer configuration error */
#define BMI423_E_ACCEL_CONFIG_ERR                        INT8_C(-16)

/*!Error code for NVM configuration error */
#define BMI423_E_NVM_CONFIG_ERR                          INT8_C(-17)

/*! Error code for fatal error */
#define BMI423_E_FATAL_ERR                               INT8_C(-18)

#define BMI423_E_FIFO_INVALID_BUFF_SIZE                  INT8_C(-19)

/*! Error code for invalid feature configuration */
#define BMI423_E_INVALID_FEAT_CONFIG                     INT8_C(-20)

/*! Error code for invalid feature configuration */
#define BMI423_E_INVALID_CONFIG                          INT8_C(-21)

/*! Error code for HMC calibration failure */
#define BMI423_E_CALIB_FAIL                              INT8_C(-22)

/*! Error code for unsupported head gesture sample rate */
#define BMI423_E_HEADGESTURE_UNSUPPORTED_SAMPLE_RATE     INT8_C(-23)

/*! Error code for insufficient head gesture instance size */
#define BMI423_E_HEADGESTURE_INSUFFICIENT_INSTANCE_SIZE  INT8_C(-24)

/*! Error code for unknown head gesture error */
#define BMI423_E_HEADGESTURE_UNKNOWN                     INT8_C(-25)

enum bmi423_context_sel {
    BMI423_SMART_PHONE_SEL,
    BMI423_WEARABLE_SEL,
    BMI423_HEARABLE_SEL,
    BMI423_SEL_MAX
};

/*!Macro definitions for sensor time conversion */
#define BMI423_SENSOR_TIME_MULTIPLIER                                                          (39062ULL)
#define BMI423_SENSOR_TIME_NSEC_DIVISOR                                                        (1000000000ULL)

/******************************************************************************/
/********************* Macros to define register addresses ********************/
/******************************************************************************/
/*! CHIP identification code */
#define BMI423_REG_USR_CHIP_ID                                                                 UINT8_C(0x00)

/*! Reports sensor error conditions */
#define BMI423_REG_USR_ERR_REG                                                                 UINT8_C(0x07)

/*! Sensor status flags */
#define BMI423_REG_USR_STATUS                                                                  UINT8_C(0x08)

/*! Acceleration sample, X axis LSB */
#define BMI423_REG_USR_ACC_DATA_X_LSB                                                          UINT8_C(0x09)

/*! Acceleration sample, X axis MSB */
#define BMI423_REG_USR_ACC_DATA_X_MSB                                                          UINT8_C(0x0A)

/*! Acceleration sample, Y axis LSB */
#define BMI423_REG_USR_ACC_DATA_Y_LSB                                                          UINT8_C(0x0B)

/*! Acceleration sample, Y axis MSB */
#define BMI423_REG_USR_ACC_DATA_Y_MSB                                                          UINT8_C(0x0C)

/*! Acceleration sample, Z axis LSB */
#define BMI423_REG_USR_ACC_DATA_Z_LSB                                                          UINT8_C(0x0D)

/*! Acceleration sample, Z axis MSB */
#define BMI423_REG_USR_ACC_DATA_Z_MSB                                                          UINT8_C(0x0E)

/*! Gyroscope sample, X axis LSB */
#define BMI423_REG_USR_GYR_DATA_X_LSB                                                          UINT8_C(0x0F)

/*! Gyroscope sample, X axis MSB */
#define BMI423_REG_USR_GYR_DATA_X_MSB                                                          UINT8_C(0x10)

/*! Gyroscope sample, Y axis LSB */
#define BMI423_REG_USR_GYR_DATA_Y_LSB                                                          UINT8_C(0x11)

/*! Gyroscope sample, Y axis MSB */
#define BMI423_REG_USR_GYR_DATA_Y_MSB                                                          UINT8_C(0x12)

/*! Gyroscope sample, Z axis LSB */
#define BMI423_REG_USR_GYR_DATA_Z_LSB                                                          UINT8_C(0x13)

/*! Gyroscope sample, Z axis MSB */
#define BMI423_REG_USR_GYR_DATA_Z_MSB                                                          UINT8_C(0x14)

/*! Temperature read-out register */
#define BMI423_REG_USR_TEMP_DATA                                                               UINT8_C(0x15)

/*! Sensor time, least significant word (15:0) */
#define BMI423_REG_USR_SENSORTIME_DATA_LSB                                                     UINT8_C(0x16)

/*! Sensor time, most significant word (23:16) */
#define BMI423_REG_USR_SENSORTIME_DATA_MSB                                                     UINT8_C(0x17)

/*! INT1 Status Register.
 * This register is clear-on-read or clear-on-write configurable. */
#define BMI423_REG_USR_INT_STATUS_INT1                                                         UINT8_C(0x18)

/*! INT2 Status Register.
 * This register is clear-on-read or clear-on-write configurable. */
#define BMI423_REG_USR_INT_STATUS_INT2                                                         UINT8_C(0x19)

/*! I3C IBI Status Register.
 * This register is clear-on-read or clear-on-write configurable. */
#define BMI423_REG_USR_INT_STATUS_IBI                                                          UINT8_C(0x1A)

/*! Feature status information register 0 */
#define BMI423_REG_USR_FEATURE_STATUS_0                                                        UINT8_C(0x1B)

/*! Feature status information register 1 */
#define BMI423_REG_USR_FEATURE_STATUS_1                                                        UINT8_C(0x1C)

/*! Feature status information register 2 */
#define BMI423_REG_USR_FEATURE_STATUS_2                                                        UINT8_C(0x1D)

/*! Feature status information register 3 */
#define BMI423_REG_USR_FEATURE_STATUS_3                                                        UINT8_C(0x1E)

/*! Feature engine I/O register 0 */
#define BMI423_REG_USR_FEATURE_IO_0                                                            UINT8_C(0x1F)

/*! Feature engine I/O register 1 (requires feature_io_sync to be written to 0b1 before written value can be read-back).
 * */
#define BMI423_REG_USR_FEATURE_IO_1                                                            UINT8_C(0x20)

/*! Feature configuration register (requires feature_io_sync to be written to 0b1 before written value can be
 * read-back). */
#define BMI423_REG_USR_FEATURE_IO_2                                                            UINT8_C(0x21)

/*! Feature engine I/O sync register */
#define BMI423_REG_USR_FEAT_ENG_SYNC                                                           UINT8_C(0x22)

/*! FIFO fill state in words */
#define BMI423_REG_USR_FIFO_FILL_LVL                                                           UINT8_C(0x23)

/*! FIFO data output register */
#define BMI423_REG_USR_FIFO_DATA                                                               UINT8_C(0x24)

/*! Configuration for filters of accelerometer and gyroscrope datapath. Respective accelerometer or gyroscope settings of
 * this register will be applied (if alternate configuration is not active) after write access to ACC_CONF or GYR_CONF. */
#define BMI423_REG_USR_FILTER_CONF                                                             UINT8_C(0x25)

/*! Accelerometer configuration register (OTP backed)
 * Sets the output data rate, bandwidth, range and power mode of the accelerometer */
#define BMI423_REG_USR_ACC_CONF                                                                UINT8_C(0x26)

/*! Gyroscope configuration register (OTP backed)
 * Sets the output data rate, bandwidth, range and the power mode of the Gyroscope in the sensor */
#define BMI423_REG_USR_GYR_CONF                                                                UINT8_C(0x27)

/*! Alternate configuration for filters of accelerometer and gyroscope datapath. Respective accelerometer or gyroscope
 * settings of this register will be applied (if alternative configuration is active) after write access to ALT_ACC_CONF
 * or ALT_GYR_CONF. */
#define BMI423_REG_USR_ALT_FILTER_CONF                                                         UINT8_C(0x29)

/*! Alternate configuration for accelerometer (OTP backed)
 * Sets the output data rate, bandwidth, range and the mode of the accelerometer; alternate configuration */
#define BMI423_REG_USR_ALT_ACC_CONF                                                            UINT8_C(0x2A)

/*! Alternate configuration for gyroscope (OTP backed)
 * Sets the output data rate, bandwidth, range and the mode of the Gyroscope; alternate configuration */
#define BMI423_REG_USR_ALT_GYR_CONF                                                            UINT8_C(0x2B)

/*! Configuration for alternate configuration (OTP backed) */
#define BMI423_REG_USR_ALT_CONF                                                                UINT8_C(0x2C)

/*! Status of alternate configuration
 * Reports the active configuration for the accelerometer and gyroscope */
#define BMI423_REG_USR_ALT_STATUS                                                              UINT8_C(0x2D)

/*! Selftest status / results */
#define BMI423_REG_USR_SELFTEST_STATUS                                                         UINT8_C(0x2E)

/*! Configuration option for acknowledgement in registers with clearable fields, for example status information */
#define BMI423_REG_USR_HIF_CONFIG                                                              UINT8_C(0x2F)

/*! FIFO watermark level */
#define BMI423_REG_USR_FIFO_WATERMARK                                                          UINT8_C(0x30)

/*! Configuration of the FIFO data buffer behaviour */
#define BMI423_REG_USR_FIFO_CONF                                                               UINT8_C(0x31)

/*! Control of the FIFO data buffer */
#define BMI423_REG_USR_FIFO_CTRL                                                               UINT8_C(0x32)

/*! Configures the electrical behavior of the interrupt pins */
#define BMI423_REG_USR_IO_INT_CTRL                                                             UINT8_C(0x33)

/*! Configuration register for INT1 and INT2. */
#define BMI423_REG_USR_INT_CONF                                                                UINT8_C(0x34)

/*! Interrupt Mapping Register. */
#define BMI423_REG_USR_INT_MAP_HW                                                              UINT8_C(0x35)

/*! Interrupt Mapping Register for outputs provided by the feature engine (’feat_eng’). */
#define BMI423_REG_USR_INT_MAP_FEAT_ENG                                                        UINT8_C(0x36)

/*! Low Power Wake Up Enable Register */
#define BMI423_REG_USR_LPWUP_EN                                                                UINT8_C(0x37)

/*! Low Power Wake Up Configuration Register */
#define BMI423_REG_USR_LPWUP_CFG                                                               UINT8_C(0x38)

/*! Low Power Wake Up Status Register */
#define BMI423_REG_USR_LPWUP_STATUS                                                            UINT8_C(0x39)

/*! Global feature engine ('feat_eng') control register */
#define BMI423_REG_USR_FEAT_ENG_GLOB_CTRL                                                      UINT8_C(0x3A)

/*! Control data exchange with the feature engine. */
#define BMI423_REG_USR_FEATURE_DATA_CTRL                                                       UINT8_C(0x3B)

/*! Write port for the data values to the feature engine. If currently no write transaction is active, writing to this
 * register has no effect. */
#define BMI423_REG_USR_FEATURE_DATA_TX                                                         UINT8_C(0x3C)

/*! Read port for the data values of the feature engine. If currently no read transaction is active, reading from this
 * register has no effect. */
#define BMI423_REG_USR_FEATURE_DATA_RX                                                         UINT8_C(0x3D)

/*! feature engine ('feat_eng') Status Register. */
#define BMI423_REG_USR_FEAT_ENG_STATUS                                                         UINT8_C(0x3F)

/*! Configuration register for the serial interface. */
#define BMI423_REG_USR_IO_IF_CONF                                                              UINT8_C(0x49)

/*! Configuration register for the electrical characteristics of the pads */
#define BMI423_REG_USR_IO_PAD_STRENGTH                                                         UINT8_C(0x4A)

/*! ODR Deviation Trim Register */
#define BMI423_REG_USR_IO_ODR_DEVIATION                                                        UINT8_C(0x4B)

/*! Reports sensor error conditions */
#define BMI423_REG_USR_LEG_ERR_REG                                                             UINT8_C(0x54)

/*! Sensor status flags  for 16bit representation */
#define BMI423_REG_USR_LEG_STATUS                                                              UINT8_C(0x55)

/*! Acceleration sample, X axis for 16bit representation */
#define BMI423_REG_USR_LEG_ACC_DATA_X                                                          UINT8_C(0x56)

/*! Acceleration sample, Y axis for 16bit representation */
#define BMI423_REG_USR_LEG_ACC_DATA_Y                                                          UINT8_C(0x57)

/*! Acceleration sample, Z axis for 16bit representation */
#define BMI423_REG_USR_LEG_ACC_DATA_Z                                                          UINT8_C(0x58)

/*! Gyroscope sample, X axis for 16bit representation */
#define BMI423_REG_USR_LEG_GYR_DATA_X                                                          UINT8_C(0x59)

/*! Gyroscope sample, Y axis for 16bit representation */
#define BMI423_REG_USR_LEG_GYR_DATA_Y                                                          UINT8_C(0x5A)

/*! Gyroscope sample, Z axis for 16bit representation */
#define BMI423_REG_USR_LEG_GYR_DATA_Z                                                          UINT8_C(0x5B)

/*! Temperature read-out register for 16bit representation */
#define BMI423_REG_USR_LEG_TEMP_DATA                                                           UINT8_C(0x5C)

/*! Sensor time, least significant word (15:0) for 16bit representation */
#define BMI423_REG_USR_LEG_SENSORTIME_DATA_LSB                                                 UINT8_C(0x5D)

/*! Sensor time, most significant word (23:16) for 16bit representation */
#define BMI423_REG_USR_LEG_SENSORTIME_DATA_MSB                                                 UINT8_C(0x5E)

/*! Saturation flags for each sensor and axis */
#define BMI423_REG_USR_SAT_FLAGS                                                               UINT8_C(0x5F)

/*! Gyroscope sensitivity re-scale register - Axis X. Persistent value after NVM programming. */
#define BMI423_REG_USR_GYR_GAIN_X                                                              UINT8_C(0x60)

/*! Gyroscope sensitivity re-scale register - Axis Y. Persistent value after NVM programming. */
#define BMI423_REG_USR_GYR_GAIN_Y                                                              UINT8_C(0x61)

/*! Gyroscope sensitivity re-scale register - Axis Z. Persistent value after NVM programming. */
#define BMI423_REG_USR_GYR_GAIN_Z                                                              UINT8_C(0x62)

/*! Accelerometer sensitivity re-scale register - Axis X */
#define BMI423_REG_USR_ACC_GAIN_X                                                              UINT8_C(0x64)

/*! Accelerometer sensitivity re-scale register - Axis Y */
#define BMI423_REG_USR_ACC_GAIN_Y                                                              UINT8_C(0x65)

/*! Accelerometer sensitivity re-scale register - Axis Z */
#define BMI423_REG_USR_ACC_GAIN_Z                                                              UINT8_C(0x66)

/*! Gyroscope offset compensation register - Axis X. Persistent value after NVM programming. */
#define BMI423_REG_USR_GYR_OFFS_X                                                              UINT8_C(0x6A)

/*! Gyroscope offset compensation register - Axis Y. Persistent value after NVM programming. */
#define BMI423_REG_USR_GYR_OFFS_Y                                                              UINT8_C(0x6B)

/*! Gyroscope offset compensation register - Axis Z. Persistent value after NVM programming. */
#define BMI423_REG_USR_GYR_OFFS_Z                                                              UINT8_C(0x6C)

/*! Accelerometer offset compensation register for 32G range - Axis X. Persistent value after NVM programming. */
#define BMI423_REG_USR_ACC_OFFS_32G_X                                                          UINT8_C(0x6E)

/*! Accelerometer offset compensation register for 32G range - Axis Y. Persistent value after NVM programming. */
#define BMI423_REG_USR_ACC_OFFS_32G_Y                                                          UINT8_C(0x6F)

/*! Accelerometer offset compensation register for 32G range - Axis Z. Persistent value after NVM programming. */
#define BMI423_REG_USR_ACC_OFFS_32G_Z                                                          UINT8_C(0x70)

/*! Accelerometer offset compensation register for 8G range - Axis X. Persistent value after NVM programming. */
#define BMI423_REG_USR_ACC_OFFS_8G_X                                                           UINT8_C(0x71)

/*! Accelerometer offset compensation register for 8G range - Axis Y. Persistent value after NVM programming. */
#define BMI423_REG_USR_ACC_OFFS_8G_Y                                                           UINT8_C(0x72)

/*! Accelerometer offset compensation register for 8G range - Axis Z. Persistent value after NVM programming. */
#define BMI423_REG_USR_ACC_OFFS_8G_Z                                                           UINT8_C(0x73)

/*! Configuration register for output data bit-width */
#define BMI423_REG_USR_LEGACY_CONF                                                             UINT8_C(0x7B)

/*! Power mode configuration register */
#define BMI423_REG_USR_PWR_CONF                                                                UINT8_C(0x7C)

/*! Command Register */
#define BMI423_REG_USR_CMD                                                                     UINT8_C(0x7E)

/*! DMA version information */
#define BMI423_REG_DMA_VERSION_INFO                                                            UINT8_C(0x00)

/*! Configuration parameters common across all features */
#define BMI423_REG_GENERAL_SETTINGS_GENERAL_SETTINGS                                           UINT8_C(0x02)

/*! Operating sample rates of generic interrupt features */
#define BMI423_REG_FEATURE_ODR_FEATURE_ODR_1                                                   UINT8_C(0x03)

/*! Execution sample rate of step counter, significant motion */
#define BMI423_REG_FEATURE_ODR_FEATURE_ODR_2                                                   UINT8_C(0x04)

/*! Configuration of acceleration slope threshold,
 * axis enabling and evaluation condition between axis */
#define BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_1                                               UINT8_C(0x07)

/*! Configuration for hysteresis of acceleration
 * slope, motion criterion selection and reference update mode selection. */
#define BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_2                                               UINT8_C(0x08)

/*! Configuration of timing related parameters for
 * detection of any-motion events by generic interrupt */
#define BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_3                                               UINT8_C(0x09)

/*! Configuration for quiet time between interrupts */
#define BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_4                                               UINT8_C(0x0A)

/*! Manually set acceleration signal reference for
 * x-axis */
#define BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_5                                               UINT8_C(0x0B)

/*! Manually set acceleration signal reference for
 * y-axis */
#define BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_6                                               UINT8_C(0x0C)

/*! Manually set acceleration signal reference for
 * z-axis */
#define BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_7                                               UINT8_C(0x0D)

/*! Configuration of acceleration slope threshold,
 * axis enabling and evaluation condition between axis */
#define BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_1                                                 UINT8_C(0x0E)

/*! Configuration for hysteresis of acceleration
 * slope, motion criterion selection and reference update mode selection. */
#define BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_2                                                 UINT8_C(0x0F)

/*! Configuration of timing related parameters for
 * detection of no-motion events by generic interrupt */
#define BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_3                                                 UINT8_C(0x10)

/*! Configuration for quiet time between interrupts */
#define BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_4                                                 UINT8_C(0x11)

/*! Manually set acceleration signal reference for
 * x-axis */
#define BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_5                                                 UINT8_C(0x12)

/*! Manually set acceleration signal reference for
 * y-axis */
#define BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_6                                                 UINT8_C(0x13)

/*! Manually set acceleration signal reference for
 * z-axis */
#define BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_7                                                 UINT8_C(0x14)

/*! Configuration of acceleration slope threshold,
 * axis enabling and evaluation condition between axis */
#define BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_1                                                 UINT8_C(0x15)

/*! Configuration for hysteresis of acceleration
 * slope, motion criterion selection and reference update mode selection. */
#define BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_2                                                 UINT8_C(0x16)

/*! Configuration of timing related parameters for
 * detection of low-g events by generic interrupt */
#define BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_3                                                 UINT8_C(0x17)

/*! Configuration for quiet time between interrupts */
#define BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_4                                                 UINT8_C(0x18)

/*! Manually set acceleration signal reference for
 * x-axis */
#define BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_5                                                 UINT8_C(0x19)

/*! Manually set acceleration signal reference for
 * y-axis */
#define BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_6                                                 UINT8_C(0x1A)

/*! Manually set acceleration signal reference for
 * z-axis */
#define BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_7                                                 UINT8_C(0x1B)

/*! Configuration of acceleration slope threshold,
 * axis enabling and evaluation condition between axis */
#define BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_1                                               UINT8_C(0x1C)

/*! Configuration for hysteresis of acceleration
 * slope, motion criterion selection and reference update mode selection. */
#define BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_2                                               UINT8_C(0x1D)

/*! Configuration of timing related parameters for
 * detection of high-g events by generic interrupt */
#define BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_3                                               UINT8_C(0x1E)

/*! Configuration for quiet time between interrupts */
#define BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_4                                               UINT8_C(0x1F)

/*! Manually set acceleration signal reference for
 * x-axis */
#define BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_5                                               UINT8_C(0x20)

/*! Manually set acceleration signal reference for
 * y-axis */
#define BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_6                                               UINT8_C(0x21)

/*! Manually set acceleration signal reference for
 * z-axis */
#define BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_7                                               UINT8_C(0x22)

/*! Selection of the tap detection axis, gesture
 * reporting approach, detection mode */
#define BMI423_REG_TAP_DETECTOR_TAP_DETECTOR_1                                                 UINT8_C(0x23)

/*! Tap detector setting */
#define BMI423_REG_TAP_DETECTOR_TAP_DETECTOR_2                                                 UINT8_C(0x24)

/*! Tap detector setting */
#define BMI423_REG_TAP_DETECTOR_TAP_DETECTOR_3                                                 UINT8_C(0x25)

/*! Configuration for step counter
 * watermark interrupt, restart of step counting and filter customization */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_1                                                 UINT8_C(0x26)

/*! Threshold for upper peak
 * of acceleration magnitude for step detection */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_2                                                 UINT8_C(0x27)

/*! Adaptive upper peak threshold decay
 * coefficient */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_3                                                 UINT8_C(0x28)

/*! Threshold for lower peak
 * of acceleration magnitude for step detection */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_4                                                 UINT8_C(0x29)

/*! Adaptive lower peak threshold decay
 * coefficient */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_5                                                 UINT8_C(0x2A)

/*! Exponential smoothing filter coefficient for
 * computing
 * mean of acceleration magnitude */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_6                                                 UINT8_C(0x2B)

/*! Exponential smoothing filter coefficient for
 * computing mean duration between steps */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_7                                                 UINT8_C(0x2C)

/*! Configuration of step buffer size, filter
 * cascading
 * and step counter increment factor */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_8                                                 UINT8_C(0x2D)

/*! Configuration of minimum duration between
 * two consecutive steps while walking and running */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_9                                                 UINT8_C(0x2E)

/*! Configuration for activity detection */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_10                                                UINT8_C(0x2F)

/*! Configuration for time sparsity
 * of step occurance */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_11                                                UINT8_C(0x30)

/*! Configuration for post-processing of
 * detected step for step count */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_12                                                UINT8_C(0x31)

/*! Config parameter register */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_13                                                UINT8_C(0x32)

/*! Config parameter register */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_14                                                UINT8_C(0x33)

/*! Config parameter register */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_15                                                UINT8_C(0x34)

/*! Config parameter register */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_16                                                UINT8_C(0x35)

/*! Config parameter register */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_17                                                UINT8_C(0x36)

/*! Config parameter register */
#define BMI423_REG_STEP_COUNTER_STEP_COUNTER_18                                                UINT8_C(0x37)

/*! Size of the segment for detection of
 * significant motion */
#define BMI423_REG_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_1                                     UINT8_C(0x38)

/*! Configuration of minimum value of peak to peak
 * acceleration magnitude and mean crossing rate */
#define BMI423_REG_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_2                                     UINT8_C(0x39)

/*! Configuration of maximum value of peak to peak
 * acceleration magnitude and mean crossing rate */
#define BMI423_REG_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_3                                     UINT8_C(0x3A)

/*! Configuration for Setting 1 */
#define BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_1                             UINT8_C(0x3B)

/*! Configuration for Setting 2 */
#define BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_2                             UINT8_C(0x3C)

/*! Configuration for Setting 3 */
#define BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_3                             UINT8_C(0x3D)

/*! Configuration for Setting 4 */
#define BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_4                             UINT8_C(0x3E)

/*! Configuration for Setting 5 */
#define BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_5                             UINT8_C(0x3F)

/*! Configuration for Setting 6 */
#define BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_6                             UINT8_C(0x40)

/*! Configuration for Setting 7 */
#define BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_7                             UINT8_C(0x43)

/*! Configuration for Setting 8 */
#define BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_8                             UINT8_C(0x44)

/*! Maximum tilt angle for focus pose in portrait direction */
#define BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_1                                       UINT8_C(0x45)

/*! Maximum tilt angle for focus pose in landscape direction */
#define BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_2                                       UINT8_C(0x46)

/*! Configuration for minimum change of orientation angle for gesture detection in non-focus pose */
#define BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_3                                       UINT8_C(0x47)

/*! Configuration for minimum change of orientation angle for gesture detection in focus pose */
#define BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_4                                       UINT8_C(0x48)

/*! Configuration register for minimum durations in gesture classification */
#define BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_5                                       UINT8_C(0x49)

/*! Configuration for activation of wrist wear drop detection and stretch and pull down usecase */
#define BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6                                       UINT8_C(0x4A)

/*! Settings for voice activity detection */
#define BMI423_REG_VAD_VAD_1                                                                   UINT8_C(0x4F)

/*! Configurations for the accelerometer self-test */
#define BMI423_REG_ACC_ST_ACC_ST                                                               UINT8_C(0x78)

/*! Accelerometer offset error estimation configurations */
#define BMI423_REG_ACC_OFFS_EST_ACC_OFFS_EST_1                                                 UINT8_C(0x7D)

/*! Configuration register 1 for the gyroscope self-test */
#define BMI423_REG_GYR_ST_GYR_ST_CONF_1                                                        UINT8_C(0x7E)

/*! Configuration register 2 for the gyroscope self-test */
#define BMI423_REG_GYR_ST_GYR_ST_CONF_2                                                        UINT8_C(0x7F)

/*! Gyroscope offset error estimation configurations */
#define BMI423_REG_GYR_OFFS_EST_GYR_OFFS_EST_1                                                 UINT8_C(0x81)

/*! Gyroscope offset error estimation configurations */
#define BMI423_REG_GYR_OFFS_EST_GYR_OFFS_EST_2                                                 UINT8_C(0x82)

/*! Self-test (accelerometer and gyroscope) results */
#define BMI423_REG_GYR_ACC_ST_RESULT_ST_RESULT                                                 UINT8_C(0x8F)

/*! Accelerometer offset estimation result for 8g range X-Axis */
#define BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_X                                           UINT8_C(0x90)

/*! Accelerometer offset estimation result for 8g range Y-Axis */
#define BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Y                                           UINT8_C(0x91)

/*! Accelerometer offset estimation result for 8g range Y-Axis */
#define BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Z                                           UINT8_C(0x92)

/*! Accelerometer offset estimation result for 32g range X-Axis */
#define BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_X                                          UINT8_C(0x93)

/*! Accelerometer offset estimation result for 32g range Y-Axis */
#define BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Y                                          UINT8_C(0x94)

/*! Accelerometer offset estimation result for 32g range Y-Axis */
#define BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Z                                          UINT8_C(0x95)

/*! Gyroscope offset estimation result for X-Axis */
#define BMI423_REG_GYR_OFFS_RESULT_GYR_OFFS_EST_X                                              UINT8_C(0x96)

/*! Gyroscope offset estimation result for Y-Axis */
#define BMI423_REG_GYR_OFFS_RESULT_GYR_OFFS_EST_Y                                              UINT8_C(0x97)

/*! Gyroscope offset estimation result for Z-Axis */
#define BMI423_REG_GYR_OFFS_RESULT_GYR_OFFS_EST_Z                                              UINT8_C(0x98)

/*! Describes axis map settings */
#define BMI423_REG_AXIS_MAP_AXIS_MAP                                                           UINT8_C(0x9D)

/******************************************************************************/
/******************* Macros to define register bit masking ********************/
/******************************************************************************/
/*! The product chip_id. */
#define BMI423_USR_CHIP_ID_CHIP_ID_MSK                                                         UINT8_C(0xFF)
#define BMI423_USR_CHIP_ID_CHIP_ID_POS                                                         UINT8_C(0x00)

/*! Fatal Error, chip is not in operational state (Boot-failure). This flag will be reset only by power-on-reset or
 * softreset. */
#define BMI423_USR_ERR_REG_FATAL_ERR_MSK                                                       UINT8_C(0x01)
#define BMI423_USR_ERR_REG_FATAL_ERR_POS                                                       UINT8_C(0x00)

/*! Gyroscope not operational due to error conditions. This flag will be cleared if gyro is configured to DISABLE by the
 * user. */
#define BMI423_USR_ERR_REG_GYR_ERR_MSK                                                         UINT8_C(0x02)
#define BMI423_USR_ERR_REG_GYR_ERR_POS                                                         UINT8_C(0x01)

/*! The command NVM_PROG failed. Bit is reset with next NVM_PROG command. */
#define BMI423_USR_ERR_REG_NVM_PROG_ERR_MSK                                                    UINT8_C(0x08)
#define BMI423_USR_ERR_REG_NVM_PROG_ERR_POS                                                    UINT8_C(0x03)

/*! Unsupported accelerometer configuration set by user. This flag will be reset when configuration has been corrected.
 * */
#define BMI423_USR_ERR_REG_ACC_CONF_ERR_MSK                                                    UINT8_C(0x20)
#define BMI423_USR_ERR_REG_ACC_CONF_ERR_POS                                                    UINT8_C(0x05)

/*! Unsupported gyroscope configuration set by user. This flag will be reset when configuration has been corrected. */
#define BMI423_USR_ERR_REG_GYR_CONF_ERR_MSK                                                    UINT8_C(0x40)
#define BMI423_USR_ERR_REG_GYR_CONF_ERR_POS                                                    UINT8_C(0x06)

/*! Invalid Broadcast Address/W (7'h7E/W) or Dynamic Address/RnW after DA assignment
 * Detect any of the following:
 * 7'h3E / W
 * 7'h5E / W
 * 7'h6E / W
 * 7'h76 / W
 * 7'h7A / W
 * 7'h7C / W
 * 7'h7F / W
 * 7'h7E / R
 * This flag is clear-on-read */
#define BMI423_USR_ERR_REG_I3C_TE0_ERR_MSK                                                     UINT16_C(0x100)
#define BMI423_USR_ERR_REG_I3C_TE0_ERR_POS                                                     UINT8_C(0x08)

/*! CCC Code; Parity Check, using T-Bit; This flag is clear-on-read */
#define BMI423_USR_ERR_REG_I3C_TE1_ERR_MSK                                                     UINT16_C(0x200)
#define BMI423_USR_ERR_REG_I3C_TE1_ERR_POS                                                     UINT8_C(0x09)

/*! Write Data; Parity Check, using T-Bit; This flag is clear-on-read */
#define BMI423_USR_ERR_REG_I3C_TE2_ERR_MSK                                                     UINT16_C(0x400)
#define BMI423_USR_ERR_REG_I3C_TE2_ERR_POS                                                     UINT8_C(0x0A)

/*! Assigned Address during Dynamic Address Arbitration; Parity Check, using T-Bit; This flag is clear-on-read */
#define BMI423_USR_ERR_REG_I3C_TE3_ERR_MSK                                                     UINT16_C(0x800)
#define BMI423_USR_ERR_REG_I3C_TE3_ERR_POS                                                     UINT8_C(0x0B)

/*! 7'h7E/R missing after Sr during Dynamic Address Arbitration;
 * Detect 7'h7E/R missing after Sr during Dynamic Address Arbitration
 * This flag is clear-on-read */
#define BMI423_USR_ERR_REG_I3C_TE4_ERR_MSK                                                     UINT16_C(0x1000)
#define BMI423_USR_ERR_REG_I3C_TE4_ERR_POS                                                     UINT8_C(0x0C)

/*! Transaction after detecting CCC; Detect illegally formatted CCC;This flag is clear-on-read */
#define BMI423_USR_ERR_REG_I3C_TE5_ERR_MSK                                                     UINT16_C(0x2000)
#define BMI423_USR_ERR_REG_I3C_TE5_ERR_POS                                                     UINT8_C(0x0D)

/*! CMD decoder status. */
#define BMI423_USR_STATUS_CMD_RDY_MSK                                                          UINT8_C(0x02)
#define BMI423_USR_STATUS_CMD_RDY_POS                                                          UINT8_C(0x01)

/*! Data ready for Gyroscope. It gets reset, when STATUS register is read out */
#define BMI423_USR_STATUS_DRDY_GYR_MSK                                                         UINT8_C(0x08)
#define BMI423_USR_STATUS_DRDY_GYR_POS                                                         UINT8_C(0x03)

/*! Data ready for Accelerometer. It gets reset, when STATUS register is read out */
#define BMI423_USR_STATUS_DRDY_ACC_MSK                                                         UINT8_C(0x10)
#define BMI423_USR_STATUS_DRDY_ACC_POS                                                         UINT8_C(0x04)

/*! Flag is set only after POR. It gets reset, when STATUS register is read out */
#define BMI423_USR_STATUS_POR_DETECTED_MSK                                                     UINT8_C(0x80)
#define BMI423_USR_STATUS_POR_DETECTED_POS                                                     UINT8_C(0x07)

/*! Accelerometer X axis LSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from 0xFF80_0001 to
 * 0x007F_FFFF.
 * If no valid data is available, the reset value of MSB and LSB is read. */
#define BMI423_USR_ACC_DATA_X_LSB_ACC_X_15_0_MSK                                               UINT16_C(0xFFFF)
#define BMI423_USR_ACC_DATA_X_LSB_ACC_X_15_0_POS                                               UINT8_C(0x00)

/*! Accelerometer X axis MSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from 0xFF80_0001 to
 * 0x007F_FFFF.
 * If no valid data is available, the reset value of MSB and LSB is read. */
#define BMI423_USR_ACC_DATA_X_MSB_ACC_X_31_16_MSK                                              UINT16_C(0xFFFF)
#define BMI423_USR_ACC_DATA_X_MSB_ACC_X_31_16_POS                                              UINT8_C(0x00)

/*! Accelerometer Y axis LSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from 0xFF80_0001 to
 * 0x007F_FFFF.
 * If no valid data is available, the reset value of MSB and LSB is read. */
#define BMI423_USR_ACC_DATA_Y_LSB_ACC_Y_15_0_MSK                                               UINT16_C(0xFFFF)
#define BMI423_USR_ACC_DATA_Y_LSB_ACC_Y_15_0_POS                                               UINT8_C(0x00)

/*! Accelerometer Y axis MSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from 0xFF80_0001 to
 * 0x007F_FFFF.
 * If no valid data is available, the reset value of MSB and LSB is read. */
#define BMI423_USR_ACC_DATA_Y_MSB_ACC_Y_31_16_MSK                                              UINT16_C(0xFFFF)
#define BMI423_USR_ACC_DATA_Y_MSB_ACC_Y_31_16_POS                                              UINT8_C(0x00)

/*! Accelerometer Z axis LSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from 0xFF80_0001 to
 * 0x007F_FFFF.
 * If no valid data is available, the reset value of MSB and LSB is read. */
#define BMI423_USR_ACC_DATA_Z_LSB_ACC_Z_15_0_MSK                                               UINT16_C(0xFFFF)
#define BMI423_USR_ACC_DATA_Z_LSB_ACC_Z_15_0_POS                                               UINT8_C(0x00)

/*! Accelerometer Z axis MSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from 0xFF80_0001 to
 * 0x007F_FFFF.
 * If no valid data is available, the reset value of MSB and LSB is read. */
#define BMI423_USR_ACC_DATA_Z_MSB_ACC_Z_31_16_MSK                                              UINT16_C(0xFFFF)
#define BMI423_USR_ACC_DATA_Z_MSB_ACC_Z_31_16_POS                                              UINT8_C(0x00)

/*! Gyroscope X axis LSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from 0xFF80_0001 to
 * 0x007F_FFFF.
 * If no valid data is available, the reset value of MSB and LSB is read. */
#define BMI423_USR_GYR_DATA_X_LSB_GYR_X_15_0_MSK                                               UINT16_C(0xFFFF)
#define BMI423_USR_GYR_DATA_X_LSB_GYR_X_15_0_POS                                               UINT8_C(0x00)

/*! Gyroscope X axis MSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from 0xFF80_0001 to
 * 0x007F_FFFF.
 * If no valid data is available, the reset value of MSB and LSB is read. */
#define BMI423_USR_GYR_DATA_X_MSB_GYR_X_31_16_MSK                                              UINT16_C(0xFFFF)
#define BMI423_USR_GYR_DATA_X_MSB_GYR_X_31_16_POS                                              UINT8_C(0x00)

/*! Gyrpscope Y axis LSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from 0xFF80_0001 to
 * 0x007F_FFFF.
 * If no valid data is available, the reset value of MSB and LSB is read. */
#define BMI423_USR_GYR_DATA_Y_LSB_GYR_Y_15_0_MSK                                               UINT16_C(0xFFFF)
#define BMI423_USR_GYR_DATA_Y_LSB_GYR_Y_15_0_POS                                               UINT8_C(0x00)

/*! Gyroscope Y axis MSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from 0xFF80_0001 to
 * 0x007F_FFFF.
 * If no valid data is available, the reset value of MSB and LSB is read. */
#define BMI423_USR_GYR_DATA_Y_MSB_GYR_Y_31_16_MSK                                              UINT16_C(0xFFFF)
#define BMI423_USR_GYR_DATA_Y_MSB_GYR_Y_31_16_POS                                              UINT8_C(0x00)

/*! Gyroscope Z axis LSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from 0xFF80_0001 to
 * 0x007F_FFFF.
 * If no valid data is available, the reset value of MSB and LSB is read. */
#define BMI423_USR_GYR_DATA_Z_LSB_GYR_Z_15_0_MSK                                               UINT16_C(0xFFFF)
#define BMI423_USR_GYR_DATA_Z_LSB_GYR_Z_15_0_POS                                               UINT8_C(0x00)

/*! Gyroscope Z axis MSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from 0xFF80_0001 to
 * 0x007F_FFFF.
 * If no valid data is available, the reset value of MSB and LSB is read. */
#define BMI423_USR_GYR_DATA_Z_MSB_GYR_Z_31_16_MSK                                              UINT16_C(0xFFFF)
#define BMI423_USR_GYR_DATA_Z_MSB_GYR_Z_31_16_POS                                              UINT8_C(0x00)

/*! Temperature sensor sample. T (°C) := temp/256 + 23. If no valid data is available, 0x8000 is read. */
#define BMI423_USR_TEMP_DATA_TEMPERATURE_MSK                                                   UINT16_C(0xFFFF)
#define BMI423_USR_TEMP_DATA_TEMPERATURE_POS                                                   UINT8_C(0x00)

/*! Sensor time data lsb. */
#define BMI423_USR_SENSORTIME_DATA_LSB_SENSORTIME_15_0_MSK                                     UINT16_C(0xFFFF)
#define BMI423_USR_SENSORTIME_DATA_LSB_SENSORTIME_15_0_POS                                     UINT8_C(0x00)

/*! Sensor time data msb. */
#define BMI423_USR_SENSORTIME_DATA_MSB_SENSORTIME_23_16_MSK                                    UINT8_C(0xFF)
#define BMI423_USR_SENSORTIME_DATA_MSB_SENSORTIME_23_16_POS                                    UINT8_C(0x00)

/*! Accelerometer data ready interrupt status */
#define BMI423_USR_INT_STATUS_INT1_DRDY_ACC_INT1_MSK                                           UINT8_C(0x01)
#define BMI423_USR_INT_STATUS_INT1_DRDY_ACC_INT1_POS                                           UINT8_C(0x00)

/*! Gyroscope data ready interrupt status */
#define BMI423_USR_INT_STATUS_INT1_DRDY_GYR_INT1_MSK                                           UINT8_C(0x02)
#define BMI423_USR_INT_STATUS_INT1_DRDY_GYR_INT1_POS                                           UINT8_C(0x01)

/*! Temperature data ready/drive_st (selectable through select register from INT_CONF register) interrupt status */
#define BMI423_USR_INT_STATUS_INT1_DRDY_TEMP_INT1_MSK                                          UINT8_C(0x08)
#define BMI423_USR_INT_STATUS_INT1_DRDY_TEMP_INT1_POS                                          UINT8_C(0x03)

/*! FIFO watermark interrupt status */
#define BMI423_USR_INT_STATUS_INT1_FIFO_WM_INT1_MSK                                            UINT8_C(0x20)
#define BMI423_USR_INT_STATUS_INT1_FIFO_WM_INT1_POS                                            UINT8_C(0x05)

/*! FIFO full interrupt status */
#define BMI423_USR_INT_STATUS_INT1_FIFO_FULL_INT1_MSK                                          UINT8_C(0x40)
#define BMI423_USR_INT_STATUS_INT1_FIFO_FULL_INT1_POS                                          UINT8_C(0x06)

/*! Low power wake up interrupt status */
#define BMI423_USR_INT_STATUS_INT1_LP_WUP_INT1_MSK                                             UINT8_C(0x80)
#define BMI423_USR_INT_STATUS_INT1_LP_WUP_INT1_POS                                             UINT8_C(0x07)

/*! Multiplexed interrupt status for step detector, step counter watermark and significant motion */
#define BMI423_USR_INT_STATUS_INT1_SD_SCWM_SIGMO_INT1_MSK                                      UINT16_C(0x100)
#define BMI423_USR_INT_STATUS_INT1_SD_SCWM_SIGMO_INT1_POS                                      UINT8_C(0x08)

/*! Generic interrupt instance (1, 2, 3 and 4) interrupt status */
#define BMI423_USR_INT_STATUS_INT1_GEN_INT_INT1_MSK                                            UINT16_C(0x200)
#define BMI423_USR_INT_STATUS_INT1_GEN_INT_INT1_POS                                            UINT8_C(0x09)

/*! Tap detector interrupt status */
#define BMI423_USR_INT_STATUS_INT1_TAP_DET_INT1_MSK                                            UINT16_C(0x400)
#define BMI423_USR_INT_STATUS_INT1_TAP_DET_INT1_POS                                            UINT8_C(0x0A)

/*! Wrist wear wakeup and wrist gesture detection interrupt status */
#define BMI423_USR_INT_STATUS_INT1_WWW_WGD_INT1_MSK                                            UINT16_C(0x800)
#define BMI423_USR_INT_STATUS_INT1_WWW_WGD_INT1_POS                                            UINT8_C(0x0B)

/*! Activity change interrupt status */
#define BMI423_USR_INT_STATUS_INT1_ACTIVITY_CHANGE_INT1_MSK                                    UINT16_C(0x1000)
#define BMI423_USR_INT_STATUS_INT1_ACTIVITY_CHANGE_INT1_POS                                    UINT8_C(0x0C)

/*! Voice activity detection interrupt status */
#define BMI423_USR_INT_STATUS_INT1_VAD_INT1_MSK                                                UINT16_C(0x2000)
#define BMI423_USR_INT_STATUS_INT1_VAD_INT1_POS                                                UINT8_C(0x0D)

/*! Command execution status */
#define BMI423_USR_INT_STATUS_INT1_CMD_EXE_INT1_MSK                                            UINT16_C(0x8000)
#define BMI423_USR_INT_STATUS_INT1_CMD_EXE_INT1_POS                                            UINT8_C(0x0F)

/*! Accelerometer data ready interrupt status */
#define BMI423_USR_INT_STATUS_INT2_DRDY_ACC_INT2_MSK                                           UINT8_C(0x01)
#define BMI423_USR_INT_STATUS_INT2_DRDY_ACC_INT2_POS                                           UINT8_C(0x00)

/*! Gyroscope data ready interrupt status */
#define BMI423_USR_INT_STATUS_INT2_DRDY_GYR_INT2_MSK                                           UINT8_C(0x02)
#define BMI423_USR_INT_STATUS_INT2_DRDY_GYR_INT2_POS                                           UINT8_C(0x01)

/*! Temperature data ready/drive_st (selectable through select register from INT_CONF register) interrupt status */
#define BMI423_USR_INT_STATUS_INT2_DRDY_TEMP_INT2_MSK                                          UINT8_C(0x08)
#define BMI423_USR_INT_STATUS_INT2_DRDY_TEMP_INT2_POS                                          UINT8_C(0x03)

/*! FIFO watermark interrupt status */
#define BMI423_USR_INT_STATUS_INT2_FIFO_WM_INT2_MSK                                            UINT8_C(0x20)
#define BMI423_USR_INT_STATUS_INT2_FIFO_WM_INT2_POS                                            UINT8_C(0x05)

/*! FIFO full interrupt status */
#define BMI423_USR_INT_STATUS_INT2_FIFO_FULL_INT2_MSK                                          UINT8_C(0x40)
#define BMI423_USR_INT_STATUS_INT2_FIFO_FULL_INT2_POS                                          UINT8_C(0x06)

/*! Low power wake up interrupt status */
#define BMI423_USR_INT_STATUS_INT2_LP_WUP_INT2_MSK                                             UINT8_C(0x80)
#define BMI423_USR_INT_STATUS_INT2_LP_WUP_INT2_POS                                             UINT8_C(0x07)

/*! Multiplexed interrupt status for step detector, step counter watermark and significant motion */
#define BMI423_USR_INT_STATUS_INT2_SD_SCWM_SIGMO_INT2_MSK                                      UINT16_C(0x100)
#define BMI423_USR_INT_STATUS_INT2_SD_SCWM_SIGMO_INT2_POS                                      UINT8_C(0x08)

/*! Generic interrupt instance (1, 2, 3 and 4) interrupt status */
#define BMI423_USR_INT_STATUS_INT2_GEN_INT_INT2_MSK                                            UINT16_C(0x200)
#define BMI423_USR_INT_STATUS_INT2_GEN_INT_INT2_POS                                            UINT8_C(0x09)

/*! Tap detector interrupt status */
#define BMI423_USR_INT_STATUS_INT2_TAP_DET_INT2_MSK                                            UINT16_C(0x400)
#define BMI423_USR_INT_STATUS_INT2_TAP_DET_INT2_POS                                            UINT8_C(0x0A)

/*! Wrist wear wakeup and wrist gesture detection interrupt status */
#define BMI423_USR_INT_STATUS_INT2_WWW_WGD_INT2_MSK                                            UINT16_C(0x800)
#define BMI423_USR_INT_STATUS_INT2_WWW_WGD_INT2_POS                                            UINT8_C(0x0B)

/*! Activity change interrupt status */
#define BMI423_USR_INT_STATUS_INT2_ACTIVITY_CHANGE_INT2_MSK                                    UINT16_C(0x1000)
#define BMI423_USR_INT_STATUS_INT2_ACTIVITY_CHANGE_INT2_POS                                    UINT8_C(0x0C)

/*! Voice activity detection interrupt status */
#define BMI423_USR_INT_STATUS_INT2_VAD_INT2_MSK                                                UINT16_C(0x2000)
#define BMI423_USR_INT_STATUS_INT2_VAD_INT2_POS                                                UINT8_C(0x0D)

/*! Command execution status */
#define BMI423_USR_INT_STATUS_INT2_CMD_EXE_INT2_MSK                                            UINT16_C(0x8000)
#define BMI423_USR_INT_STATUS_INT2_CMD_EXE_INT2_POS                                            UINT8_C(0x0F)

/*! Accelerometer data ready interrupt status */
#define BMI423_USR_INT_STATUS_IBI_DRDY_ACC_IBI_MSK                                             UINT8_C(0x01)
#define BMI423_USR_INT_STATUS_IBI_DRDY_ACC_IBI_POS                                             UINT8_C(0x00)

/*! Gyroscope data ready interrupt status */
#define BMI423_USR_INT_STATUS_IBI_DRDY_GYR_IBI_MSK                                             UINT8_C(0x02)
#define BMI423_USR_INT_STATUS_IBI_DRDY_GYR_IBI_POS                                             UINT8_C(0x01)

/*! Temperature data ready/drive_st (selectable through select register from INT_CONF register) interrupt status */
#define BMI423_USR_INT_STATUS_IBI_DRDY_TEMP_IBI_MSK                                            UINT8_C(0x08)
#define BMI423_USR_INT_STATUS_IBI_DRDY_TEMP_IBI_POS                                            UINT8_C(0x03)

/*! FIFO watermark interrupt status */
#define BMI423_USR_INT_STATUS_IBI_FIFO_WM_IBI_MSK                                              UINT8_C(0x20)
#define BMI423_USR_INT_STATUS_IBI_FIFO_WM_IBI_POS                                              UINT8_C(0x05)

/*! FIFO full interrupt status */
#define BMI423_USR_INT_STATUS_IBI_FIFO_FULL_IBI_MSK                                            UINT8_C(0x40)
#define BMI423_USR_INT_STATUS_IBI_FIFO_FULL_IBI_POS                                            UINT8_C(0x06)

/*! Low power wake up interrupt status */
#define BMI423_USR_INT_STATUS_IBI_LP_WUP_IBI_MSK                                               UINT8_C(0x80)
#define BMI423_USR_INT_STATUS_IBI_LP_WUP_IBI_POS                                               UINT8_C(0x07)

/*! Multiplexed interrupt status for step detector, step counter watermark and significant motion */
#define BMI423_USR_INT_STATUS_IBI_SD_SCWM_SIGMO_IBI_MSK                                        UINT16_C(0x100)
#define BMI423_USR_INT_STATUS_IBI_SD_SCWM_SIGMO_IBI_POS                                        UINT8_C(0x08)

/*! Generic interrupt instance (1, 2, 3 and 4) interrupt status */
#define BMI423_USR_INT_STATUS_IBI_GEN_INT_IBI_MSK                                              UINT16_C(0x200)
#define BMI423_USR_INT_STATUS_IBI_GEN_INT_IBI_POS                                              UINT8_C(0x09)

/*! Tap detector interrupt status */
#define BMI423_USR_INT_STATUS_IBI_TAP_DET_IBI_MSK                                              UINT16_C(0x400)
#define BMI423_USR_INT_STATUS_IBI_TAP_DET_IBI_POS                                              UINT8_C(0x0A)

/*! Wrist wear wakeup and wrist gesture detection interrupt status */
#define BMI423_USR_INT_STATUS_IBI_WWW_WGD_IBI_MSK                                              UINT16_C(0x800)
#define BMI423_USR_INT_STATUS_IBI_WWW_WGD_IBI_POS                                              UINT8_C(0x0B)

/*! Activity change interrupt status */
#define BMI423_USR_INT_STATUS_IBI_ACTIVITY_CHANGE_IBI_MSK                                      UINT16_C(0x1000)
#define BMI423_USR_INT_STATUS_IBI_ACTIVITY_CHANGE_IBI_POS                                      UINT8_C(0x0C)

/*! Voice activity detection interrupt status */
#define BMI423_USR_INT_STATUS_IBI_VAD_IBI_MSK                                                  UINT16_C(0x2000)
#define BMI423_USR_INT_STATUS_IBI_VAD_IBI_POS                                                  UINT8_C(0x0D)

/*! Command execution status */
#define BMI423_USR_INT_STATUS_IBI_CMD_EXE_IBI_MSK                                              UINT16_C(0x8000)
#define BMI423_USR_INT_STATUS_IBI_CMD_EXE_IBI_POS                                              UINT8_C(0x0F)

/*! Status of step detection */
#define BMI423_USR_FEATURE_STATUS_0_STATUS_STEP_DETECT_MSK                                     UINT8_C(0x01)
#define BMI423_USR_FEATURE_STATUS_0_STATUS_STEP_DETECT_POS                                     UINT8_C(0x00)

/*! Status of step counter watermark event */
#define BMI423_USR_FEATURE_STATUS_0_STATUS_SC_WATERMARK_MSK                                    UINT8_C(0x02)
#define BMI423_USR_FEATURE_STATUS_0_STATUS_SC_WATERMARK_POS                                    UINT8_C(0x01)

/*! Status of significant motion event */
#define BMI423_USR_FEATURE_STATUS_0_STATUS_SIG_MOTION_MSK                                      UINT8_C(0x04)
#define BMI423_USR_FEATURE_STATUS_0_STATUS_SIG_MOTION_POS                                      UINT8_C(0x02)

/*! Status of any-motion event */
#define BMI423_USR_FEATURE_STATUS_0_STATUS_ANY_MOTION_MSK                                      UINT8_C(0x08)
#define BMI423_USR_FEATURE_STATUS_0_STATUS_ANY_MOTION_POS                                      UINT8_C(0x03)

/*! Status of no-motion event */
#define BMI423_USR_FEATURE_STATUS_0_STATUS_NO_MOTION_MSK                                       UINT8_C(0x10)
#define BMI423_USR_FEATURE_STATUS_0_STATUS_NO_MOTION_POS                                       UINT8_C(0x04)

/*! Status of low-g event */
#define BMI423_USR_FEATURE_STATUS_0_STATUS_LOW_G_MSK                                           UINT8_C(0x20)
#define BMI423_USR_FEATURE_STATUS_0_STATUS_LOW_G_POS                                           UINT8_C(0x05)

/*! Status of high-g event */
#define BMI423_USR_FEATURE_STATUS_0_STATUS_HIGH_G_MSK                                          UINT8_C(0x40)
#define BMI423_USR_FEATURE_STATUS_0_STATUS_HIGH_G_POS                                          UINT8_C(0x06)

/*! Status of single tap */
#define BMI423_USR_FEATURE_STATUS_0_STATUS_SINGLE_TAP_MSK                                      UINT8_C(0x80)
#define BMI423_USR_FEATURE_STATUS_0_STATUS_SINGLE_TAP_POS                                      UINT8_C(0x07)

/*! Status of double tap */
#define BMI423_USR_FEATURE_STATUS_0_STATUS_DOUBLE_TAP_MSK                                      UINT16_C(0x100)
#define BMI423_USR_FEATURE_STATUS_0_STATUS_DOUBLE_TAP_POS                                      UINT8_C(0x08)

/*! Status of triple tap */
#define BMI423_USR_FEATURE_STATUS_0_STATUS_TRIPLE_TAP_MSK                                      UINT16_C(0x200)
#define BMI423_USR_FEATURE_STATUS_0_STATUS_TRIPLE_TAP_POS                                      UINT8_C(0x09)

/*! Status of Wrist wear wakeup or drop gesture */
#define BMI423_USR_FEATURE_STATUS_1_STATUS_WW_WAKEUP_DROP_MSK                                  UINT8_C(0x03)
#define BMI423_USR_FEATURE_STATUS_1_STATUS_WW_WAKEUP_DROP_POS                                  UINT8_C(0x00)

/*! Detected wrist gesture */
#define BMI423_USR_FEATURE_STATUS_1_WRIST_GESTURE_MSK                                          UINT8_C(0x0C)
#define BMI423_USR_FEATURE_STATUS_1_WRIST_GESTURE_POS                                          UINT8_C(0x02)

/*! Detected activity from activity recognizer */
#define BMI423_USR_FEATURE_STATUS_1_DETECTED_ACTIVITY_MSK                                      UINT8_C(0x70)
#define BMI423_USR_FEATURE_STATUS_1_DETECTED_ACTIVITY_POS                                      UINT8_C(0x04)

/*! Lower 16-bits of the step count value */
#define BMI423_USR_FEATURE_STATUS_2_STEP_COUNT_15_0_MSK                                        UINT16_C(0xFFFF)
#define BMI423_USR_FEATURE_STATUS_2_STEP_COUNT_15_0_POS                                        UINT8_C(0x00)

/*! Step count value bits 17 to 21 */
#define BMI423_USR_FEATURE_STATUS_3_STEP_COUNT_20_16_MSK                                       UINT8_C(0x1F)
#define BMI423_USR_FEATURE_STATUS_3_STEP_COUNT_20_16_POS                                       UINT8_C(0x00)

/*! Current operating state of the feature engine.
 * When feature engine is abruptly disabled via FEAT_ENG_GLOB_CTRL, previous operating state will be retained. */
#define BMI423_USR_FEATURE_IO_0_FEAT_ENG_STATE_MSK                                             UINT8_C(0x03)
#define BMI423_USR_FEATURE_IO_0_FEAT_ENG_STATE_POS                                             UINT8_C(0x00)

/*! Feature / functionality being executed or last executed by the feature engine with command trigger. */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_FEATURE_MSK                                       UINT8_C(0x7C)
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_FEATURE_POS                                       UINT8_C(0x02)

/*! Status indicator on command handling.
 * When a command is received and accepted for processing, the status shall be set to BUSY
 * Status shall be set to READY on completion of the command processing (Outcome can be success / failure) */
#define BMI423_USR_FEATURE_IO_0_CMD_HANDLER_MSK                                                UINT8_C(0x80)
#define BMI423_USR_FEATURE_IO_0_CMD_HANDLER_POS                                                UINT8_C(0x07)

/*! Upon completion of the command processing, host shall be notified about the outcome of the command processing.
 * Feature processing can complete SUCCESS or FAILURE with ERROR. */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_MSK                                               UINT16_C(0x1F00)
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_POS                                               UINT8_C(0x08)

/*! When a command is triggered by host, host shall be notified about the status of command acceptance. Command is
 * ignored when a previously received command processing is still on-going. */
#define BMI423_USR_FEATURE_IO_0_CMD_STATUS_MSK                                                 UINT16_C(0x2000)
#define BMI423_USR_FEATURE_IO_0_CMD_STATUS_POS                                                 UINT8_C(0x0D)

/*! Accelerometer ODR compatibility status with features */
#define BMI423_USR_FEATURE_IO_0_WRNG_ACC_ODR_MSK                                               UINT16_C(0x4000)
#define BMI423_USR_FEATURE_IO_0_WRNG_ACC_ODR_POS                                               UINT8_C(0x0E)

/*! Accelerometer range compatibility status with features */
#define BMI423_USR_FEATURE_IO_0_WRNG_ACC_RANGE_MSK                                             UINT16_C(0x8000)
#define BMI423_USR_FEATURE_IO_0_WRNG_ACC_RANGE_POS                                             UINT8_C(0x0F)

/*! Feature / functionality to be executed by the feature engine with command trigger. */
#define BMI423_USR_FEATURE_IO_1_CMD_FEATURE_SELECT_MSK                                         UINT8_C(0x7C)
#define BMI423_USR_FEATURE_IO_1_CMD_FEATURE_SELECT_POS                                         UINT8_C(0x02)

/*! Feature selection for transition switch from alt config to user config */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_MSK                                        UINT16_C(0x780)
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_POS                                        UINT8_C(0x07)

/*! Feature selection for transition switch from user config to alt config */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_MSK                                        UINT16_C(0x7800)
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_POS                                        UINT8_C(0x0B)

/*! Disable feature engine and FIFO after switch to mode with Low Power Wake Up exit condition */
#define BMI423_USR_FEATURE_IO_1_DIS_FEAT_ENG_FIFO_ON_SWITCH_MSK                                UINT16_C(0x8000)
#define BMI423_USR_FEATURE_IO_1_DIS_FEAT_ENG_FIFO_ON_SWITCH_POS                                UINT8_C(0x0F)

/*! Enable / disable the step detection */
#define BMI423_USR_FEATURE_IO_2_EN_STEP_DETECT_MSK                                             UINT8_C(0x01)
#define BMI423_USR_FEATURE_IO_2_EN_STEP_DETECT_POS                                             UINT8_C(0x00)

/*! Enable / disable the step counting */
#define BMI423_USR_FEATURE_IO_2_EN_STEP_COUNT_MSK                                              UINT8_C(0x02)
#define BMI423_USR_FEATURE_IO_2_EN_STEP_COUNT_POS                                              UINT8_C(0x01)

/*! Enable / disable significant motion feature */
#define BMI423_USR_FEATURE_IO_2_EN_SIG_MOTION_MSK                                              UINT8_C(0x04)
#define BMI423_USR_FEATURE_IO_2_EN_SIG_MOTION_POS                                              UINT8_C(0x02)

/*! Enable / disable the generic interrupt any-motion */
#define BMI423_USR_FEATURE_IO_2_EN_GEN_INT_ANYMO_MSK                                           UINT8_C(0x08)
#define BMI423_USR_FEATURE_IO_2_EN_GEN_INT_ANYMO_POS                                           UINT8_C(0x03)

/*! Enable / disable the generic interrupt no-motion */
#define BMI423_USR_FEATURE_IO_2_EN_GEN_INT_NOMO_MSK                                            UINT8_C(0x10)
#define BMI423_USR_FEATURE_IO_2_EN_GEN_INT_NOMO_POS                                            UINT8_C(0x04)

/*! Enable / disable the generic interrupt low-g */
#define BMI423_USR_FEATURE_IO_2_EN_GEN_INT_LOWG_MSK                                            UINT8_C(0x20)
#define BMI423_USR_FEATURE_IO_2_EN_GEN_INT_LOWG_POS                                            UINT8_C(0x05)

/*! Enable / disable the generic interrupt high-g */
#define BMI423_USR_FEATURE_IO_2_EN_GEN_INT_HIGHG_MSK                                           UINT8_C(0x40)
#define BMI423_USR_FEATURE_IO_2_EN_GEN_INT_HIGHG_POS                                           UINT8_C(0x06)

/*! Enable / disable the single-tap detection by tap detector */
#define BMI423_USR_FEATURE_IO_2_EN_SINGLE_TAP_MSK                                              UINT8_C(0x80)
#define BMI423_USR_FEATURE_IO_2_EN_SINGLE_TAP_POS                                              UINT8_C(0x07)

/*! Enable / disable the double-tap detection by tap detector */
#define BMI423_USR_FEATURE_IO_2_EN_DOUBLE_TAP_MSK                                              UINT16_C(0x100)
#define BMI423_USR_FEATURE_IO_2_EN_DOUBLE_TAP_POS                                              UINT8_C(0x08)

/*! Enable / disable the triple-tap detection by tap detector */
#define BMI423_USR_FEATURE_IO_2_EN_TRIPLE_TAP_MSK                                              UINT16_C(0x200)
#define BMI423_USR_FEATURE_IO_2_EN_TRIPLE_TAP_POS                                              UINT8_C(0x09)

/*! Enable / disable the wrist wear wakeup gesture */
#define BMI423_USR_FEATURE_IO_2_EN_WW_WAKEUP_MSK                                               UINT16_C(0x400)
#define BMI423_USR_FEATURE_IO_2_EN_WW_WAKEUP_POS                                               UINT8_C(0x0A)

/*! Enable / disable the wrist gesture detector */
#define BMI423_USR_FEATURE_IO_2_EN_WG_DETECTOR_MSK                                             UINT16_C(0x800)
#define BMI423_USR_FEATURE_IO_2_EN_WG_DETECTOR_POS                                             UINT8_C(0x0B)

/*! Enable / disable the activity recognizer */
#define BMI423_USR_FEATURE_IO_2_EN_ACTIVITY_RECOGNIZER_MSK                                     UINT16_C(0x1000)
#define BMI423_USR_FEATURE_IO_2_EN_ACTIVITY_RECOGNIZER_POS                                     UINT8_C(0x0C)

/*! Enable / disable voice activity detector */
#define BMI423_USR_FEATURE_IO_2_EN_VAD_MSK                                                     UINT16_C(0x2000)
#define BMI423_USR_FEATURE_IO_2_EN_VAD_POS                                                     UINT8_C(0x0D)

/*! Write 1 to this bit to apply modifications in FEATURE_IO_x registers. Reads as 1 if changes to FEATURE_IO_x are not
 * yet applied. */
#define BMI423_USR_FEAT_ENG_SYNC_FEATURE_IO_SYNC_MSK                                           UINT8_C(0x01)
#define BMI423_USR_FEAT_ENG_SYNC_FEATURE_IO_SYNC_POS                                           UINT8_C(0x00)

/*! Current fill level of FIFO buffer. An empty FIFO corresponds to 0x000. The word counter may be reset by reading out
 * all frames from the FIFO buffer or when the FIFO is reset through fifo_flush. The word counter is updated each time a
 * complete frame was read or written. */
#define BMI423_USR_FIFO_FILL_LVL_FIFO_FILL_LVL_MSK                                             UINT16_C(0xFFF)
#define BMI423_USR_FIFO_FILL_LVL_FIFO_FILL_LVL_POS                                             UINT8_C(0x00)

/*! FIFO read data (16 bits). Data format depends on the setting of register FIFO_CONF. The FIFO data are organized in
 * frames. The new data flag is preserved. Read burst access must be used, the address will not increment when the read
 * burst reads at the address of FIFO_DATA. When a frame is only partially read out it is retransmitted including the
 * header at the next readout. When the FIFO is inactive or read empty, 0x8000 is read out as the empty indentifier. */
#define BMI423_USR_FIFO_DATA_FIFO_DATA_MSK                                                     UINT16_C(0xFFFF)
#define BMI423_USR_FIFO_DATA_FIFO_DATA_POS                                                     UINT8_C(0x00)

/*! IIR filter order select */
#define BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE_MSK                                             UINT8_C(0x03)
#define BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE_POS                                             UINT8_C(0x00)

/*! Enables saturation flag capture for accel */
#define BMI423_USR_FILTER_CONF_ACC_SAT_FLAG_EN_MSK                                             UINT8_C(0x08)
#define BMI423_USR_FILTER_CONF_ACC_SAT_FLAG_EN_POS                                             UINT8_C(0x03)

/*! IIR filter order select */
#define BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE_MSK                                             UINT16_C(0x300)
#define BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE_POS                                             UINT8_C(0x08)

/*! Enables saturation flag capture for gyroscope */
#define BMI423_USR_FILTER_CONF_GYR_SAT_FLAG_EN_MSK                                             UINT16_C(0x800)
#define BMI423_USR_FILTER_CONF_GYR_SAT_FLAG_EN_POS                                             UINT8_C(0x0B)

/*! Sample rate (ODR) in Hz */
#define BMI423_USR_ACC_CONF_ACC_ODR_MSK                                                        UINT8_C(0x0F)
#define BMI423_USR_ACC_CONF_ACC_ODR_POS                                                        UINT8_C(0x00)

/*! Full scale resolution */
#define BMI423_USR_ACC_CONF_ACC_RANGE_MSK                                                      UINT8_C(0x70)
#define BMI423_USR_ACC_CONF_ACC_RANGE_POS                                                      UINT8_C(0x04)

/*! Configure the -3dB cut-off frequency for the accelerometer */
#define BMI423_USR_ACC_CONF_ACC_BW_MSK                                                         UINT16_C(0x380)
#define BMI423_USR_ACC_CONF_ACC_BW_POS                                                         UINT8_C(0x07)

/*! Numbers of samples to be averaged */
#define BMI423_USR_ACC_CONF_ACC_AVG_NUM_MSK                                                    UINT16_C(0x1C00)
#define BMI423_USR_ACC_CONF_ACC_AVG_NUM_POS                                                    UINT8_C(0x0A)

/*! Operation modes for the accelerometer */
#define BMI423_USR_ACC_CONF_ACC_MODE_MSK                                                       UINT16_C(0xE000)
#define BMI423_USR_ACC_CONF_ACC_MODE_POS                                                       UINT8_C(0x0D)

/*! Sample rate (ODR) in Hz */
#define BMI423_USR_GYR_CONF_GYR_ODR_MSK                                                        UINT8_C(0x0F)
#define BMI423_USR_GYR_CONF_GYR_ODR_POS                                                        UINT8_C(0x00)

/*! Full scale resolution */
#define BMI423_USR_GYR_CONF_GYR_RANGE_MSK                                                      UINT8_C(0x70)
#define BMI423_USR_GYR_CONF_GYR_RANGE_POS                                                      UINT8_C(0x04)

/*! Configure the -3dB cut-off frequency for the gyroscope */
#define BMI423_USR_GYR_CONF_GYR_BW_MSK                                                         UINT16_C(0x380)
#define BMI423_USR_GYR_CONF_GYR_BW_POS                                                         UINT8_C(0x07)

/*! Numbers of samples to be averaged */
#define BMI423_USR_GYR_CONF_GYR_AVG_NUM_MSK                                                    UINT16_C(0x1C00)
#define BMI423_USR_GYR_CONF_GYR_AVG_NUM_POS                                                    UINT8_C(0x0A)

/*! Operation modes for the gyroscope */
#define BMI423_USR_GYR_CONF_GYR_MODE_MSK                                                       UINT16_C(0xE000)
#define BMI423_USR_GYR_CONF_GYR_MODE_POS                                                       UINT8_C(0x0D)

/*! IIR filter order select */
#define BMI423_USR_ALT_FILTER_CONF_ALT_ACC_FILTER_TYPE_MSK                                     UINT8_C(0x03)
#define BMI423_USR_ALT_FILTER_CONF_ALT_ACC_FILTER_TYPE_POS                                     UINT8_C(0x00)

/*! IIR filter order select */
#define BMI423_USR_ALT_FILTER_CONF_ALT_GYR_FILTER_TYPE_MSK                                     UINT16_C(0x300)
#define BMI423_USR_ALT_FILTER_CONF_ALT_GYR_FILTER_TYPE_POS                                     UINT8_C(0x08)

/*! Sample rate (ODR) in Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_MSK                                                UINT8_C(0x0F)
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_POS                                                UINT8_C(0x00)

/*! Full scale resolution */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE_MSK                                              UINT8_C(0x70)
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE_POS                                              UINT8_C(0x04)

/*! Configure the -3dB cut-off frequency for the accelerometer */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW_MSK                                                 UINT16_C(0x380)
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW_POS                                                 UINT8_C(0x07)

/*! Numbers of samples to be averaged */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM_MSK                                            UINT16_C(0x1C00)
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM_POS                                            UINT8_C(0x0A)

/*! Operation modes for the accelerometer */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE_MSK                                               UINT16_C(0xE000)
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE_POS                                               UINT8_C(0x0D)

/*! Sample rate (ODR) in Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_MSK                                                UINT8_C(0x0F)
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_POS                                                UINT8_C(0x00)

/*! Full scale resolution */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE_MSK                                              UINT8_C(0x70)
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE_POS                                              UINT8_C(0x04)

/*! Configure the -3dB cut-off frequency for the gyroscope */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW_MSK                                                 UINT16_C(0x380)
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW_POS                                                 UINT8_C(0x07)

/*! Numbers of samples to be averaged */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM_MSK                                            UINT16_C(0x1C00)
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM_POS                                            UINT8_C(0x0A)

/*! Operation modes for the gyroscope */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE_MSK                                               UINT16_C(0xE000)
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE_POS                                               UINT8_C(0x0D)

/*! Enables switching possiblility to alternate configuration for accelerometer. */
#define BMI423_USR_ALT_CONF_ALT_ACC_EN_MSK                                                     UINT8_C(0x01)
#define BMI423_USR_ALT_CONF_ALT_ACC_EN_POS                                                     UINT8_C(0x00)

/*! Enables switching possiblility to alternate configuration for gyroscope. */
#define BMI423_USR_ALT_CONF_ALT_GYR_EN_MSK                                                     UINT16_C(0x100)
#define BMI423_USR_ALT_CONF_ALT_GYR_EN_POS                                                     UINT8_C(0x08)

/*! This field is reserved and should only be written with its reset value. */
#define BMI423_USR_ALT_CONF_RESERVED_MSK                                                       UINT16_C(0x4000)
#define BMI423_USR_ALT_CONF_RESERVED_POS                                                       UINT8_C(0x0E)

/*! If enabled, any write to ACC_CONF or GYR_CONF will instanly switch back to associated user configuration */
#define BMI423_USR_ALT_CONF_ALT_RST_CONF_WRITE_EN_MSK                                          UINT16_C(0x8000)
#define BMI423_USR_ALT_CONF_ALT_RST_CONF_WRITE_EN_POS                                          UINT8_C(0x0F)

/*! Accel is using ALT_ACC_CONF if set; ACC_CONF otherwise */
#define BMI423_USR_ALT_STATUS_ALT_ACC_ACTIVE_MSK                                               UINT8_C(0x01)
#define BMI423_USR_ALT_STATUS_ALT_ACC_ACTIVE_POS                                               UINT8_C(0x00)

/*! This field is reserved */
#define BMI423_USR_ALT_STATUS_RESERVED_A_MSK                                                   UINT8_C(0x06)
#define BMI423_USR_ALT_STATUS_RESERVED_A_POS                                                   UINT8_C(0x01)

/*! This field is reserved */
#define BMI423_USR_ALT_STATUS_RESERVED_B_MSK                                                   UINT8_C(0x70)
#define BMI423_USR_ALT_STATUS_RESERVED_B_POS                                                   UINT8_C(0x04)

/*! Gyro is using ALT_GYR_CONF if set; GYR_CONF otherwise */
#define BMI423_USR_ALT_STATUS_ALT_GYR_ACTIVE_MSK                                               UINT16_C(0x100)
#define BMI423_USR_ALT_STATUS_ALT_GYR_ACTIVE_POS                                               UINT8_C(0x08)

/*! This field is reserved */
#define BMI423_USR_ALT_STATUS_RESERVED_C_MSK                                                   UINT16_C(0x600)
#define BMI423_USR_ALT_STATUS_RESERVED_C_POS                                                   UINT8_C(0x09)

/*! This field is reserved */
#define BMI423_USR_ALT_STATUS_RESERVED_D_MSK                                                   UINT16_C(0x7000)
#define BMI423_USR_ALT_STATUS_RESERVED_D_POS                                                   UINT8_C(0x0C)

/*! Accel self-test status */
#define BMI423_USR_SELFTEST_STATUS_ACC_ST_STATUS_MSK                                           UINT8_C(0x03)
#define BMI423_USR_SELFTEST_STATUS_ACC_ST_STATUS_POS                                           UINT8_C(0x00)

/*! Gyro self-test status of sense channels */
#define BMI423_USR_SELFTEST_STATUS_GYR_ST_STATUS_MSK                                           UINT16_C(0xC00)
#define BMI423_USR_SELFTEST_STATUS_GYR_ST_STATUS_POS                                           UINT8_C(0x0A)

/*!  */
#define BMI423_USR_HIF_CONFIG_COR_CONFIG_MSK                                                   UINT8_C(0x01)
#define BMI423_USR_HIF_CONFIG_COR_CONFIG_POS                                                   UINT8_C(0x00)

/*! Trigger an interrupt when FIFO contains fifo_watermark words */
#define BMI423_USR_FIFO_WATERMARK_FIFO_WATERMARK_MSK                                           UINT16_C(0x7FF)
#define BMI423_USR_FIFO_WATERMARK_FIFO_WATERMARK_POS                                           UINT8_C(0x00)

/*! Configure whether to overwrite oldest samples when the FIFO data buffer is full */
#define BMI423_USR_FIFO_CONF_FIFO_STOP_ON_FULL_MSK                                             UINT8_C(0x01)
#define BMI423_USR_FIFO_CONF_FIFO_STOP_ON_FULL_POS                                             UINT8_C(0x00)

/*! Main switch to control whether the FIFO is enabled or not. */
#define BMI423_USR_FIFO_CONF_FIFO_EN_MSK                                                       UINT8_C(0x02)
#define BMI423_USR_FIFO_CONF_FIFO_EN_POS                                                       UINT8_C(0x01)

/*! Include 3D acceleration samples from the accelerometer in the FIFO data buffer frames. */
#define BMI423_USR_FIFO_CONF_FIFO_ACC_EN_MSK                                                   UINT16_C(0x100)
#define BMI423_USR_FIFO_CONF_FIFO_ACC_EN_POS                                                   UINT8_C(0x08)

/*! Include 3D angular rate samples from the gyroscope in the FIFO data buffer frames. */
#define BMI423_USR_FIFO_CONF_FIFO_GYR_EN_MSK                                                   UINT16_C(0x200)
#define BMI423_USR_FIFO_CONF_FIFO_GYR_EN_POS                                                   UINT8_C(0x09)

/*! Include temperature sensor data in the FIFO data buffer frames. */
#define BMI423_USR_FIFO_CONF_FIFO_TEMP_EN_MSK                                                  UINT16_C(0x800)
#define BMI423_USR_FIFO_CONF_FIFO_TEMP_EN_POS                                                  UINT8_C(0x0B)

/*! FIFO sensor time configuration */
#define BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_MSK                                              UINT16_C(0x3000)
#define BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_POS                                              UINT8_C(0x0C)

/*! Writing 0b1 clears the FIFO data buffer. */
#define BMI423_USR_FIFO_CTRL_FIFO_FLUSH_MSK                                                    UINT8_C(0x01)
#define BMI423_USR_FIFO_CTRL_FIFO_FLUSH_POS                                                    UINT8_C(0x00)

/*! Configure level of INT1 pin */
#define BMI423_USR_IO_INT_CTRL_INT1_LVL_MSK                                                    UINT8_C(0x01)
#define BMI423_USR_IO_INT_CTRL_INT1_LVL_POS                                                    UINT8_C(0x00)

/*! Configure behavior of INT1 pin */
#define BMI423_USR_IO_INT_CTRL_INT1_OD_MSK                                                     UINT8_C(0x02)
#define BMI423_USR_IO_INT_CTRL_INT1_OD_POS                                                     UINT8_C(0x01)

/*! Output enable for INT1 pin */
#define BMI423_USR_IO_INT_CTRL_INT1_OUTPUT_EN_MSK                                              UINT8_C(0x04)
#define BMI423_USR_IO_INT_CTRL_INT1_OUTPUT_EN_POS                                              UINT8_C(0x02)

/*! Configure level of INT2 pin */
#define BMI423_USR_IO_INT_CTRL_INT2_LVL_MSK                                                    UINT16_C(0x100)
#define BMI423_USR_IO_INT_CTRL_INT2_LVL_POS                                                    UINT8_C(0x08)

/*! Configure behavior of INT2 pin */
#define BMI423_USR_IO_INT_CTRL_INT2_OD_MSK                                                     UINT16_C(0x200)
#define BMI423_USR_IO_INT_CTRL_INT2_OD_POS                                                     UINT8_C(0x09)

/*! Output enable for INT2 pin */
#define BMI423_USR_IO_INT_CTRL_INT2_OUTPUT_EN_MSK                                              UINT16_C(0x400)
#define BMI423_USR_IO_INT_CTRL_INT2_OUTPUT_EN_POS                                              UINT8_C(0x0A)

/*! Configure interrupt output mode for pin INT1 */
#define BMI423_USR_INT_CONF_INT1_MODE_MSK                                                      UINT8_C(0x03)
#define BMI423_USR_INT_CONF_INT1_MODE_POS                                                      UINT8_C(0x00)

/*! Configure interrupt output mode for pin INT2 */
#define BMI423_USR_INT_CONF_INT2_MODE_MSK                                                      UINT16_C(0x300)
#define BMI423_USR_INT_CONF_INT2_MODE_POS                                                      UINT8_C(0x08)

/*! Accelerometer data ready interrupt mapping */
#define BMI423_USR_INT_MAP_HW_ACC_DRDY_INT_MAP_MSK                                             UINT8_C(0x03)
#define BMI423_USR_INT_MAP_HW_ACC_DRDY_INT_MAP_POS                                             UINT8_C(0x00)

/*! Gyroscope data ready interrupt mapping */
#define BMI423_USR_INT_MAP_HW_GYR_DRDY_INT_MAP_MSK                                             UINT8_C(0x0C)
#define BMI423_USR_INT_MAP_HW_GYR_DRDY_INT_MAP_POS                                             UINT8_C(0x02)

/*! Temperature data ready interrupt mapping */
#define BMI423_USR_INT_MAP_HW_TEMP_DRDY_INT_MAP_MSK                                            UINT8_C(0xC0)
#define BMI423_USR_INT_MAP_HW_TEMP_DRDY_INT_MAP_POS                                            UINT8_C(0x06)

/*! FIFO watermark interrupt mapping */
#define BMI423_USR_INT_MAP_HW_FIFO_WM_INT_MAP_MSK                                              UINT16_C(0xC00)
#define BMI423_USR_INT_MAP_HW_FIFO_WM_INT_MAP_POS                                              UINT8_C(0x0A)

/*! FIFO full interrupt mapping */
#define BMI423_USR_INT_MAP_HW_FIFO_FULL_INT_MAP_MSK                                            UINT16_C(0x3000)
#define BMI423_USR_INT_MAP_HW_FIFO_FULL_INT_MAP_POS                                            UINT8_C(0x0C)

/*! Low power wake up interrupt mapping */
#define BMI423_USR_INT_MAP_HW_LP_WUP_INT_MAP_MSK                                               UINT16_C(0xC000)
#define BMI423_USR_INT_MAP_HW_LP_WUP_INT_MAP_POS                                               UINT8_C(0x0E)

/*! Multiplexed interrupt mapping for step detector, step counter watermark and significant motion */
#define BMI423_USR_INT_MAP_FEAT_ENG_SD_SCWM_SIGMO_MAP_MSK                                      UINT8_C(0x03)
#define BMI423_USR_INT_MAP_FEAT_ENG_SD_SCWM_SIGMO_MAP_POS                                      UINT8_C(0x00)

/*! Generic interrupt mapping */
#define BMI423_USR_INT_MAP_FEAT_ENG_GEN_INT_MAP_MSK                                            UINT8_C(0x0C)
#define BMI423_USR_INT_MAP_FEAT_ENG_GEN_INT_MAP_POS                                            UINT8_C(0x02)

/*! Tap interrupt mapping */
#define BMI423_USR_INT_MAP_FEAT_ENG_TAP_INT_MAP_MSK                                            UINT8_C(0x30)
#define BMI423_USR_INT_MAP_FEAT_ENG_TAP_INT_MAP_POS                                            UINT8_C(0x04)

/*! Wrist wear wakeup and/or wrist gesture detector interrupt mapping */
#define BMI423_USR_INT_MAP_FEAT_ENG_WWW_WGD_INT_MAP_MSK                                        UINT8_C(0xC0)
#define BMI423_USR_INT_MAP_FEAT_ENG_WWW_WGD_INT_MAP_POS                                        UINT8_C(0x06)

/*! Activity change interrupt mapping */
#define BMI423_USR_INT_MAP_FEAT_ENG_ACT_CHANGE_MAP_MSK                                         UINT16_C(0x300)
#define BMI423_USR_INT_MAP_FEAT_ENG_ACT_CHANGE_MAP_POS                                         UINT8_C(0x08)

/*! Voice activity detection interrupt mapping */
#define BMI423_USR_INT_MAP_FEAT_ENG_VAD_MAP_MSK                                                UINT16_C(0xC00)
#define BMI423_USR_INT_MAP_FEAT_ENG_VAD_MAP_POS                                                UINT8_C(0x0A)

/*! Command execution interrupt mapping */
#define BMI423_USR_INT_MAP_FEAT_ENG_CMD_EXE_MAP_MSK                                            UINT16_C(0xC000)
#define BMI423_USR_INT_MAP_FEAT_ENG_CMD_EXE_MAP_POS                                            UINT8_C(0x0E)

/*! Enable LPWUP on X axis */
#define BMI423_USR_LPWUP_EN_LPWUP_X_EN_MSK                                                     UINT8_C(0x01)
#define BMI423_USR_LPWUP_EN_LPWUP_X_EN_POS                                                     UINT8_C(0x00)

/*! Enable LPWUP on Y axis */
#define BMI423_USR_LPWUP_EN_LPWUP_Y_EN_MSK                                                     UINT8_C(0x02)
#define BMI423_USR_LPWUP_EN_LPWUP_Y_EN_POS                                                     UINT8_C(0x01)

/*! Enable LPWUP on Z axis */
#define BMI423_USR_LPWUP_EN_LPWUP_Z_EN_MSK                                                     UINT8_C(0x04)
#define BMI423_USR_LPWUP_EN_LPWUP_Z_EN_POS                                                     UINT8_C(0x02)

/*! Enable LPWUP end detection (on all axes) */
#define BMI423_USR_LPWUP_EN_LPWUP_END_EN_MSK                                                   UINT8_C(0x08)
#define BMI423_USR_LPWUP_EN_LPWUP_END_EN_POS                                                   UINT8_C(0x03)

/*! LPWUP Threshold. TH = lpwup_ths * 1.95 mg + 0.97 mg */
#define BMI423_USR_LPWUP_CFG_LPWUP_THS_MSK                                                     UINT16_C(0x1FFF)
#define BMI423_USR_LPWUP_CFG_LPWUP_THS_POS                                                     UINT8_C(0x00)

/*! Sample count (duration) before LPWUP is triggered or its end detected. */
#define BMI423_USR_LPWUP_CFG_LPWUP_DUR_MSK                                                     UINT16_C(0xE000)
#define BMI423_USR_LPWUP_CFG_LPWUP_DUR_POS                                                     UINT8_C(0x0D)

/*! LPWUP detected on X axis */
#define BMI423_USR_LPWUP_STATUS_LPWUP_X_MSK                                                    UINT8_C(0x01)
#define BMI423_USR_LPWUP_STATUS_LPWUP_X_POS                                                    UINT8_C(0x00)

/*! LPWUP detected on Y axis */
#define BMI423_USR_LPWUP_STATUS_LPWUP_Y_MSK                                                    UINT8_C(0x02)
#define BMI423_USR_LPWUP_STATUS_LPWUP_Y_POS                                                    UINT8_C(0x01)

/*! LPWUP detected on Z axis */
#define BMI423_USR_LPWUP_STATUS_LPWUP_Z_MSK                                                    UINT8_C(0x04)
#define BMI423_USR_LPWUP_STATUS_LPWUP_Z_POS                                                    UINT8_C(0x02)

/*! LPWUP end detected all axes */
#define BMI423_USR_LPWUP_STATUS_LPWUP_END_MSK                                                  UINT8_C(0x08)
#define BMI423_USR_LPWUP_STATUS_LPWUP_END_POS                                                  UINT8_C(0x03)

/*! feature engine mode. Select the modes of operation. */
#define BMI423_USR_FEAT_ENG_GLOB_CTRL_FEAT_ENG_MODE_MSK                                        UINT8_C(0x03)
#define BMI423_USR_FEAT_ENG_GLOB_CTRL_FEAT_ENG_MODE_POS                                        UINT8_C(0x00)

/*! Controls whether the feature engine gets enabled upon a LP-WAKEUP event or not. */
#define BMI423_USR_FEAT_ENG_GLOB_CTRL_WAKE_ON_TRIG_MSK                                         UINT8_C(0x80)
#define BMI423_USR_FEAT_ENG_GLOB_CTRL_WAKE_ON_TRIG_POS                                         UINT8_C(0x07)

/*! This field is reserved and should only be written with its reset value. */
#define BMI423_USR_FEAT_ENG_GLOB_CTRL_RESERVED_MSK                                             UINT16_C(0xE000)
#define BMI423_USR_FEAT_ENG_GLOB_CTRL_RESERVED_POS                                             UINT8_C(0x0D)

/*! Start word address for a feature data transaction. This address must be set together with the feature data command.
 * The first feature data read or write is performed on this word address. The address will increment for each
 * subsequent read or write access by 1. Addresses are using word format (16-bit). */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_MSK                                             UINT16_C(0xFFF)
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_POS                                             UINT8_C(0x00)

/*! Command to initialize or terminate a feature data transaction. This control field only shows an effect when
 * feature_data_ready reads '1'. */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD_MSK                                              UINT16_C(0xC000)
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD_POS                                              UINT8_C(0x0E)

/*! Data to be written to the feature engine */
#define BMI423_USR_FEATURE_DATA_TX_DATA_TX_VALUE_MSK                                           UINT16_C(0xFFFF)
#define BMI423_USR_FEATURE_DATA_TX_DATA_TX_VALUE_POS                                           UINT8_C(0x00)

/*! Data to be read from the feature engine */
#define BMI423_USR_FEATURE_DATA_RX_DATA_RX_VALUE_MSK                                           UINT16_C(0xFFFF)
#define BMI423_USR_FEATURE_DATA_RX_DATA_RX_VALUE_POS                                           UINT8_C(0x00)

/*! feature engine is enabled but in HALT state, waiting for interrupts. */
#define BMI423_USR_FEAT_ENG_STATUS_FEAT_ENG_HALT_MSK                                           UINT8_C(0x01)
#define BMI423_USR_FEAT_ENG_STATUS_FEAT_ENG_HALT_POS                                           UINT8_C(0x00)

/*! This field is reserved */
#define BMI423_USR_FEAT_ENG_STATUS_RESERVED_MSK                                                UINT8_C(0x08)
#define BMI423_USR_FEAT_ENG_STATUS_RESERVED_POS                                                UINT8_C(0x03)

/*! feature engine has been enabled and the memory is powered. */
#define BMI423_USR_FEAT_ENG_STATUS_FEAT_ENG_RDY_MSK                                            UINT8_C(0x10)
#define BMI423_USR_FEAT_ENG_STATUS_FEAT_ENG_RDY_POS                                            UINT8_C(0x04)

/*! Feature data is ready to use. If this bit is 0, feature data access will not work. */
#define BMI423_USR_FEAT_ENG_STATUS_FEATURE_DATA_READY_MSK                                      UINT16_C(0x100)
#define BMI423_USR_FEAT_ENG_STATUS_FEATURE_DATA_READY_POS                                      UINT8_C(0x08)

/*! Feature data operation and data transactions are ongoing. */
#define BMI423_USR_FEAT_ENG_STATUS_FEATURE_DATA_ACTIVE_MSK                                     UINT16_C(0x200)
#define BMI423_USR_FEAT_ENG_STATUS_FEATURE_DATA_ACTIVE_POS                                     UINT8_C(0x09)

/*! Feature data out of bounds error. Cleared on next transaction. */
#define BMI423_USR_FEAT_ENG_STATUS_DATA_OOB_ERR_MSK                                            UINT16_C(0x400)
#define BMI423_USR_FEAT_ENG_STATUS_DATA_OOB_ERR_POS                                            UINT8_C(0x0A)

/*! Enable or disable the 3-wire mode for SPI protocol. */
#define BMI423_USR_IO_IF_CONF_SPI_MODE_MSK                                                     UINT8_C(0x01)
#define BMI423_USR_IO_IF_CONF_SPI_MODE_POS                                                     UINT8_C(0x00)

/*! Drive strength control for the output pads of the serial interface: 0:=weakest; 7:=strongest */
#define BMI423_USR_IO_PAD_STRENGTH_DRV_STR_MSK                                                 UINT8_C(0x07)
#define BMI423_USR_IO_PAD_STRENGTH_DRV_STR_POS                                                 UINT8_C(0x00)

/*! This field is reserved and should only be written with its reset value. */
#define BMI423_USR_IO_PAD_STRENGTH_RESERVED_MSK                                                UINT8_C(0x38)
#define BMI423_USR_IO_PAD_STRENGTH_RESERVED_POS                                                UINT8_C(0x03)

/*! Enable or disable the drive strength for SDX when interfacing via I2C.
 * 0b1: enables the default increased drive strength
 * 0b0: does not increase the drive strength */
#define BMI423_USR_IO_PAD_STRENGTH_I2C_BOOST_MSK                                               UINT8_C(0x40)
#define BMI423_USR_IO_PAD_STRENGTH_I2C_BOOST_POS                                               UINT8_C(0x06)

/*! Serial interface protocol force register. */
#define BMI423_USR_IO_PAD_STRENGTH_IF_PROTO_FORCE_MSK                                          UINT16_C(0x1800)
#define BMI423_USR_IO_PAD_STRENGTH_IF_PROTO_FORCE_POS                                          UINT8_C(0x0B)

/*! ODR clock deviation. Part-individual signed value. odr_deviation [%] = LSB * 0.084375 % (-1.35%..+1.27%) */
#define BMI423_USR_IO_ODR_DEVIATION_ODR_DEVIATION_MSK                                          UINT8_C(0x1F)
#define BMI423_USR_IO_ODR_DEVIATION_ODR_DEVIATION_POS                                          UINT8_C(0x00)

/*! Fatal Error, chip is not in operational state (Boot-failure). This flag will be reset only by power-on-reset or
 * softreset. */
#define BMI423_USR_LEG_ERR_REG_LEG_FATAL_ERR_MSK                                               UINT8_C(0x01)
#define BMI423_USR_LEG_ERR_REG_LEG_FATAL_ERR_POS                                               UINT8_C(0x00)

/*! Gyroscope not operational due to error conditions. This flag will be cleared if gyro is configured to DISABLE by the
 * user. */
#define BMI423_USR_LEG_ERR_REG_LEG_GYR_ERR_MSK                                                 UINT8_C(0x02)
#define BMI423_USR_LEG_ERR_REG_LEG_GYR_ERR_POS                                                 UINT8_C(0x01)

/*! The command NVM_PROG failed. Bit is reset with next NVM_PROG command. */
#define BMI423_USR_LEG_ERR_REG_LEG_NVM_PROG_ERR_MSK                                            UINT8_C(0x08)
#define BMI423_USR_LEG_ERR_REG_LEG_NVM_PROG_ERR_POS                                            UINT8_C(0x03)

/*! Unsupported accelerometer configuration set by user. This flag will be reset when configuration has been corrected.
 * */
#define BMI423_USR_LEG_ERR_REG_LEG_ACC_CONF_ERR_MSK                                            UINT8_C(0x20)
#define BMI423_USR_LEG_ERR_REG_LEG_ACC_CONF_ERR_POS                                            UINT8_C(0x05)

/*! Unsupported gyroscope configuration set by user. This flag will be reset when configuration has been corrected. */
#define BMI423_USR_LEG_ERR_REG_LEG_GYR_CONF_ERR_MSK                                            UINT8_C(0x40)
#define BMI423_USR_LEG_ERR_REG_LEG_GYR_CONF_ERR_POS                                            UINT8_C(0x06)

/*! Invalid Broadcast Address/W (7'h7E/W) or Dynamic Address/RnW after DA assignment
 * Detect any of the following:
 * 7'h3E / W
 * 7'h5E / W
 * 7'h6E / W
 * 7'h76 / W
 * 7'h7A / W
 * 7'h7C / W
 * 7'h7F / W
 * 7'h7E / R
 * This flag is clear-on-read */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE0_ERR_MSK                                             UINT16_C(0x100)
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE0_ERR_POS                                             UINT8_C(0x08)

/*! CCC Code; Parity Check, using T-Bit; This flag is clear-on-read */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE1_ERR_MSK                                             UINT16_C(0x200)
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE1_ERR_POS                                             UINT8_C(0x09)

/*! Write Data; Parity Check, using T-Bit; This flag is clear-on-read */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE2_ERR_MSK                                             UINT16_C(0x400)
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE2_ERR_POS                                             UINT8_C(0x0A)

/*! Assigned Address during Dynamic Address Arbitration; Parity Check, using T-Bit; This flag is clear-on-read */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE3_ERR_MSK                                             UINT16_C(0x800)
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE3_ERR_POS                                             UINT8_C(0x0B)

/*! 7'h7E/R missing after Sr during Dynamic Address Arbitration;
 * Detect 7'h7E/R missing after Sr during Dynamic Address Arbitration
 * This flag is clear-on-read */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE4_ERR_MSK                                             UINT16_C(0x1000)
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE4_ERR_POS                                             UINT8_C(0x0C)

/*! Transaction after detecting CCC; Detect illegally formatted CCC;This flag is clear-on-read */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE5_ERR_MSK                                             UINT16_C(0x2000)
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE5_ERR_POS                                             UINT8_C(0x0D)

/*! CMD decoder status for 16bit representation. */
#define BMI423_USR_LEG_STATUS_LEG_CMD_RDY_MSK                                                  UINT8_C(0x02)
#define BMI423_USR_LEG_STATUS_LEG_CMD_RDY_POS                                                  UINT8_C(0x01)

/*! Data ready for Gyroscope. It gets reset, when LEG_STATUS register is read out */
#define BMI423_USR_LEG_STATUS_LEG_DRDY_GYR_MSK                                                 UINT8_C(0x08)
#define BMI423_USR_LEG_STATUS_LEG_DRDY_GYR_POS                                                 UINT8_C(0x03)

/*! Data ready for Accelerometer. It gets reset, when LEG_STATUS register is read out */
#define BMI423_USR_LEG_STATUS_LEG_DRDY_ACC_MSK                                                 UINT8_C(0x10)
#define BMI423_USR_LEG_STATUS_LEG_DRDY_ACC_POS                                                 UINT8_C(0x04)

/*! Flag is set only after POR. It gets reset, when LEG_STATUS register is read out */
#define BMI423_USR_LEG_STATUS_LEG_POR_DETECTED_MSK                                             UINT8_C(0x80)
#define BMI423_USR_LEG_STATUS_LEG_POR_DETECTED_POS                                             UINT8_C(0x07)

/*! Accelerometer X axis for 16bit representation. The data is signed 16 Bit, thus ranging from 0x8001 to 0x7FFF.
 * If no valid data is available, the reset value is read. */
#define BMI423_USR_LEG_ACC_DATA_X_LEG_ACC_X_MSK                                                UINT16_C(0xFFFF)
#define BMI423_USR_LEG_ACC_DATA_X_LEG_ACC_X_POS                                                UINT8_C(0x00)

/*! Accelerometer Y axis for 16bit representation. The data is signed 16 Bit, thus ranging from 0x8001 to 0x7FFF.
 * If no valid data is available, the reset value is read. */
#define BMI423_USR_LEG_ACC_DATA_Y_LEG_ACC_Y_MSK                                                UINT16_C(0xFFFF)
#define BMI423_USR_LEG_ACC_DATA_Y_LEG_ACC_Y_POS                                                UINT8_C(0x00)

/*! Accelerometer Z axis for 16bit representation. The data is signed 16 Bit, thus ranging from 0x8001 to 0x7FFF.
 * If no valid data is available, the reset value is read. */
#define BMI423_USR_LEG_ACC_DATA_Z_LEG_ACC_Z_MSK                                                UINT16_C(0xFFFF)
#define BMI423_USR_LEG_ACC_DATA_Z_LEG_ACC_Z_POS                                                UINT8_C(0x00)

/*! Gyroscope X axis for 16bit representation. The data is signed 16 Bit, thus ranging from 0x8001 to 0x7FFF.
 * If no valid data is available, the reset value is read. */
#define BMI423_USR_LEG_GYR_DATA_X_LEG_GYR_X_MSK                                                UINT16_C(0xFFFF)
#define BMI423_USR_LEG_GYR_DATA_X_LEG_GYR_X_POS                                                UINT8_C(0x00)

/*! Gyroscope Y axis for 16bit representation. The data is signed 16 Bit, thus ranging from 0x8001 to 0x7FFF.
 * If no valid data is available, the reset value is read. */
#define BMI423_USR_LEG_GYR_DATA_Y_LEG_GYR_Y_MSK                                                UINT16_C(0xFFFF)
#define BMI423_USR_LEG_GYR_DATA_Y_LEG_GYR_Y_POS                                                UINT8_C(0x00)

/*! Gyroscope Z axis for 16bit representation. The data is signed 16 Bit, thus ranging from 0x8001 to 0x7FFF.
 * If no valid data is available, the reset value is read. */
#define BMI423_USR_LEG_GYR_DATA_Z_LEG_GYR_Z_MSK                                                UINT16_C(0xFFFF)
#define BMI423_USR_LEG_GYR_DATA_Z_LEG_GYR_Z_POS                                                UINT8_C(0x00)

/*! Temperature sensor sample for 16bit representation. T (°C) := leg_temperature/256 + 23. If no valid data is
 * available, 0x8000 is read. */
#define BMI423_USR_LEG_TEMP_DATA_LEG_TEMPERATURE_MSK                                           UINT16_C(0xFFFF)
#define BMI423_USR_LEG_TEMP_DATA_LEG_TEMPERATURE_POS                                           UINT8_C(0x00)

/*! Sensor time data lsb for 16bit representation. */
#define BMI423_USR_LEG_SENSORTIME_DATA_LSB_LEG_SENSORTIME_15_0_MSK                             UINT16_C(0xFFFF)
#define BMI423_USR_LEG_SENSORTIME_DATA_LSB_LEG_SENSORTIME_15_0_POS                             UINT8_C(0x00)

/*! Sensor time data msb for 16bit representation. */
#define BMI423_USR_LEG_SENSORTIME_DATA_MSB_LEG_SENSORTIME_23_16_MSK                            UINT8_C(0xFF)
#define BMI423_USR_LEG_SENSORTIME_DATA_MSB_LEG_SENSORTIME_23_16_POS                            UINT8_C(0x00)

/*! Saturation flag for the accelerometer x axis */
#define BMI423_USR_SAT_FLAGS_SATF_ACC_X_MSK                                                    UINT8_C(0x01)
#define BMI423_USR_SAT_FLAGS_SATF_ACC_X_POS                                                    UINT8_C(0x00)

/*! Saturation flag for the accelerometer y axis */
#define BMI423_USR_SAT_FLAGS_SATF_ACC_Y_MSK                                                    UINT8_C(0x02)
#define BMI423_USR_SAT_FLAGS_SATF_ACC_Y_POS                                                    UINT8_C(0x01)

/*! Saturation flag for the accelerometer z axis */
#define BMI423_USR_SAT_FLAGS_SATF_ACC_Z_MSK                                                    UINT8_C(0x04)
#define BMI423_USR_SAT_FLAGS_SATF_ACC_Z_POS                                                    UINT8_C(0x02)

/*! Saturation flag for the gyroscope x axis */
#define BMI423_USR_SAT_FLAGS_SATF_GYR_X_MSK                                                    UINT8_C(0x08)
#define BMI423_USR_SAT_FLAGS_SATF_GYR_X_POS                                                    UINT8_C(0x03)

/*! Saturation flag for the gyroscope y axis */
#define BMI423_USR_SAT_FLAGS_SATF_GYR_Y_MSK                                                    UINT8_C(0x10)
#define BMI423_USR_SAT_FLAGS_SATF_GYR_Y_POS                                                    UINT8_C(0x04)

/*! Saturation flag for the gyroscope z axis */
#define BMI423_USR_SAT_FLAGS_SATF_GYR_Z_MSK                                                    UINT8_C(0x20)
#define BMI423_USR_SAT_FLAGS_SATF_GYR_Z_POS                                                    UINT8_C(0x05)

/*! Field for the temperature independent gyroscope re-scale, axis X: signed two's complement, 1 LSB = 0.097 % */
#define BMI423_USR_GYR_GAIN_X_GYR_GAIN_X_MSK                                                   UINT8_C(0xFF)
#define BMI423_USR_GYR_GAIN_X_GYR_GAIN_X_POS                                                   UINT8_C(0x00)

/*! Field for the temperature independent gyroscope re-scale, axis Y: signed two's complement, 1 LSB = 0.097 % */
#define BMI423_USR_GYR_GAIN_Y_GYR_GAIN_Y_MSK                                                   UINT8_C(0xFF)
#define BMI423_USR_GYR_GAIN_Y_GYR_GAIN_Y_POS                                                   UINT8_C(0x00)

/*! Field for the temperature independent gyroscope re-scale, axis Z: signed two's complement, 1 LSB = 0.097 % */
#define BMI423_USR_GYR_GAIN_Z_GYR_GAIN_Z_MSK                                                   UINT8_C(0xFF)
#define BMI423_USR_GYR_GAIN_Z_GYR_GAIN_Z_POS                                                   UINT8_C(0x00)

/*! Field for the temperature independent accelerometer re-scale, axis X: signed two's complement, 1 LSB = 0.097 % */
#define BMI423_USR_ACC_GAIN_X_ACC_GAIN_X_MSK                                                   UINT8_C(0xFF)
#define BMI423_USR_ACC_GAIN_X_ACC_GAIN_X_POS                                                   UINT8_C(0x00)

/*! Field for the temperature independent accelerometer re-scale, axis Y: signed two's complement, 1 LSB = 0.097 % */
#define BMI423_USR_ACC_GAIN_Y_ACC_GAIN_Y_MSK                                                   UINT8_C(0xFF)
#define BMI423_USR_ACC_GAIN_Y_ACC_GAIN_Y_POS                                                   UINT8_C(0x00)

/*! Field for the temperature independent accelerometer re-scale, axis Z: signed two's complement, 1 LSB = 0.097 % */
#define BMI423_USR_ACC_GAIN_Z_ACC_GAIN_Z_MSK                                                   UINT8_C(0xFF)
#define BMI423_USR_ACC_GAIN_Z_ACC_GAIN_Z_POS                                                   UINT8_C(0x00)

/*! Field for the gyroscope offset compensation, axis X: signed two's complement, 1 LSB = 122 mdps (value can only be
 * read or written while gyr_mode is not off). */
#define BMI423_USR_GYR_OFFS_X_GYR_OFFS_X_MSK                                                   UINT8_C(0xFF)
#define BMI423_USR_GYR_OFFS_X_GYR_OFFS_X_POS                                                   UINT8_C(0x00)

/*! Field for the gyroscope offset compensation, axis Y: signed two's complement, 1 LSB = 122 mdps (value can only be
 * read or written while gyr_mode is not off). */
#define BMI423_USR_GYR_OFFS_Y_GYR_OFFS_Y_MSK                                                   UINT8_C(0xFF)
#define BMI423_USR_GYR_OFFS_Y_GYR_OFFS_Y_POS                                                   UINT8_C(0x00)

/*! Field for the gyroscope offset compensation, axis Z: signed two's complement, 1 LSB = 122 mdps (value can only be
 * read or written while gyr_mode is not off). */
#define BMI423_USR_GYR_OFFS_Z_GYR_OFFS_Z_MSK                                                   UINT8_C(0xFF)
#define BMI423_USR_GYR_OFFS_Z_GYR_OFFS_Z_POS                                                   UINT8_C(0x00)

/*! Field for the accelerometer offset compensation for 32G range, axis X: signed two's complement, 1 LSB = 7.81 mg */
#define BMI423_USR_ACC_OFFS_32G_X_ACC_OFFS_32G_X_MSK                                           UINT8_C(0xFF)
#define BMI423_USR_ACC_OFFS_32G_X_ACC_OFFS_32G_X_POS                                           UINT8_C(0x00)

/*! Field for the accelerometer offset compensation for 32G range, axis Y: signed two's complement, 1 LSB = 7.81 mg */
#define BMI423_USR_ACC_OFFS_32G_Y_ACC_OFFS_32G_Y_MSK                                           UINT8_C(0xFF)
#define BMI423_USR_ACC_OFFS_32G_Y_ACC_OFFS_32G_Y_POS                                           UINT8_C(0x00)

/*! Field for the accelerometer offset compensation for 32G range, axis Y: signed two's complement, 1 LSB = 7.81 mg */
#define BMI423_USR_ACC_OFFS_32G_Z_ACC_OFFS_32G_Z_MSK                                           UINT8_C(0xFF)
#define BMI423_USR_ACC_OFFS_32G_Z_ACC_OFFS_32G_Z_POS                                           UINT8_C(0x00)

/*! Field for the accelerometer offset compensation for 8G range, axis X: signed two's complement, 1 LSB = 1.95 mg */
#define BMI423_USR_ACC_OFFS_8G_X_ACC_OFFS_8G_X_MSK                                             UINT8_C(0xFF)
#define BMI423_USR_ACC_OFFS_8G_X_ACC_OFFS_8G_X_POS                                             UINT8_C(0x00)

/*! Field for the accelerometer offset compensation for 8G range, axis Y: signed two's complement, 1 LSB = 1.95 mg */
#define BMI423_USR_ACC_OFFS_8G_Y_ACC_OFFS_8G_Y_MSK                                             UINT8_C(0xFF)
#define BMI423_USR_ACC_OFFS_8G_Y_ACC_OFFS_8G_Y_POS                                             UINT8_C(0x00)

/*! Field for the accelerometer offset compensation for 8G range, axis Z: signed two's complement, 1 LSB = 1.95 mg */
#define BMI423_USR_ACC_OFFS_8G_Z_ACC_OFFS_8G_Z_MSK                                             UINT8_C(0xFF)
#define BMI423_USR_ACC_OFFS_8G_Z_ACC_OFFS_8G_Z_POS                                             UINT8_C(0x00)

/*! 16bit representation limits output data width of accelerometer and gyroscope to 16bit (regular: 24bit) and enables
 * otherwise unnecessary ranges. This affects also the FIFO frame format! */
#define BMI423_USR_LEGACY_CONF_LEGACY_RANGE_CONF_MSK                                           UINT8_C(0x01)
#define BMI423_USR_LEGACY_CONF_LEGACY_RANGE_CONF_POS                                           UINT8_C(0x00)

/*! Advanced power save
 * If set: allows automatic disabling of all internal clocks if no sensor is enabled. */
#define BMI423_USR_PWR_CONF_ADV_POWER_SAVE_MSK                                                 UINT8_C(0x01)
#define BMI423_USR_PWR_CONF_ADV_POWER_SAVE_POS                                                 UINT8_C(0x00)

/*! Available commands (Note: Register will always return 0x00 as read result): */
#define BMI423_USR_CMD_CMD_MSK                                                                 UINT16_C(0xFFFF)
#define BMI423_USR_CMD_CMD_POS                                                                 UINT8_C(0x00)

/*! Enable optimal power saving option in SW, applicable only in LPM/ULPM */
#define BMI423_GENERAL_SETTINGS_GENERAL_SETTINGS_OPT_SW_PWR_SAVE_EN_MSK                        UINT8_C(0x01)
#define BMI423_GENERAL_SETTINGS_GENERAL_SETTINGS_OPT_SW_PWR_SAVE_EN_POS                        UINT8_C(0x00)

/*! Operating sample rate of Any-Motion feature */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO_MSK                                        UINT8_C(0x0F)
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO_POS                                        UINT8_C(0x00)

/*! Operating sample rate of No-Motion feature */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO_MSK                                         UINT8_C(0xF0)
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO_POS                                         UINT8_C(0x04)

/*! Operating sample rate of Low-G feature */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_LOWG_MSK                                         UINT16_C(0xF00)
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_LOWG_POS                                         UINT8_C(0x08)

/*! Operating sample rate of High-G feature */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_HIGHG_MSK                                        UINT16_C(0xF000)
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_HIGHG_POS                                        UINT8_C(0x0C)

/*! Operating sample rate of step counter */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_SC_SAMPLE_RATE_MSK                                    UINT8_C(0x0F)
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_SC_SAMPLE_RATE_POS                                    UINT8_C(0x00)

/*! Operating sample rate of significant motion */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_SIGMO_SAMPLE_RATE_MSK                                 UINT8_C(0xF0)
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_SIGMO_SAMPLE_RATE_POS                                 UINT8_C(0x04)

/*! Operating sample rate of wrist wear wakeup */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_WWW_SAMPLE_RATE_MSK                                   UINT16_C(0xF00)
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_WWW_SAMPLE_RATE_POS                                   UINT8_C(0x08)

/*! Operating sample rate of wrist gesture detector */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_WGD_SAMPLE_RATE_MSK                                   UINT16_C(0xF000)
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_WGD_SAMPLE_RATE_POS                                   UINT8_C(0x0C)

/*! Minimum/maximum slope of acceleration signal
 * for interrupt detection based on selected motion criterion. */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_SLOPE_THRES_ANYMO_MSK                             UINT16_C(0xFFF)
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_SLOPE_THRES_ANYMO_POS                             UINT8_C(0x00)

/*! Logical evaluation condition between enabled
 * axis status */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_COMB_SEL_ANYMO_MSK                                UINT16_C(0x1000)
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_COMB_SEL_ANYMO_POS                                UINT8_C(0x0C)

/*! Enabling of axis for any-motion
 * detection */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_AXIS_SEL_ANYMO_MSK                                UINT16_C(0xE000)
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_AXIS_SEL_ANYMO_POS                                UINT8_C(0x0D)

/*! Hysteresis for the slope of the acceleration
 * signal */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_HYSTERESIS_ANYMO_MSK                              UINT16_C(0x3FF)
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_HYSTERESIS_ANYMO_POS                              UINT8_C(0x00)

/*! Selection of motion criterion */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_CRITERION_SEL_ANYMO_MSK                           UINT16_C(0x400)
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_CRITERION_SEL_ANYMO_POS                           UINT8_C(0x0A)

/*! Mode of the acceleration reference update. */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_ACC_REF_UP_ANYMO_MSK                              UINT16_C(0x1800)
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_ACC_REF_UP_ANYMO_POS                              UINT8_C(0x0B)

/*! Minimum duration for which the selected
 * criterion is true for interrupt detection. */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_3_DURATION_ANYMO_MSK                                UINT16_C(0x1FFF)
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_3_DURATION_ANYMO_POS                                UINT8_C(0x00)

/*! Wait time for clearing the event after
 * condition evaluates false */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_3_WAIT_TIME_ANYMO_MSK                               UINT16_C(0xE000)
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_3_WAIT_TIME_ANYMO_POS                               UINT8_C(0x0D)

/*! Quiet time after an interrupt where no
 * additional interrupts are detected */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_4_QUIET_TIME_ANYMO_MSK                              UINT16_C(0x1FFF)
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_4_QUIET_TIME_ANYMO_POS                              UINT8_C(0x00)

/*! Reference acceleration signal for x-axis */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_5_REF_ACC_X_ANYMO_MSK                               UINT16_C(0xFFFF)
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_5_REF_ACC_X_ANYMO_POS                               UINT8_C(0x00)

/*! Reference acceleration signal for y-axis */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_6_REF_ACC_Y_ANYMO_MSK                               UINT16_C(0xFFFF)
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_6_REF_ACC_Y_ANYMO_POS                               UINT8_C(0x00)

/*! Reference acceleration signal for z-axis */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_7_REF_ACC_Z_ANYMO_MSK                               UINT16_C(0xFFFF)
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_7_REF_ACC_Z_ANYMO_POS                               UINT8_C(0x00)

/*! Minimum/maximum slope of acceleration signal
 * for interrupt detection based on selected motion criterion. */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_SLOPE_THRES_NOMO_MSK                                UINT16_C(0xFFF)
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_SLOPE_THRES_NOMO_POS                                UINT8_C(0x00)

/*! Logical evaluation condition between enabled
 * axis status */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_COMB_SEL_NOMO_MSK                                   UINT16_C(0x1000)
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_COMB_SEL_NOMO_POS                                   UINT8_C(0x0C)

/*! Enabling of axis for no-motion
 * detection */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_AXIS_SEL_NOMO_MSK                                   UINT16_C(0xE000)
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_AXIS_SEL_NOMO_POS                                   UINT8_C(0x0D)

/*! Hysteresis for the slope of the acceleration
 * signal */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_HYSTERESIS_NOMO_MSK                                 UINT16_C(0x3FF)
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_HYSTERESIS_NOMO_POS                                 UINT8_C(0x00)

/*! Selection of motion criterion */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_CRITERION_SEL_NOMO_MSK                              UINT16_C(0x400)
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_CRITERION_SEL_NOMO_POS                              UINT8_C(0x0A)

/*! Mode of the acceleration reference update. */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_ACC_REF_UP_NOMO_MSK                                 UINT16_C(0x1800)
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_ACC_REF_UP_NOMO_POS                                 UINT8_C(0x0B)

/*! Minimum duration for which the selected
 * criterion is true for interrupt detection. */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_3_DURATION_NOMO_MSK                                   UINT16_C(0x1FFF)
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_3_DURATION_NOMO_POS                                   UINT8_C(0x00)

/*! Wait time for clearing the event after
 * condition evaluates false */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_3_WAIT_TIME_NOMO_MSK                                  UINT16_C(0xE000)
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_3_WAIT_TIME_NOMO_POS                                  UINT8_C(0x0D)

/*! Quiet time after an interrupt where no
 * additional interrupts are detected */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_4_QUIET_TIME_NOMO_MSK                                 UINT16_C(0x1FFF)
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_4_QUIET_TIME_NOMO_POS                                 UINT8_C(0x00)

/*! Reference acceleration signal for x-axis */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_5_REF_ACC_X_NOMO_MSK                                  UINT16_C(0xFFFF)
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_5_REF_ACC_X_NOMO_POS                                  UINT8_C(0x00)

/*! Reference acceleration signal for y-axis */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_6_REF_ACC_Y_NOMO_MSK                                  UINT16_C(0xFFFF)
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_6_REF_ACC_Y_NOMO_POS                                  UINT8_C(0x00)

/*! Reference acceleration signal for z-axis */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_7_REF_ACC_Z_NOMO_MSK                                  UINT16_C(0xFFFF)
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_7_REF_ACC_Z_NOMO_POS                                  UINT8_C(0x00)

/*! Minimum/maximum slope of acceleration signal
 * for interrupt detection based on selected motion criterion. */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_SLOPE_THRES_LOWG_MSK                                UINT16_C(0xFFF)
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_SLOPE_THRES_LOWG_POS                                UINT8_C(0x00)

/*! Logical evaluation condition between enabled
 * axis status */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_COMB_SEL_LOWG_MSK                                   UINT16_C(0x1000)
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_COMB_SEL_LOWG_POS                                   UINT8_C(0x0C)

/*! Enabling of axis for low-g
 * detection */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_AXIS_SEL_LOWG_MSK                                   UINT16_C(0xE000)
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_AXIS_SEL_LOWG_POS                                   UINT8_C(0x0D)

/*! Hysteresis for the slope of the acceleration
 * signal */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_HYSTERESIS_LOWG_MSK                                 UINT16_C(0x3FF)
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_HYSTERESIS_LOWG_POS                                 UINT8_C(0x00)

/*! Selection of motion criterion */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_CRITERION_SEL_LOWG_MSK                              UINT16_C(0x400)
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_CRITERION_SEL_LOWG_POS                              UINT8_C(0x0A)

/*! Mode of the acceleration reference update. */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_ACC_REF_UP_LOWG_MSK                                 UINT16_C(0x1800)
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_ACC_REF_UP_LOWG_POS                                 UINT8_C(0x0B)

/*! Minimum duration for which the selected
 * criterion is true for interrupt detection. */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_3_DURATION_LOWG_MSK                                   UINT16_C(0x1FFF)
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_3_DURATION_LOWG_POS                                   UINT8_C(0x00)

/*! Wait time for clearing the event after
 * condition evaluates false */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_3_WAIT_TIME_LOWG_MSK                                  UINT16_C(0xE000)
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_3_WAIT_TIME_LOWG_POS                                  UINT8_C(0x0D)

/*! Quiet time after an interrupt where no
 * additional interrupts are detected */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_4_QUIET_TIME_LOWG_MSK                                 UINT16_C(0x1FFF)
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_4_QUIET_TIME_LOWG_POS                                 UINT8_C(0x00)

/*! Reference acceleration signal for x-axis */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_5_REF_ACC_X_LOWG_MSK                                  UINT16_C(0xFFFF)
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_5_REF_ACC_X_LOWG_POS                                  UINT8_C(0x00)

/*! Reference acceleration signal for y-axis */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_6_REF_ACC_Y_LOWG_MSK                                  UINT16_C(0xFFFF)
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_6_REF_ACC_Y_LOWG_POS                                  UINT8_C(0x00)

/*! Reference acceleration signal for z-axis */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_7_REF_ACC_Z_LOWG_MSK                                  UINT16_C(0xFFFF)
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_7_REF_ACC_Z_LOWG_POS                                  UINT8_C(0x00)

/*! Minimum/maximum slope of acceleration signal
 * for interrupt detection based on selected motion criterion. */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_SLOPE_THRES_HIGHG_MSK                             UINT16_C(0xFFF)
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_SLOPE_THRES_HIGHG_POS                             UINT8_C(0x00)

/*! Logical evaluation condition between enabled
 * axis status */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_COMB_SEL_HIGHG_MSK                                UINT16_C(0x1000)
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_COMB_SEL_HIGHG_POS                                UINT8_C(0x0C)

/*! Enabling of axis for high-g
 * detection */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_AXIS_SEL_HIGHG_MSK                                UINT16_C(0xE000)
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_AXIS_SEL_HIGHG_POS                                UINT8_C(0x0D)

/*! Hysteresis for the slope of the acceleration
 * signal */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_HYSTERESIS_HIGHG_MSK                              UINT16_C(0x3FF)
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_HYSTERESIS_HIGHG_POS                              UINT8_C(0x00)

/*! Selection of motion criterion */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_CRITERION_SEL_HIGHG_MSK                           UINT16_C(0x400)
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_CRITERION_SEL_HIGHG_POS                           UINT8_C(0x0A)

/*! Mode of the acceleration reference update. */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_ACC_REF_UP_HIGHG_MSK                              UINT16_C(0x1800)
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_ACC_REF_UP_HIGHG_POS                              UINT8_C(0x0B)

/*! Minimum duration for which the selected
 * criterion is true for interrupt detection. */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_3_DURATION_HIGHG_MSK                                UINT16_C(0x1FFF)
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_3_DURATION_HIGHG_POS                                UINT8_C(0x00)

/*! Wait time for clearing the event after
 * condition evaluates false */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_3_WAIT_TIME_HIGHG_MSK                               UINT16_C(0xE000)
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_3_WAIT_TIME_HIGHG_POS                               UINT8_C(0x0D)

/*! Quiet time after an interrupt where no
 * additional interrupts are detected */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_4_QUIET_TIME_HIGHG_MSK                              UINT16_C(0x1FFF)
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_4_QUIET_TIME_HIGHG_POS                              UINT8_C(0x00)

/*! Reference acceleration signal for x-axis */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_5_REF_ACC_X_HIGHG_MSK                               UINT16_C(0xFFFF)
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_5_REF_ACC_X_HIGHG_POS                               UINT8_C(0x00)

/*! Reference acceleration signal for y-axis */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_6_REF_ACC_Y_HIGHG_MSK                               UINT16_C(0xFFFF)
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_6_REF_ACC_Y_HIGHG_POS                               UINT8_C(0x00)

/*! Reference acceleration signal for z-axis */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_7_REF_ACC_Z_HIGHG_MSK                               UINT16_C(0xFFFF)
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_7_REF_ACC_Z_HIGHG_POS                               UINT8_C(0x00)

/*! Dominant sensing axis of accelerometer
 * along which tap gesture is performed */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_AXIS_SEL_MSK                                        UINT8_C(0x03)
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_AXIS_SEL_POS                                        UINT8_C(0x00)

/*! Perform gesture confirmation with wait time
 * set by max_gesture_dur */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_WAIT_FOR_TIMEOUT_MSK                                UINT8_C(0x04)
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_WAIT_FOR_TIMEOUT_POS                                UINT8_C(0x02)

/*! Maximum number of threshold crossing expected
 * around a tap */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_MAX_PEAKS_FOR_TAP_MSK                               UINT8_C(0x38)
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_MAX_PEAKS_FOR_TAP_POS                               UINT8_C(0x03)

/*! Mode for detection of tap gesture. Default
 * value = Normal. In stable position of device, to improve
 * detection accuracy, sensitive mode can be used. Under noisy
 * scenarios, the false detection can be suppressed with Robust mode */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_MODE_MSK                                            UINT8_C(0xC0)
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_MODE_POS                                            UINT8_C(0x06)

/*! Minimum threshold for peak resulting from the
 * tap */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_2_TAP_PEAK_THRES_MSK                                  UINT16_C(0x3FF)
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_2_TAP_PEAK_THRES_POS                                  UINT8_C(0x00)

/*! Maximum duration from first tap within the
 * second and/or third tap is expected to happen */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_2_MAX_GESTURE_DUR_MSK                                 UINT16_C(0xFC00)
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_2_MAX_GESTURE_DUR_POS                                 UINT8_C(0x0A)

/*! Maximum duration between positive and negative
 * peaks to tap */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_3_MAX_DUR_BETWEEN_PEAKS_MSK                           UINT8_C(0x0F)
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_3_MAX_DUR_BETWEEN_PEAKS_POS                           UINT8_C(0x00)

/*! Maximum duration for which tap impact is
 * observed */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_3_TAP_SHOCK_SETTLING_DUR_MSK                          UINT8_C(0xF0)
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_3_TAP_SHOCK_SETTLING_DUR_POS                          UINT8_C(0x04)

/*! Mimimum duration between two
 * consecutive tap impact */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_3_MIN_QUIET_DUR_BETWEEN_TAPS_MSK                      UINT16_C(0xF00)
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_3_MIN_QUIET_DUR_BETWEEN_TAPS_POS                      UINT8_C(0x08)

/*! Minimum quiet duration between two gestures */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_3_QUIET_TIME_AFTER_GESTURE_MSK                        UINT16_C(0xF000)
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_3_QUIET_TIME_AFTER_GESTURE_POS                        UINT8_C(0x0C)

/*! Selection of step counter level for watermark interrupt. An interrupt will be
 * triggered every time there is step count increment by watermark level from last event.
 * If 0, the interrupt is disabled. */
#define BMI423_STEP_COUNTER_STEP_COUNTER_1_SC_WM_LEVEL_MSK                                     UINT16_C(0x3FFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_1_SC_WM_LEVEL_POS                                     UINT8_C(0x00)

/*! Reset the step count. Auto cleared after reset. */
#define BMI423_STEP_COUNTER_STEP_COUNTER_1_RESET_COUNTER_MSK                                   UINT16_C(0x4000)
#define BMI423_STEP_COUNTER_STEP_COUNTER_1_RESET_COUNTER_POS                                   UINT8_C(0x0E)

/*! Selection of customized filter coefficient for step detection and counting */
#define BMI423_STEP_COUNTER_STEP_COUNTER_1_IS_CUSTOM_FILTER_MSK                                UINT16_C(0x8000)
#define BMI423_STEP_COUNTER_STEP_COUNTER_1_IS_CUSTOM_FILTER_POS                                UINT8_C(0x0F)

/*! Threshold for upper peak
 * of acceleration magnitude for step detection */
#define BMI423_STEP_COUNTER_STEP_COUNTER_2_ENVELOPE_UP_THRES_MSK                               UINT16_C(0xFFFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_2_ENVELOPE_UP_THRES_POS                               UINT8_C(0x00)

/*! Adaptive upper peak threshold decay
 * coefficient */
#define BMI423_STEP_COUNTER_STEP_COUNTER_3_ENVELOPE_UP_DECAY_COEFF_MSK                         UINT16_C(0xFFFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_3_ENVELOPE_UP_DECAY_COEFF_POS                         UINT8_C(0x00)

/*! Threshold for lower peak
 * of acceleration magnitude for step detection */
#define BMI423_STEP_COUNTER_STEP_COUNTER_4_ENVELOPE_DOWN_THRES_MSK                             UINT16_C(0xFFFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_4_ENVELOPE_DOWN_THRES_POS                             UINT8_C(0x00)

/*! Adaptive lower peak threshold decay
 * coefficient */
#define BMI423_STEP_COUNTER_STEP_COUNTER_5_ENVELOPE_DOWN_DECAY_COEFF_MSK                       UINT16_C(0xFFFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_5_ENVELOPE_DOWN_DECAY_COEFF_POS                       UINT8_C(0x00)

/*! Exponential smoothing filter coefficient for
 * computing
 * mean of acceleration magnitude */
#define BMI423_STEP_COUNTER_STEP_COUNTER_6_ACC_MEAN_DECAY_COEFF_MSK                            UINT16_C(0xFFFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_6_ACC_MEAN_DECAY_COEFF_POS                            UINT8_C(0x00)

/*! Exponential smoothing filter coefficient for
 * computing mean duration between steps */
#define BMI423_STEP_COUNTER_STEP_COUNTER_7_STEP_DUR_MEAN_DECAY_COEFF_MSK                       UINT16_C(0xFFFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_7_STEP_DUR_MEAN_DECAY_COEFF_POS                       UINT8_C(0x00)

/*! Minimum number of consecutive steps to be
 * detected for updating step count */
#define BMI423_STEP_COUNTER_STEP_COUNTER_8_STEP_BUFFER_SIZE_MSK                                UINT8_C(0x0F)
#define BMI423_STEP_COUNTER_STEP_COUNTER_8_STEP_BUFFER_SIZE_POS                                UINT8_C(0x00)

/*! Enable or disable cascading of
 * filters */
#define BMI423_STEP_COUNTER_STEP_COUNTER_8_FILTER_CASCADE_ENABLED_MSK                          UINT8_C(0x10)
#define BMI423_STEP_COUNTER_STEP_COUNTER_8_FILTER_CASCADE_ENABLED_POS                          UINT8_C(0x04)

/*! Scale factor for the step count to
 * handle overcounting to undercounting */
#define BMI423_STEP_COUNTER_STEP_COUNTER_8_STEP_COUNTER_INCREMENT_MSK                          UINT16_C(0x3FE0)
#define BMI423_STEP_COUNTER_STEP_COUNTER_8_STEP_COUNTER_INCREMENT_POS                          UINT8_C(0x05)

/*! Enable or disable detection of half step */
#define BMI423_STEP_COUNTER_STEP_COUNTER_8_EN_HALF_STEP_MSK                                    UINT16_C(0x4000)
#define BMI423_STEP_COUNTER_STEP_COUNTER_8_EN_HALF_STEP_POS                                    UINT8_C(0x0E)

/*! Minimum duration between
 * two consecutive steps while walking */
#define BMI423_STEP_COUNTER_STEP_COUNTER_9_PEAK_DURATION_MIN_WALKING_MSK                       UINT8_C(0xFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_9_PEAK_DURATION_MIN_WALKING_POS                       UINT8_C(0x00)

/*! Minimum duration between
 * two consecutive steps while running */
#define BMI423_STEP_COUNTER_STEP_COUNTER_9_PEAK_DURATION_MIN_RUNNING_MSK                       UINT16_C(0xFF00)
#define BMI423_STEP_COUNTER_STEP_COUNTER_9_PEAK_DURATION_MIN_RUNNING_POS                       UINT8_C(0x08)

/*! Ratio of acceleration magnitude variance
 * during running to walking */
#define BMI423_STEP_COUNTER_STEP_COUNTER_10_ACTIVITY_DETECTION_FACTOR_MSK                      UINT8_C(0x0F)
#define BMI423_STEP_COUNTER_STEP_COUNTER_10_ACTIVITY_DETECTION_FACTOR_POS                      UINT8_C(0x00)

/*! Acceleration magnitude variance threshold
 * for activity classification */
#define BMI423_STEP_COUNTER_STEP_COUNTER_10_ACTIVITY_DETECTION_THRES_MSK                       UINT16_C(0xFFF0)
#define BMI423_STEP_COUNTER_STEP_COUNTER_10_ACTIVITY_DETECTION_THRES_POS                       UINT8_C(0x04)

/*! Maximum duration between two
 * consecutive step occurance */
#define BMI423_STEP_COUNTER_STEP_COUNTER_11_STEP_DURATION_MAX_MSK                              UINT8_C(0xFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_11_STEP_DURATION_MAX_POS                              UINT8_C(0x00)

/*! Maximum duration since last step
 * where next step shall be detected to add missed step, if any */
#define BMI423_STEP_COUNTER_STEP_COUNTER_11_STEP_DURATION_WINDOW_MSK                           UINT16_C(0xFF00)
#define BMI423_STEP_COUNTER_STEP_COUNTER_11_STEP_DURATION_WINDOW_POS                           UINT8_C(0x08)

/*! Enable or disable post-processing
 * for duration between steps */
#define BMI423_STEP_COUNTER_STEP_COUNTER_12_EN_STEP_DUR_PP_MSK                                 UINT8_C(0x01)
#define BMI423_STEP_COUNTER_STEP_COUNTER_12_EN_STEP_DUR_PP_POS                                 UINT8_C(0x00)

/*! Scale factor for mean step duration
 * for step processing */
#define BMI423_STEP_COUNTER_STEP_COUNTER_12_STEP_DUR_THRES_MSK                                 UINT8_C(0x0E)
#define BMI423_STEP_COUNTER_STEP_COUNTER_12_STEP_DUR_THRES_POS                                 UINT8_C(0x01)

/*! Enable or disable post-processing
 * of step based on mean crossing */
#define BMI423_STEP_COUNTER_STEP_COUNTER_12_EN_MCR_PP_MSK                                      UINT8_C(0x10)
#define BMI423_STEP_COUNTER_STEP_COUNTER_12_EN_MCR_PP_POS                                      UINT8_C(0x04)

/*! Threshold for number of mean
 * crossings between two consecutive steps */
#define BMI423_STEP_COUNTER_STEP_COUNTER_12_MCR_THRES_MSK                                      UINT16_C(0x3E0)
#define BMI423_STEP_COUNTER_STEP_COUNTER_12_MCR_THRES_POS                                      UINT8_C(0x05)

/*! config parameter 1 */
#define BMI423_STEP_COUNTER_STEP_COUNTER_13_CONFIG_PARAM_1_MSK                                 UINT16_C(0xFFFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_13_CONFIG_PARAM_1_POS                                 UINT8_C(0x00)

/*! config parameter 2 */
#define BMI423_STEP_COUNTER_STEP_COUNTER_14_CONFIG_PARAM_2_MSK                                 UINT16_C(0xFFFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_14_CONFIG_PARAM_2_POS                                 UINT8_C(0x00)

/*! config parameter 3 */
#define BMI423_STEP_COUNTER_STEP_COUNTER_15_CONFIG_PARAM_3_MSK                                 UINT16_C(0xFFFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_15_CONFIG_PARAM_3_POS                                 UINT8_C(0x00)

/*! config parameter 4 */
#define BMI423_STEP_COUNTER_STEP_COUNTER_16_CONFIG_PARAM_4_MSK                                 UINT16_C(0xFFFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_16_CONFIG_PARAM_4_POS                                 UINT8_C(0x00)

/*! config parameter 5 */
#define BMI423_STEP_COUNTER_STEP_COUNTER_17_CONFIG_PARAM_5_MSK                                 UINT16_C(0xFFFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_17_CONFIG_PARAM_5_POS                                 UINT8_C(0x00)

/*! config parameter 5 */
#define BMI423_STEP_COUNTER_STEP_COUNTER_18_CONFIG_PARAM_6_MSK                                 UINT16_C(0xFFFF)
#define BMI423_STEP_COUNTER_STEP_COUNTER_18_CONFIG_PARAM_6_POS                                 UINT8_C(0x00)

/*! Size of the segment for detection of
 * significant motion of the device */
#define BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_1_SEGMENT_SIZE_MSK                        UINT16_C(0x3FF)
#define BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_1_SEGMENT_SIZE_POS                        UINT8_C(0x00)

/*! Number of segments to analyze for detection of
 * significant motion of the device. When configured as 0, minimum segment count of 1 is assumed. */
#define BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_1_SEGMENT_COUNT_MSK                       UINT16_C(0xFC00)
#define BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_1_SEGMENT_COUNT_POS                       UINT8_C(0x0A)

/*! Minimum value of the peak to peak acceleration
 * magnitude */
#define BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_2_P2P_MIN_MSK                             UINT16_C(0x3FF)
#define BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_2_P2P_MIN_POS                             UINT8_C(0x00)

/*! Minimum number of mean crossing per second in
 * acceleration magnitude */
#define BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_2_MCR_MIN_MSK                             UINT16_C(0xFC00)
#define BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_2_MCR_MIN_POS                             UINT8_C(0x0A)

/*! Maximum value of the peak to peak acceleration
 * magnitude */
#define BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_3_P2P_MAX_MSK                             UINT16_C(0x3FF)
#define BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_3_P2P_MAX_POS                             UINT8_C(0x00)

/*! Maximum number of mean crossing per second in
 * acceleration magnitude */
#define BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_3_MCR_MAX_MSK                             UINT16_C(0xFC00)
#define BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_3_MCR_MAX_POS                             UINT8_C(0x0A)

/*! Minimum flick peak threshold for Y axis */
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_1_MIN_FLICK_PEAK_Y_THRESHOLD_MSK  UINT16_C(0xFFFF)
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_1_MIN_FLICK_PEAK_Y_THRESHOLD_POS  UINT8_C(0x00)

/*! Minimum flick peak threshold for Z axis */
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_2_MIN_FLICK_PEAK_Z_THRESHOLD_MSK  UINT16_C(0xFFFF)
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_2_MIN_FLICK_PEAK_Z_THRESHOLD_POS  UINT8_C(0x00)

/*! Gravity boundary limit for negative X axis */
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_3_GRAVITY_BOUND_X_NEG_MSK         UINT16_C(0xFFFF)
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_3_GRAVITY_BOUND_X_NEG_POS         UINT8_C(0x00)

/*! Gravity boundary limit for positive X axis */
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_4_GRAVITY_BOUND_X_POS_MSK         UINT16_C(0xFFFF)
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_4_GRAVITY_BOUND_X_POS_POS         UINT8_C(0x00)

/*! Gravity boundary limit for negative Y axis */
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_5_GRAVITY_BOUND_Y_NEG_MSK         UINT16_C(0xFFFF)
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_5_GRAVITY_BOUND_Y_NEG_POS         UINT8_C(0x00)

/*! Gravity boundary limit for negative Z axis */
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_6_GRAVITY_BOUND_Z_NEG_MSK         UINT16_C(0xFFFF)
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_6_GRAVITY_BOUND_Z_NEG_POS         UINT8_C(0x00)

/*! Maximum allowed time between two signal peaks to classify as jiggle gesture. */
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_7_MAX_DURATION_JIGGLE_PEAKS_MSK   UINT16_C(0xFFFF)
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_7_MAX_DURATION_JIGGLE_PEAKS_POS   UINT8_C(0x00)

/*! Device wearing position */
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_8_DEVICE_WEAR_POSITION_MSK        UINT8_C(0x01)
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_8_DEVICE_WEAR_POSITION_POS        UINT8_C(0x00)

/*! Sine of the maximum allowed backward tilt angle in portrait down direction of the device,
 * when it is in focus position (i.e. user is able to comfortably look at the dial of wear device). */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_1_ANGLE_PORTRAIT_DOWN_MSK                   UINT8_C(0xFF)
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_1_ANGLE_PORTRAIT_DOWN_POS                   UINT8_C(0x00)

/*! Sine of the maximum allowed forward tilt angle in portrait up direction of the device,
 * when it is in focus position (i.e. user is able to comfortably look at the dial of wear device) */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_1_ANGLE_PORTRAIT_UP_MSK                     UINT16_C(0xFF00)
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_1_ANGLE_PORTRAIT_UP_POS                     UINT8_C(0x08)

/*! Sine of the maximum allowed tilt angle in landscape right direction of the device,
 * when it is in focus position (i.e. user is able to comfortably look at the dial of wear device). */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_2_ANGLE_LANDSCAPE_RIGHT_MSK                 UINT8_C(0xFF)
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_2_ANGLE_LANDSCAPE_RIGHT_POS                 UINT8_C(0x00)

/*! Sine of the maximum allowed tilt angle in landscape left direction of the device,
 * when it is in focus position (i.e. user is able to comfortably look at the dial of wear device). */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_2_ANGLE_LANDSCAPE_LEFT_MSK                  UINT16_C(0xFF00)
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_2_ANGLE_LANDSCAPE_LEFT_POS                  UINT8_C(0x08)

/*! Cosine of minimum expected angle change of the device when moving from non-focus to focus position */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_3_MIN_ANGLE_NON_FOCUS_POSE_MSK              UINT16_C(0xFFFF)
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_3_MIN_ANGLE_NON_FOCUS_POSE_POS              UINT8_C(0x00)

/*! Cosine of minimum expected angle change of the device when moving within focus position. */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_4_MIN_ANGLE_FOCUS_POSE_MSK                  UINT16_C(0xFFFF)
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_4_MIN_ANGLE_FOCUS_POSE_POS                  UINT8_C(0x00)

/*! Minimum duration the arm is expected to be in motion while a performing gesture */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_5_MIN_DUR_IN_MOTION_MSK                     UINT8_C(0xFF)
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_5_MIN_DUR_IN_MOTION_POS                     UINT8_C(0x00)

/*! Minimum duration the device has to remain at a position to be considered as static */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_5_MIN_DUR_STATIC_MSK                        UINT16_C(0xFF00)
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_5_MIN_DUR_STATIC_POS                        UINT8_C(0x08)

/*! Enable/disable wrist wear drop detection */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6_ENABLE_DROP_MSK                           UINT8_C(0x01)
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6_ENABLE_DROP_POS                           UINT8_C(0x00)

/*! Enable/disable detection of stretch ad pull down use case */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6_ENABLE_ARM_STRETCH_PULLDOWN_MSK           UINT8_C(0x02)
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6_ENABLE_ARM_STRETCH_PULLDOWN_POS           UINT8_C(0x01)

/*! Selection of channel for detection of voice activity */
#define BMI423_VAD_VAD_1_EN_VAD_CHNL_MSK                                                       UINT8_C(0x07)
#define BMI423_VAD_VAD_1_EN_VAD_CHNL_POS                                                       UINT8_C(0x00)

/*! Classification mode for voice activity */
#define BMI423_VAD_VAD_1_CLS_MODE_MSK                                                          UINT16_C(0x1000)
#define BMI423_VAD_VAD_1_CLS_MODE_POS                                                          UINT8_C(0x0C)

/*! Number of samples (at 1600 Hz) to measure for each polarity of BITE excitation. Number of samples =
 * 4*2^samples_to_meas. */
#define BMI423_ACC_ST_ACC_ST_SAMPLES_TO_MEAS_MSK                                               UINT8_C(0x07)
#define BMI423_ACC_ST_ACC_ST_SAMPLES_TO_MEAS_POS                                               UINT8_C(0x00)

/*! Number of samples to wait before measuring data during accel self test, Wait-Time in s = (2^samples_to_settle) /
 * 1600Hz. Default value is 3. */
#define BMI423_ACC_ST_ACC_ST_SAMPLES_TO_SETTLE_MSK                                             UINT8_C(0x38)
#define BMI423_ACC_ST_ACC_ST_SAMPLES_TO_SETTLE_POS                                             UINT8_C(0x03)

/*! Enable signal integrity check after accelerometer self-test. */
#define BMI423_ACC_ST_ACC_ST_EN_SIG_INT_VALID_MSK                                              UINT8_C(0x40)
#define BMI423_ACC_ST_ACC_ST_EN_SIG_INT_VALID_POS                                              UINT8_C(0x06)

/*! Threshold for signal integrity check after accelerometer self-test. Range = 0 to 7. Value = (0.0034 + 0.004*x^2) g.
 * */
#define BMI423_ACC_ST_ACC_ST_SIG_INT_THRES_MSK                                                 UINT16_C(0x380)
#define BMI423_ACC_ST_ACC_ST_SIG_INT_THRES_POS                                                 UINT8_C(0x07)

/*! Number of 50Hz accelerometer samples that are averaged to estimate the offset.
 * Number of samples = 2^samples_to_measure.
 * Default value of field is 3 which means 8 samples will be averaged. */
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_SAMPLES_TO_MEASURE_MSK                              UINT8_C(0x07)
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_SAMPLES_TO_MEASURE_POS                              UINT8_C(0x00)

/*! Number of samples to wait before measuring data during accel offset error estimation. Wait-Time in s =
 * (2^samples_to_settle) / 50Hz. Default value is 2. */
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_SAMPLES_TO_SETTLE_MSK                               UINT8_C(0x38)
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_SAMPLES_TO_SETTLE_POS                               UINT8_C(0x03)

/*! Enable signal integrity check for accelerometer offset error estimation. */
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_EN_SIG_INT_VALID_MSK                                UINT8_C(0x40)
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_EN_SIG_INT_VALID_POS                                UINT8_C(0x06)

/*! Threshold for signal integrity check after accelerometer offset error estimation.
 * Range = 0 to 7. Value = (0.001 + 0.004*x^2) g */
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_SIG_INT_THRES_MSK                                   UINT16_C(0x380)
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_SIG_INT_THRES_POS                                   UINT8_C(0x07)

/*! Update user offset registers with estimated offset
 * values after feature completion */
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_APPLY_CORR_MSK                                      UINT16_C(0x800)
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_APPLY_CORR_POS                                      UINT8_C(0x0B)

/*! Accelerometer offset error estimation must only be executed when the device is still and one axis is parallel to the
 * gravitation vector.
 * This axis can be either aligned with gravitational vector or in the opposite direction of the gravitational vector.
 * Device will not warn the user if the device is not static or an axis is not parallel to the gravitational vector. */
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_AXIS_1G_MSK                                         UINT16_C(0xE000)
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_AXIS_1G_POS                                         UINT8_C(0x0D)

/*! Number of gyroscope samples averaged (at ~171Hz) during gyroscope self-test for one polarity =
 * 8*2^samples_to_measure. */
#define BMI423_GYR_ST_GYR_ST_CONF_1_SAMPLES_TO_MEASURE_MSK                                     UINT8_C(0x07)
#define BMI423_GYR_ST_GYR_ST_CONF_1_SAMPLES_TO_MEASURE_POS                                     UINT8_C(0x00)

/*! Number of samples to wait before measuring data during gyroscope self-test. Wait-Time in s = (2^samples_to_settle) /
 * ~171Hz. Default value is 4. */
#define BMI423_GYR_ST_GYR_ST_CONF_1_SAMPLES_TO_SETTLE_MSK                                      UINT8_C(0x38)
#define BMI423_GYR_ST_GYR_ST_CONF_1_SAMPLES_TO_SETTLE_POS                                      UINT8_C(0x03)

/*! Enable signal integrity check for gyroscope self-test. */
#define BMI423_GYR_ST_GYR_ST_CONF_1_EN_SIG_INT_VALID_MSK                                       UINT8_C(0x40)
#define BMI423_GYR_ST_GYR_ST_CONF_1_EN_SIG_INT_VALID_POS                                       UINT8_C(0x06)

/*! Threshold for signal integrity check after gyroscope self-test. Range = 0 to 7. Value = (0.125 + 0.2015*x^2) dps */
#define BMI423_GYR_ST_GYR_ST_CONF_1_SIG_INT_THRES_MSK                                          UINT16_C(0x380)
#define BMI423_GYR_ST_GYR_ST_CONF_1_SIG_INT_THRES_POS                                          UINT8_C(0x07)

/*! Enable accelerometer based motion detection during gyroscope self-test. */
#define BMI423_GYR_ST_GYR_ST_CONF_2_EN_MOTION_DETECT_MSK                                       UINT8_C(0x01)
#define BMI423_GYR_ST_GYR_ST_CONF_2_EN_MOTION_DETECT_POS                                       UINT8_C(0x00)

/*! Maximum acceptable acceleration change between two accelerometer samples. Range = 0 to 31. Value = 3mg + 0.6212 *
 * thres ^ 2. */
#define BMI423_GYR_ST_GYR_ST_CONF_2_MOTION_DETECT_THRES_MSK                                    UINT8_C(0x3E)
#define BMI423_GYR_ST_GYR_ST_CONF_2_MOTION_DETECT_THRES_POS                                    UINT8_C(0x01)

/*! Number of gyroscope samples (at 1600 Hz) averaged during gyroscope offset error estimation =
 * 64*2^samples_to_measure. */
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_SAMPLES_TO_MEASURE_MSK                              UINT8_C(0x07)
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_SAMPLES_TO_MEASURE_POS                              UINT8_C(0x00)

/*! Number of samples to wait before measuring data during gyroscope offset error estimation. Wait-Time in s =
 * (2^samples_to_settle) / 1600Hz. Default value is 4. */
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_SAMPLES_TO_SETTLE_MSK                               UINT8_C(0x38)
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_SAMPLES_TO_SETTLE_POS                               UINT8_C(0x03)

/*! Enable signal integrity check for gyroscope offset error estimation. */
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_EN_SIG_INT_VALID_MSK                                UINT8_C(0x40)
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_EN_SIG_INT_VALID_POS                                UINT8_C(0x06)

/*! Threshold for signal integrity check after gyroscope offset error estimation. Range = 0 to 7. Value = (0.184 +
 * 0.2*x^2) dps */
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_SIG_INT_THRES_MSK                                   UINT16_C(0x380)
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_SIG_INT_THRES_POS                                   UINT8_C(0x07)

/*! Update user offset registers with estimated offset
 * values after feature completion */
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_APPLY_CORR_MSK                                      UINT16_C(0x800)
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_APPLY_CORR_POS                                      UINT8_C(0x0B)

/*! Enable accelerometer based motion detection during gyroscope offset error estimation. */
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_2_EN_MOTION_DETECT_MSK                                UINT8_C(0x01)
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_2_EN_MOTION_DETECT_POS                                UINT8_C(0x00)

/*! Maximum acceptable acceleration change between two accelerometer samples. Range = 0 to 31. Value = 3mg + 0.6212 *
 * thres ^ 2. */
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_2_MOTION_DETECT_THRES_MSK                             UINT8_C(0x3E)
#define BMI423_GYR_OFFS_EST_GYR_OFFS_EST_2_MOTION_DETECT_THRES_POS                             UINT8_C(0x01)

/*! Self-test result of accelerometer X-axis */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_X_OK_MSK                                   UINT8_C(0x01)
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_X_OK_POS                                   UINT8_C(0x00)

/*! Self-test result of accelerometer Y-axis */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_Y_OK_MSK                                   UINT8_C(0x02)
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_Y_OK_POS                                   UINT8_C(0x01)

/*! Self-test result of accelerometer Z-axis */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_Z_OK_MSK                                   UINT8_C(0x04)
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_Z_OK_POS                                   UINT8_C(0x02)

/*! Self-test result of gyroscope X-axis */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_X_OK_MSK                                   UINT8_C(0x08)
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_X_OK_POS                                   UINT8_C(0x03)

/*! Self-test result of gyroscope Y-axis */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_Y_OK_MSK                                   UINT8_C(0x10)
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_Y_OK_POS                                   UINT8_C(0x04)

/*! Self-test result of gyroscope Z-axis */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_Z_OK_MSK                                   UINT8_C(0x20)
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_Z_OK_POS                                   UINT8_C(0x05)

/*! Self-test result of gyroscope drive */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_DRIVE_OK_MSK                                    UINT8_C(0x40)
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_DRIVE_OK_POS                                    UINT8_C(0x06)

/*! Self-test of accelerometer successful */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_ST_OK_MSK                                       UINT8_C(0x80)
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_ST_OK_POS                                       UINT8_C(0x07)

/*! Self-test of gyroscope successful */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_ST_OK_MSK                                       UINT16_C(0x100)
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_ST_OK_POS                                       UINT8_C(0x08)

/*! Offset error estimated for accelerometer X-axis in 8g range. */
#define BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_X_OFFS_EST_8G_X_MSK                             UINT8_C(0xFF)
#define BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_X_OFFS_EST_8G_X_POS                             UINT8_C(0x00)

/*! Offset error estimated for accelerometer Y-axis in 8g range. */
#define BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Y_OFFS_EST_8G_Y_MSK                             UINT8_C(0xFF)
#define BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Y_OFFS_EST_8G_Y_POS                             UINT8_C(0x00)

/*! Offset error estimated for accelerometer Y-axis in 8g range. */
#define BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Z_OFFS_EST_8G_Z_MSK                             UINT8_C(0xFF)
#define BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Z_OFFS_EST_8G_Z_POS                             UINT8_C(0x00)

/*! Offset error estimated for accelerometer X-axis in 32g range. */
#define BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_X_OFFS_EST_32G_X_MSK                           UINT8_C(0xFF)
#define BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_X_OFFS_EST_32G_X_POS                           UINT8_C(0x00)

/*! Offset error estimated for accelerometer Y-axis in 32g range. */
#define BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Y_OFFS_EST_32G_Y_MSK                           UINT8_C(0xFF)
#define BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Y_OFFS_EST_32G_Y_POS                           UINT8_C(0x00)

/*! Offset error estimated for accelerometer Y-axis in 32g range. */
#define BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Z_OFFS_EST_32G_Z_MSK                           UINT8_C(0xFF)
#define BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Z_OFFS_EST_32G_Z_POS                           UINT8_C(0x00)

/*! Offset error estimated for gyroscope X-Axis */
#define BMI423_GYR_OFFS_RESULT_GYR_OFFS_EST_X_OFFS_EST_X_MSK                                   UINT8_C(0xFF)
#define BMI423_GYR_OFFS_RESULT_GYR_OFFS_EST_X_OFFS_EST_X_POS                                   UINT8_C(0x00)

/*! Offset error estimated for gyroscope Y-Axis */
#define BMI423_GYR_OFFS_RESULT_GYR_OFFS_EST_Y_OFFS_EST_Y_MSK                                   UINT8_C(0xFF)
#define BMI423_GYR_OFFS_RESULT_GYR_OFFS_EST_Y_OFFS_EST_Y_POS                                   UINT8_C(0x00)

/*! Offset error estimated for gyroscope Z-Axis */
#define BMI423_GYR_OFFS_RESULT_GYR_OFFS_EST_Z_OFFS_EST_Z_MSK                                   UINT8_C(0xFF)
#define BMI423_GYR_OFFS_RESULT_GYR_OFFS_EST_Z_OFFS_EST_Z_POS                                   UINT8_C(0x00)

/*! Map accelerometer and gyroscope axis to desired axis exchange in the form new_axis=old_axis */
#define BMI423_AXIS_MAP_AXIS_MAP_AXIS_EX_MSK                                                   UINT8_C(0x07)
#define BMI423_AXIS_MAP_AXIS_MAP_AXIS_EX_POS                                                   UINT8_C(0x00)

/*! Invert the x axis of accelerometer and gyroscope */
#define BMI423_AXIS_MAP_AXIS_MAP_INVERT_X_MSK                                                  UINT8_C(0x08)
#define BMI423_AXIS_MAP_AXIS_MAP_INVERT_X_POS                                                  UINT8_C(0x03)

/*! Invert the y axis of accelerometer and gyroscope */
#define BMI423_AXIS_MAP_AXIS_MAP_INVERT_Y_MSK                                                  UINT8_C(0x10)
#define BMI423_AXIS_MAP_AXIS_MAP_INVERT_Y_POS                                                  UINT8_C(0x04)

/*! Invert the z axis of accelerometer and gyroscope */
#define BMI423_AXIS_MAP_AXIS_MAP_INVERT_Z_MSK                                                  UINT8_C(0x20)
#define BMI423_AXIS_MAP_AXIS_MAP_INVERT_Z_POS                                                  UINT8_C(0x05)

/*! IMU data extraction from saturation flag */
#define BMI423_ACC_SAT_FLAG_ACC_DATA_MSK                                                       UINT32_C(0xFFFFFFFE)

/*! IMU saturation flag extraction */
#define BMI423_ACC_SAT_FLAG_SAT_FLAG_MSK                                                       UINT8_C(0x01)

/*! IMU data extraction from saturation flag */
#define BMI423_GYRO_SAT_FLAG_GYRO_DATA_MSK                                                     UINT32_C(0xFFFFFFFE)

/*! IMU saturation flag extraction */
#define BMI423_GYRO_SAT_FLAG_SAT_FLAG_MSK                                                      UINT8_C(0x01)

/*! IMU data extraction from saturation flag */
#define BMI423_IMU_SAT_FLAG_IMU_DATA_MSK                                                       UINT32_C(0xFFFFFFFE)

/*! IMU saturation flag extraction */
#define BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK                                                       UINT8_C(0x01)

/******************************************************************************/
/****************** Macros to define supported field values *******************/
/******************************************************************************/
/*! Macros to define the supported chip_id enum values */
/*! Product identifier for BMI423 */
#define BMI423_USR_CHIP_ID_CHIP_ID_BMI423                                                      UINT8_C(0xAB)

/*! Macros to define the supported fatal_err enum values */
/*! No error */
#define BMI423_USR_ERR_REG_FATAL_ERR_OKAY                                                      UINT8_C(0x00)

/*! Error */
#define BMI423_USR_ERR_REG_FATAL_ERR_ERROR                                                     UINT8_C(0x01)

/*! Macros to define the supported gyr_err enum values */
/*! No error */
#define BMI423_USR_ERR_REG_GYR_ERR_OKAY                                                        UINT8_C(0x00)

/*! Error */
#define BMI423_USR_ERR_REG_GYR_ERR_ERROR                                                       UINT8_C(0x01)

/*! Macros to define the supported nvm_prog_err enum values */
/*! No error during NVM_PROG command execution */
#define BMI423_USR_ERR_REG_NVM_PROG_ERR_OKAY                                                   UINT8_C(0x00)

/*! Error during NVM_PROG command execution */
#define BMI423_USR_ERR_REG_NVM_PROG_ERR_ERROR                                                  UINT8_C(0x01)

/*! Macros to define the supported acc_conf_err enum values */
/*! Accel sensor configuration okay */
#define BMI423_USR_ERR_REG_ACC_CONF_ERR_OKAY                                                   UINT8_C(0x00)

/*! Accel sensor configuration invalid */
#define BMI423_USR_ERR_REG_ACC_CONF_ERR_ERROR                                                  UINT8_C(0x01)

/*! Macros to define the supported gyr_conf_err enum values */
/*! Gyro sensor configuration okay */
#define BMI423_USR_ERR_REG_GYR_CONF_ERR_OKAY                                                   UINT8_C(0x00)

/*! Gyro sensor configuration invalid */
#define BMI423_USR_ERR_REG_GYR_CONF_ERR_ERROR                                                  UINT8_C(0x01)

/*! Macros to define the supported i3c_te0_err enum values */
/*! No error */
#define BMI423_USR_ERR_REG_I3C_TE0_ERR_OKAY                                                    UINT8_C(0x00)

/*! Error */
#define BMI423_USR_ERR_REG_I3C_TE0_ERR_ERROR                                                   UINT8_C(0x01)

/*! Macros to define the supported i3c_te1_err enum values */
/*! No error */
#define BMI423_USR_ERR_REG_I3C_TE1_ERR_OKAY                                                    UINT8_C(0x00)

/*! Error */
#define BMI423_USR_ERR_REG_I3C_TE1_ERR_ERROR                                                   UINT8_C(0x01)

/*! Macros to define the supported i3c_te2_err enum values */
/*! No error */
#define BMI423_USR_ERR_REG_I3C_TE2_ERR_OKAY                                                    UINT8_C(0x00)

/*! Error */
#define BMI423_USR_ERR_REG_I3C_TE2_ERR_ERROR                                                   UINT8_C(0x01)

/*! Macros to define the supported i3c_te3_err enum values */
/*! No error */
#define BMI423_USR_ERR_REG_I3C_TE3_ERR_OKAY                                                    UINT8_C(0x00)

/*! Error */
#define BMI423_USR_ERR_REG_I3C_TE3_ERR_ERROR                                                   UINT8_C(0x01)

/*! Macros to define the supported i3c_te4_err enum values */
/*! No error */
#define BMI423_USR_ERR_REG_I3C_TE4_ERR_OKAY                                                    UINT8_C(0x00)

/*! Error */
#define BMI423_USR_ERR_REG_I3C_TE4_ERR_ERROR                                                   UINT8_C(0x01)

/*! Macros to define the supported i3c_te5_err enum values */
/*! No error */
#define BMI423_USR_ERR_REG_I3C_TE5_ERR_OKAY                                                    UINT8_C(0x00)

/*! Error */
#define BMI423_USR_ERR_REG_I3C_TE5_ERR_ERROR                                                   UINT8_C(0x01)

/*! Macros to define the supported cmd_rdy enum values */
/*! Command in progress. */
#define BMI423_USR_STATUS_CMD_RDY_BUSY                                                         UINT8_C(0x00)

/*! Command decoder is ready to accept a new command. */
#define BMI423_USR_STATUS_CMD_RDY_READY                                                        UINT8_C(0x01)

/*! Macros to define the supported status_ww_wakeup_drop enum values */
/*! No Gesture */
#define BMI423_USR_FEATURE_STATUS_1_STATUS_WW_WAKEUP_DROP_NO_GESTURE                           UINT8_C(0x00)

/*! Wake-up event */
#define BMI423_USR_FEATURE_STATUS_1_STATUS_WW_WAKEUP_DROP_WAKEUP                               UINT8_C(0x01)

/*! Drop event */
#define BMI423_USR_FEATURE_STATUS_1_STATUS_WW_WAKEUP_DROP_DROP                                 UINT8_C(0x02)

/*! Macros to define the supported wrist_gesture enum values */
/*! No Gesture */
#define BMI423_USR_FEATURE_STATUS_1_WRIST_GESTURE_NO_GESTURE                                   UINT8_C(0x00)

/*! Jiggle Gesture */
#define BMI423_USR_FEATURE_STATUS_1_WRIST_GESTURE_JIGGLE                                       UINT8_C(0x01)

/*! Flick in gesture */
#define BMI423_USR_FEATURE_STATUS_1_WRIST_GESTURE_FLICK_IN                                     UINT8_C(0x02)

/*! Flick out gesture */
#define BMI423_USR_FEATURE_STATUS_1_WRIST_GESTURE_FLICK_OUT                                    UINT8_C(0x03)

/*! Macros to define the supported detected_activity enum values */
/*! Unknown activity */
#define BMI423_USR_FEATURE_STATUS_1_DETECTED_ACTIVITY_ACT_UNKNOWN                              UINT8_C(0x00)

/*! Still activity detected */
#define BMI423_USR_FEATURE_STATUS_1_DETECTED_ACTIVITY_ACT_STILL                                UINT8_C(0x01)

/*! Walking activity detected */
#define BMI423_USR_FEATURE_STATUS_1_DETECTED_ACTIVITY_ACT_WALK                                 UINT8_C(0x02)

/*! Runinng activity detected */
#define BMI423_USR_FEATURE_STATUS_1_DETECTED_ACTIVITY_ACT_RUN                                  UINT8_C(0x03)

/*! Cycling activity detected */
#define BMI423_USR_FEATURE_STATUS_1_DETECTED_ACTIVITY_ACT_BICYCLE                              UINT8_C(0x04)

/*! Invehicle detected */
#define BMI423_USR_FEATURE_STATUS_1_DETECTED_ACTIVITY_ACT_INVEHICLE                            UINT8_C(0x05)

/*! Macros to define the supported feat_eng_state enum values */
/*! Feature engine is disabled and no feature processing can be performed on feature engine */
#define BMI423_USR_FEATURE_IO_0_FEAT_ENG_STATE_FEAT_ENG_STOPPED                                UINT8_C(0x00)

/*! User feature processing mode where feature such as Generic interrupt, tap detector, I3C sync are supported */
#define BMI423_USR_FEATURE_IO_0_FEAT_ENG_STATE_FEAT_MODE                                       UINT8_C(0x01)

/*! Mode in which the self-test or self-calibration of the sensor is executed. Features which are supported in
 * SELF_TEST_CALIB_MODE are ACC_SELF_TEST, GYR_SELF_TEST, ACC_OFFS_EST, GYR_OFFS_EST */
#define BMI423_USR_FEATURE_IO_0_FEAT_ENG_STATE_SELF_TEST_CALIB_MODE                            UINT8_C(0x02)

/*! Macros to define the supported cmd_response_feature enum values */
/*! No explicit selection */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_FEATURE_NO_SEL                                    UINT8_C(0x00)

/*! Self test of accelerometer response */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_FEATURE_ACC_SELF_TEST                             UINT8_C(0x02)

/*! Self test of gyroscope sense response */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_FEATURE_GYR_SELF_TEST                             UINT8_C(0x03)

/*! Offset error estimation of gyroscope response */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_FEATURE_GYR_OFFS_EST                              UINT8_C(0x06)

/*! Offset error estimation of accelerometer response */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_FEATURE_ACC_OFFS_EST                              UINT8_C(0x08)

/*! Axis remapping response */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_FEATURE_AXIS_REMAP                                UINT8_C(0x09)

/*! Macros to define the supported cmd_handler enum values */
/*! No command processing ongoing, ready to accept command */
#define BMI423_USR_FEATURE_IO_0_CMD_HANDLER_CMD_RDY                                            UINT8_C(0x00)

/*! Command processing is in-progress, new command will be ignored */
#define BMI423_USR_FEATURE_IO_0_CMD_HANDLER_CMD_BUSY                                           UINT8_C(0x01)

/*! Macros to define the supported cmd_response enum values */
/*! Reset / Default state - no valid response available yet */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_RESET_DEFAULT                                     UINT8_C(0x00)

/*! Success with no additional info */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_SUCCESS                                           UINT8_C(0x01)

/*! Offset estimation is completed successfully, saturation of results detected */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_SUCCESS_OFFS_SATURATE                             UINT8_C(0x02)

/*! Sensor boot / start-up error */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_ERR_SENSOR                                        UINT8_C(0x11)

/*! Precondition error in starting the feature */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_ERR_PRECON                                        UINT8_C(0x12)

/*! Motion detected during feature processing */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_ERR_MOTION_DETECT                                 UINT8_C(0x13)

/*! Error in sensor configuration from user interface */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_ERR_UI_SENSOR_CONF                                UINT8_C(0x15)

/*! Invalid */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_ERR_INV_FEAT_SELECT                               UINT8_C(0x16)

/*! Sanity check failed during feature processing */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_ERR_SANITY_CHECK                                  UINT8_C(0x17)

/*! Self-test failed */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_ERR_SELF_TEST_FAIL                                UINT8_C(0x1C)

/*! General Error */
#define BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_ERROR                                             UINT8_C(0x1F)

/*! Macros to define the supported cmd_status enum values */
/*! Command is accepted for processing */
#define BMI423_USR_FEATURE_IO_0_CMD_STATUS_CMD_ACCEPTED                                        UINT8_C(0x00)

/*! Command ignored due to on-going processing */
#define BMI423_USR_FEATURE_IO_0_CMD_STATUS_CMD_IGNORED                                         UINT8_C(0x01)

/*! Macros to define the supported wrng_acc_odr enum values */
/*! Accelerometer ODR is compatible with feature requirements */
#define BMI423_USR_FEATURE_IO_0_WRNG_ACC_ODR_ODR_OK                                            UINT8_C(0x00)

/*! Accelerometer ODR is incompatible with feature requirements */
#define BMI423_USR_FEATURE_IO_0_WRNG_ACC_ODR_INSUF_ODR                                         UINT8_C(0x01)

/*! Macros to define the supported wrng_acc_range enum values */
/*! Accelerometer range is compatible with feature requirements */
#define BMI423_USR_FEATURE_IO_0_WRNG_ACC_RANGE_RANGE_OK                                        UINT8_C(0x00)

/*! Accelerometer range is incompatible with feature requirements, Insufficient range selected for sensor core */
#define BMI423_USR_FEATURE_IO_0_WRNG_ACC_RANGE_INSUF_RANGE                                     UINT8_C(0x01)

/*!Macros to define the supported cmd_feature_select values */
/*! No explicit selection */
#define BMI423_USR_FEATURE_IO_1_CMD_FEATURE_SELECT_NO_SEL                                      UINT8_C(0x00)

/*! Self test of accelerometer */
#define BMI423_USR_FEATURE_IO_1_CMD_FEATURE_SELECT_ACC_SELF_TEST                               UINT8_C(0x02)

/*! Self test of gyroscope sense */
#define BMI423_USR_FEATURE_IO_1_CMD_FEATURE_SELECT_GYR_SELF_TEST                               UINT8_C(0x03)

/*! Offset error estimation of gyroscope */
#define BMI423_USR_FEATURE_IO_1_CMD_FEATURE_SELECT_GYR_OFFS_EST                                UINT8_C(0x06)

/*! Offset error estimation of accelerometer */
#define BMI423_USR_FEATURE_IO_1_CMD_FEATURE_SELECT_ACC_OFFS_EST                                UINT8_C(0x08)

/*! Axis remapping */
#define BMI423_USR_FEATURE_IO_1_CMD_FEATURE_SELECT_AXIS_REMAP                                  UINT8_C(0x09)

/*!Macros to define the supported cond_alt2usr_switch values */
/*! Auto-config switch is disabled */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_OFF                                        UINT8_C(0x00)

/*! Step detection */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_STEP_DETECT                                UINT8_C(0x01)

/*! Step counter watermark interrupt */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_STEP_COUNTER_WM                            UINT8_C(0x02)

/*! Significant motion event */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_SIG_MOTION                                 UINT8_C(0x03)

/*! generic interrupt any-motion */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_GEN_INT_ANYMO                              UINT8_C(0x04)

/*! generic interrupt no-motion */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_GEN_INT_NOMO                               UINT8_C(0x05)

/*! generic interrupt low-g */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_GEN_INT_LOWG                               UINT8_C(0x06)

/*! generic interrupt high-g */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_GEN_INT_HIGHG                              UINT8_C(0x07)

/*! single tap */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_SINGLE_TAP                                 UINT8_C(0x08)

/*! double tap */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_DOUBLE_TAP                                 UINT8_C(0x09)

/*! triple tap */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_TRIPLE_TAP                                 UINT8_C(0x0A)

/*! Wrist-wear-wakeup event */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_WRIST_WEAR_WAKEUP                          UINT8_C(0x0B)

/*! Wrist gesture detection event */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_WRIST_GES_DETECT                           UINT8_C(0x0C)

/*! Activity change event from activity recognizer */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_ACTVITY_RECOGNIZER                         UINT8_C(0x0D)

/*! Voice activity detection event */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_VOICE_ACTIVITY_DETECTOR                    UINT8_C(0x0E)

/*! low power wakeup */
#define BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH_LPWUP                                      UINT8_C(0x0F)

/*!Macros to define the supported cond_usr2alt_switch values */
/*! Auto-config switch is disabled */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_OFF                                        UINT8_C(0x00)

/*! Step detection */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_STEP_DETECT                                UINT8_C(0x01)

/*! Step counter watermark interrupt */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_STEP_COUNTER_WM                            UINT8_C(0x02)

/*! Significant motion event */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_SIG_MOTION                                 UINT8_C(0x03)

/*! generic interrupt any-motion */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_GEN_INT_ANYMO                              UINT8_C(0x04)

/*! generic interrupt no-motion */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_GEN_INT_NOMO                               UINT8_C(0x05)

/*! generic interrupt low-g */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_GEN_INT_LOWG                               UINT8_C(0x06)

/*! generic interrupt high-g */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_GEN_INT_HIGHG                              UINT8_C(0x07)

/*! single tap */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_SINGLE_TAP                                 UINT8_C(0x08)

/*! double tap */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_DOUBLE_TAP                                 UINT8_C(0x09)

/*! triple tap */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_TRIPLE_TAP                                 UINT8_C(0x0A)

/*! Wrist-wear-wakeup event */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_WRIST_WEAR_WAKEUP                          UINT8_C(0x0B)

/*! Wrist gesture detection event */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_WRIST_GES_DETECT                           UINT8_C(0x0C)

/*! Activity change event from activity recognizer */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_ACTVITY_RECOGNIZER                         UINT8_C(0x0D)

/*! Voice activity detection event */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_VOICE_ACTIVITY_DETECTOR                    UINT8_C(0x0E)

/*! low power wakeup */
#define BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH_LPWUP                                      UINT8_C(0x0F)

/*!Macros to define the supported acc_filter_type values */
/*! IIR filter is bypassed */
#define BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE_BYP                                             UINT8_C(0x00)

/*! 1st order IIR filter with -20dB roll-off */
#define BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE_IIR1                                            UINT8_C(0x01)

/*! 2nd order IIR filter with -40dB roll-off */
#define BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE_IIR2                                            UINT8_C(0x02)

/*! 3rd order IIR filter with -60dB roll-off */
#define BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE_IIR3                                            UINT8_C(0x03)

/*!Macros to define the supported gyr_filter_type values */
/*! IIR filter is bypassed */
#define BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE_BYP                                             UINT8_C(0x00)

/*! 1st order IIR filter with -20dB roll-off */
#define BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE_IIR1                                            UINT8_C(0x01)

/*! 2nd order IIR filter with -40dB roll-off */
#define BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE_IIR2                                            UINT8_C(0x02)

/*! 3rd order IIR filter with -60dB roll-off */
#define BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE_IIR3                                            UINT8_C(0x03)

/*!Macros to define the supported acc_odr values */
/*! ODR = 0.78125Hz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ0P78                                                     UINT8_C(0x01)

/*! ODR = 1.5625Hz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ1P56                                                     UINT8_C(0x02)

/*! ODR = 3.125Hz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ3P125                                                    UINT8_C(0x03)

/*! ODR = 6.25Hz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ6P25                                                     UINT8_C(0x04)

/*! ODR = 12.5Hz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ12P5                                                     UINT8_C(0x05)

/*! ODR = 25Hz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ25                                                       UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ50                                                       UINT8_C(0x07)

/*! ODR = 100Hz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ100                                                      UINT8_C(0x08)

/*! ODR = 200Hz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ200                                                      UINT8_C(0x09)

/*! ODR = 400Hz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ400                                                      UINT8_C(0x0A)

/*! ODR = 800Hz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ800                                                      UINT8_C(0x0B)

/*! ODR = 1.6kHz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ1K6                                                      UINT8_C(0x0C)

/*! ODR = 3.2kHz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ3K2                                                      UINT8_C(0x0D)

/*! ODR = 6.4kHz */
#define BMI423_USR_ACC_CONF_ACC_ODR_HZ6K4                                                      UINT8_C(0x0E)

/*!Macros to define the supported acc_range values */
/*! +/-2g, available only if legacy_range_conf is set: 61.04μg/LSB */
#define BMI423_USR_ACC_CONF_ACC_RANGE_G2                                                       UINT8_C(0x00)

/*! +/-4g, available only if legacy_range_conf is set: 122.07μg/LSB */
#define BMI423_USR_ACC_CONF_ACC_RANGE_G4                                                       UINT8_C(0x01)

/*! +/-8g, 954ng/LSB (if legacy_range_conf is set: 244.14μg/LSB) */
#define BMI423_USR_ACC_CONF_ACC_RANGE_G8                                                       UINT8_C(0x02)

/*! +/-16g, available only if legacy_range_conf is set: 488.28μg/LSB */
#define BMI423_USR_ACC_CONF_ACC_RANGE_G16                                                      UINT8_C(0x03)

/*! +/-32g, 7.63μg/LSB (if legacy_range_conf is set: 1.953mg/LSB) */
#define BMI423_USR_ACC_CONF_ACC_RANGE_G32                                                      UINT8_C(0x04)

/*!Macros to define the supported acc_bw values */
/*! BW = acc_odr/2 but max 800Hz */
#define BMI423_USR_ACC_CONF_ACC_BW_AUTO                                                        UINT8_C(0x00)

/*! BW = 25Hz */
#define BMI423_USR_ACC_CONF_ACC_BW_HZ25                                                        UINT8_C(0x01)

/*! BW = 50Hz */
#define BMI423_USR_ACC_CONF_ACC_BW_HZ50                                                        UINT8_C(0x02)

/*! BW = 100Hz */
#define BMI423_USR_ACC_CONF_ACC_BW_HZ100                                                       UINT8_C(0x03)

/*! BW = 200Hz */
#define BMI423_USR_ACC_CONF_ACC_BW_HZ200                                                       UINT8_C(0x04)

/*! BW = 400Hz */
#define BMI423_USR_ACC_CONF_ACC_BW_HZ400                                                       UINT8_C(0x05)

/*! BW = 800Hz */
#define BMI423_USR_ACC_CONF_ACC_BW_HZ800                                                       UINT8_C(0x06)

/*!Macros to define the supported acc_avg_num values */
/*! No averaging; pass sample without filtering */
#define BMI423_USR_ACC_CONF_ACC_AVG_NUM_AVG1                                                   UINT8_C(0x00)

/*! Averaging of 2 samples */
#define BMI423_USR_ACC_CONF_ACC_AVG_NUM_AVG2                                                   UINT8_C(0x01)

/*! Averaging of 4 samples */
#define BMI423_USR_ACC_CONF_ACC_AVG_NUM_AVG4                                                   UINT8_C(0x02)

/*! Averaging of 8 samples */
#define BMI423_USR_ACC_CONF_ACC_AVG_NUM_AVG8                                                   UINT8_C(0x03)

/*! Averaging of 16 samples */
#define BMI423_USR_ACC_CONF_ACC_AVG_NUM_AVG16                                                  UINT8_C(0x04)

/*! Averaging of 32 samples */
#define BMI423_USR_ACC_CONF_ACC_AVG_NUM_AVG32                                                  UINT8_C(0x05)

/*! Averaging of 64 samples */
#define BMI423_USR_ACC_CONF_ACC_AVG_NUM_AVG64                                                  UINT8_C(0x06)

/*!Macros to define the supported acc_mode values */
/*! Disables the accelerometer */
#define BMI423_USR_ACC_CONF_ACC_MODE_OFF                                                       UINT8_C(0x00)

/*! Ultra low power: Enables the accelerometer with sensing operated in duty-cycling and reduced power */
#define BMI423_USR_ACC_CONF_ACC_MODE_ULP                                                       UINT8_C(0x02)

/*! Low power: Enables the accelerometer with sensing operated in duty-cycling */
#define BMI423_USR_ACC_CONF_ACC_MODE_LPM                                                       UINT8_C(0x03)

/*! Normal: Enables the accelerometer in continuous operation state with reduced current */
#define BMI423_USR_ACC_CONF_ACC_MODE_NORM                                                      UINT8_C(0x04)

/*! High performance: Enables the accelerometer in high performance continuous operation state */
#define BMI423_USR_ACC_CONF_ACC_MODE_HPM                                                       UINT8_C(0x07)

#define BMI423_GET_ACC_RANGE_VAL(range)                                                        (range##_VAL)
#define BMI423_USR_ACC_CONF_ACC_RANGE_G2_VAL                                                   (2.0f)
#define BMI423_USR_ACC_CONF_ACC_RANGE_G4_VAL                                                   (4.0f)
#define BMI423_USR_ACC_CONF_ACC_RANGE_G8_VAL                                                   (8.0f)
#define BMI423_USR_ACC_CONF_ACC_RANGE_G16_VAL                                                  (16.0f)
#define BMI423_USR_ACC_CONF_ACC_RANGE_G32_VAL                                                  (32.0f)

/*!Macros to define the supported gyr_odr values */
/*! ODR = 0.78125Hz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ0P78                                                     UINT8_C(0x01)

/*! ODR = 1.5625Hz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ1P56                                                     UINT8_C(0x02)

/*! ODR = 3.125Hz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ3P125                                                    UINT8_C(0x03)

/*! ODR = 6.25Hz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ6P25                                                     UINT8_C(0x04)

/*! ODR = 12.5Hz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ12P5                                                     UINT8_C(0x05)

/*! ODR = 25Hz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ25                                                       UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ50                                                       UINT8_C(0x07)

/*! ODR = 100Hz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ100                                                      UINT8_C(0x08)

/*! ODR = 200Hz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ200                                                      UINT8_C(0x09)

/*! ODR = 400Hz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ400                                                      UINT8_C(0x0A)

/*! ODR = 800Hz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ800                                                      UINT8_C(0x0B)

/*! ODR = 1.6kHz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ1K6                                                      UINT8_C(0x0C)

/*! ODR = 3.2kHz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ3K2                                                      UINT8_C(0x0D)

/*! ODR = 6.4kHz */
#define BMI423_USR_GYR_CONF_GYR_ODR_HZ6K4                                                      UINT8_C(0x0E)

/*!Macros to define the supported gyr_range values */
/*! +/-125°/s, available only if legacy_range_conf is set: 3.81mDPS/LSB */
#define BMI423_USR_GYR_CONF_GYR_RANGE_DPS125                                                   UINT8_C(0x00)

/*! +/-250°/s, available only if legacy_range_conf is set: 7.63mDPS/LSB */
#define BMI423_USR_GYR_CONF_GYR_RANGE_DPS250                                                   UINT8_C(0x01)

/*! +/-500°/s, available only if legacy_range_conf is set: 15.26mDPS/LSB */
#define BMI423_USR_GYR_CONF_GYR_RANGE_DPS500                                                   UINT8_C(0x02)

/*! +/-1000°/s, available only if legacy_range_conf is set: 30.52mDPS/LSB */
#define BMI423_USR_GYR_CONF_GYR_RANGE_DPS1K                                                    UINT8_C(0x03)

/*! +/-2000°/s, available only if legacy_range_conf is set: 61.04mDPS/LSB */
#define BMI423_USR_GYR_CONF_GYR_RANGE_DPS2K                                                    UINT8_C(0x04)

/*! +/-4000°/s, 476.8μDPS/LSB (if legacy_range_conf is set: 122.07mDPS/LSB) */
#define BMI423_USR_GYR_CONF_GYR_RANGE_DPS4K                                                    UINT8_C(0x05)

/*!Macros to define the supported gyr_bw values */
/*! BW = gyr_odr/2 but max 800Hz */
#define BMI423_USR_GYR_CONF_GYR_BW_AUTO                                                        UINT8_C(0x00)

/*! BW = 25Hz */
#define BMI423_USR_GYR_CONF_GYR_BW_HZ25                                                        UINT8_C(0x01)

/*! BW = 50Hz */
#define BMI423_USR_GYR_CONF_GYR_BW_HZ50                                                        UINT8_C(0x02)

/*! BW = 100Hz */
#define BMI423_USR_GYR_CONF_GYR_BW_HZ100                                                       UINT8_C(0x03)

/*! BW = 200Hz */
#define BMI423_USR_GYR_CONF_GYR_BW_HZ200                                                       UINT8_C(0x04)

/*! BW = 400Hz */
#define BMI423_USR_GYR_CONF_GYR_BW_HZ400                                                       UINT8_C(0x05)

/*! BW = 800Hz */
#define BMI423_USR_GYR_CONF_GYR_BW_HZ800                                                       UINT8_C(0x06)

/*!Macros to define the supported gyr_avg_num values */
/*! No averaging; pass sample without filtering */
#define BMI423_USR_GYR_CONF_GYR_AVG_NUM_AVG1                                                   UINT8_C(0x00)

/*! Averaging of 2 samples */
#define BMI423_USR_GYR_CONF_GYR_AVG_NUM_AVG2                                                   UINT8_C(0x01)

/*! Averaging of 4 samples */
#define BMI423_USR_GYR_CONF_GYR_AVG_NUM_AVG4                                                   UINT8_C(0x02)

/*! Averaging of 8 samples */
#define BMI423_USR_GYR_CONF_GYR_AVG_NUM_AVG8                                                   UINT8_C(0x03)

/*! Averaging of 16 samples */
#define BMI423_USR_GYR_CONF_GYR_AVG_NUM_AVG16                                                  UINT8_C(0x04)

/*! Averaging of 32 samples */
#define BMI423_USR_GYR_CONF_GYR_AVG_NUM_AVG32                                                  UINT8_C(0x05)

/*! Averaging of 64 samples */
#define BMI423_USR_GYR_CONF_GYR_AVG_NUM_AVG64                                                  UINT8_C(0x06)

/*!Macros to define the supported gyr_mode values */
/*! Disables the gyroscope */
#define BMI423_USR_GYR_CONF_GYR_MODE_OFF                                                       UINT8_C(0x00)

/*! Drive-only: Disables the gyroscope but keep the gyroscope drive enabled */
#define BMI423_USR_GYR_CONF_GYR_MODE_DRV                                                       UINT8_C(0x01)

/*! Low power: Enables the gyroscope with sensing operated in duty-cycling
 * (operation below 5°C not recommended) */
#define BMI423_USR_GYR_CONF_GYR_MODE_LPM                                                       UINT8_C(0x03)

/*! Normal: Enables the gyroscope in continuous operation state with reduced current */
#define BMI423_USR_GYR_CONF_GYR_MODE_NORM                                                      UINT8_C(0x04)

/*! High performance: Enables the gyroscope in high performance continuous operation state */
#define BMI423_USR_GYR_CONF_GYR_MODE_HPM                                                       UINT8_C(0x07)

/*!Macros to define the supported alt_acc_filter_type values */
/*! IIR filter is bypassed */
#define BMI423_USR_ALT_FILTER_CONF_ALT_ACC_FILTER_TYPE_BYP                                     UINT8_C(0x00)

/*! 1st order IIR filter with -20dB roll-off */
#define BMI423_USR_ALT_FILTER_CONF_ALT_ACC_FILTER_TYPE_IIR1                                    UINT8_C(0x01)

/*! 2nd order IIR filter with -40dB roll-off */
#define BMI423_USR_ALT_FILTER_CONF_ALT_ACC_FILTER_TYPE_IIR2                                    UINT8_C(0x02)

/*! 3rd order IIR filter with -60dB roll-off */
#define BMI423_USR_ALT_FILTER_CONF_ALT_ACC_FILTER_TYPE_IIR3                                    UINT8_C(0x03)

/*!Macros to define the supported alt_gyr_filter_type values */
/*! IIR filter bypass */
#define BMI423_USR_ALT_FILTER_CONF_ALT_GYR_FILTER_TYPE_BYP                                     UINT8_C(0x00)

/*! 1st order IIR filter with -20dB roll-off */
#define BMI423_USR_ALT_FILTER_CONF_ALT_GYR_FILTER_TYPE_IIR1                                    UINT8_C(0x01)

/*! 2nd order IIR filter with -40dB roll-off */
#define BMI423_USR_ALT_FILTER_CONF_ALT_GYR_FILTER_TYPE_IIR2                                    UINT8_C(0x02)

/*! 3rd order IIR filter with -60dB roll-off */
#define BMI423_USR_ALT_FILTER_CONF_ALT_GYR_FILTER_TYPE_IIR3                                    UINT8_C(0x03)

/*!Macros to define the supported alt_acc_odr values */
/*! ODR = 0.78125Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ0P78                                             UINT8_C(0x01)

/*! ODR = 1.5625Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ1P56                                             UINT8_C(0x02)

/*! ODR = 3.125Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ3P125                                            UINT8_C(0x03)

/*! ODR = 6.25Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ6P25                                             UINT8_C(0x04)

/*! ODR = 12.5Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ12P5                                             UINT8_C(0x05)

/*! ODR = 25Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ25                                               UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ50                                               UINT8_C(0x07)

/*! ODR = 100Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ100                                              UINT8_C(0x08)

/*! ODR = 200Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ200                                              UINT8_C(0x09)

/*! ODR = 400Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ400                                              UINT8_C(0x0A)

/*! ODR = 800Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ800                                              UINT8_C(0x0B)

/*! ODR = 1.6kHz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ1K6                                              UINT8_C(0x0C)

/*! ODR = 3.2kHz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ3K2                                              UINT8_C(0x0D)

/*! ODR = 6.4kHz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR_HZ6K4                                              UINT8_C(0x0E)

/*!Macros to define the supported alt_acc_range values */
/*! +/-2g, available only if legacy_range_conf is set: 61.04μg/LSB */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE_G2                                               UINT8_C(0x00)

/*! +/-4g, available only if legacy_range_conf is set: 122.07μg/LSB */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE_G4                                               UINT8_C(0x01)

/*! +/-8g, 954ng/LSB (if legacy_range_conf is set: 244.14μg/LSB) */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE_G8                                               UINT8_C(0x02)

/*! +/-16g, available only if legacy_range_conf is set: 488.28μg/LSB */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE_G16                                              UINT8_C(0x03)

/*! +/-32g, 7.63μg/LSB (if legacy_range_conf is set: 1.953mg/LSB) */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE_G32                                              UINT8_C(0x04)

/*!Macros to define the supported alt_acc_bw values */
/*! BW = acc_odr/2 but max 800Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW_AUTO                                                UINT8_C(0x00)

/*! BW = 25Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW_HZ25                                                UINT8_C(0x01)

/*! BW = 50Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW_HZ50                                                UINT8_C(0x02)

/*! BW = 100Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW_HZ100                                               UINT8_C(0x03)

/*! BW = 200Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW_HZ200                                               UINT8_C(0x04)

/*! BW = 400Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW_HZ400                                               UINT8_C(0x05)

/*! BW = 800Hz */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW_HZ800                                               UINT8_C(0x06)

/*!Macros to define the supported alt_acc_avg_num values */
/*! No averaging; pass sample without filtering */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM_AVG1                                           UINT8_C(0x00)

/*! Averaging of 2 samples */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM_AVG2                                           UINT8_C(0x01)

/*! Averaging of 4 samples */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM_AVG4                                           UINT8_C(0x02)

/*! Averaging of 8 samples */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM_AVG8                                           UINT8_C(0x03)

/*! Averaging of 16 samples */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM_AVG16                                          UINT8_C(0x04)

/*! Averaging of 32 samples */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM_AVG32                                          UINT8_C(0x05)

/*! Averaging of 64 samples */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM_AVG64                                          UINT8_C(0x06)

/*!Macros to define the supported alt_acc_mode values */
/*! Disables the accelerometer */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE_OFF                                               UINT8_C(0x00)

/*! Ultra low power: Enables the accelerometer with sensing operated in duty-cycling and reduced power */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE_ULP                                               UINT8_C(0x02)

/*! Low power: Enables the accelerometer with sensing operated in duty-cycling */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE_LPM                                               UINT8_C(0x03)

/*! Normal: Enables the accelerometer in continuous operation state with reduced current */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE_NORM                                              UINT8_C(0x04)

/*! High performance: Enables the accelerometer in high performance continuous operation state */
#define BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE_HPM                                               UINT8_C(0x07)

/*!Macros to define the supported alt_gyr_odr values */
/*! ODR = 0.78125Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ0P78                                             UINT8_C(0x01)

/*! ODR = 1.5625Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ1P56                                             UINT8_C(0x02)

/*! ODR = 3.125Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ3P125                                            UINT8_C(0x03)

/*! ODR = 6.25Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ6P25                                             UINT8_C(0x04)

/*! ODR = 12.5Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ12P5                                             UINT8_C(0x05)

/*! ODR = 25Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ25                                               UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ50                                               UINT8_C(0x07)

/*! ODR = 100Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ100                                              UINT8_C(0x08)

/*! ODR = 200Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ200                                              UINT8_C(0x09)

/*! ODR = 400Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ400                                              UINT8_C(0x0A)

/*! ODR = 800Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ800                                              UINT8_C(0x0B)

/*! ODR = 1.6kHz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ1K6                                              UINT8_C(0x0C)

/*! ODR = 3.2kHz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ3K2                                              UINT8_C(0x0D)

/*! ODR = 6.4kHz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR_HZ6K4                                              UINT8_C(0x0E)

/*! Macros to define the supported alt_gyr_range enum values */
/*! +/-125°/s, available only if legacy_range_conf is set: 3.81mDPS/LSB */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE_DPS125                                           UINT8_C(0x00)

/*! +/-250°/s, available only if legacy_range_conf is set: 7.63mDPS/LSB */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE_DPS250                                           UINT8_C(0x01)

/*! +/-500°/s, available only if legacy_range_conf is set: 15.26mDPS/LSB */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE_DPS500                                           UINT8_C(0x02)

/*! +/-1000°/s, available only if legacy_range_conf is set: 30.52mDPS/LSB */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE_DPS1K                                            UINT8_C(0x03)

/*! +/-2000°/s, available only if legacy_range_conf is set: 61.04mDPS/LSB */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE_DPS2K                                            UINT8_C(0x04)

/*! +/-4000°/s, 476.8μDPS/LSB (if legacy_range_conf is set: 122.07mDPS/LSB) */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE_DPS4K                                            UINT8_C(0x05)

/*! DPS values associated with each gyro range macro */
#define BMI423_USR_GYR_CONF_GYR_RANGE_DPS125_VAL                                               (125.0f)
#define BMI423_USR_GYR_CONF_GYR_RANGE_DPS250_VAL                                               (250.0f)
#define BMI423_USR_GYR_CONF_GYR_RANGE_DPS500_VAL                                               (500.0f)
#define BMI423_USR_GYR_CONF_GYR_RANGE_DPS1K_VAL                                                (1000.0f)
#define BMI423_USR_GYR_CONF_GYR_RANGE_DPS2K_VAL                                                (2000.0f)
#define BMI423_USR_GYR_CONF_GYR_RANGE_DPS4K_VAL                                                (4000.0f)

/*! Macro function to get the DPS value associated with each defined gyro range */
#define BMI423_GET_GYR_DPS_VAL(dps)                                                            (dps##_VAL)

/*!Macros to define the supported alt_gyr_bw values */
/*! BW = gyr_odr/2 but max 800Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW_AUTO                                                UINT8_C(0x00)

/*! BW = 25Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW_HZ25                                                UINT8_C(0x01)

/*! BW = 50Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW_HZ50                                                UINT8_C(0x02)

/*! BW = 100Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW_HZ100                                               UINT8_C(0x03)

/*! BW = 200Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW_HZ200                                               UINT8_C(0x04)

/*! BW = 400Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW_HZ400                                               UINT8_C(0x05)

/*! BW = 800Hz */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW_HZ800                                               UINT8_C(0x06)

/*!Macros to define the supported alt_gyr_avg_num values */
/*! No averaging; pass sample without filtering */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM_AVG1                                           UINT8_C(0x00)

/*! Averaging of 2 samples */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM_AVG2                                           UINT8_C(0x01)

/*! Averaging of 4 samples */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM_AVG4                                           UINT8_C(0x02)

/*! Averaging of 8 samples */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM_AVG8                                           UINT8_C(0x03)

/*! Averaging of 16 samples */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM_AVG16                                          UINT8_C(0x04)

/*! Averaging of 32 samples */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM_AVG32                                          UINT8_C(0x05)

/*! Averaging of 64 samples */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM_AVG64                                          UINT8_C(0x06)

/*!Macros to define the supported alt_gyr_mode values */
/*! Disables the gyroscope */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE_OFF                                               UINT8_C(0x00)

/*! Drive-only: Disables the gyroscope but keep the gyroscope drive enabled */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE_DRV                                               UINT8_C(0x01)

/*! Low power: Enables the gyroscope with sensing operated in duty-cycling
 * (operation below 5°C not recommended) */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE_LPM                                               UINT8_C(0x03)

/*! Normal: Enables the gyroscope in continuous operation state with reduced current */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE_NORM                                              UINT8_C(0x04)

/*! High performance: Enables the gyroscope in high performance continuous operation state */
#define BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE_HPM                                               UINT8_C(0x07)

/*!Macros to define the supported acc_st_status values */
/*! Selftest has not been started yet */
#define BMI423_USR_SELFTEST_STATUS_ACC_ST_STATUS_OPEN                                          UINT8_C(0x00)

/*! Selftest is in progress */
#define BMI423_USR_SELFTEST_STATUS_ACC_ST_STATUS_RUN                                           UINT8_C(0x01)

/*! Selftest is done and returned: successed */
#define BMI423_USR_SELFTEST_STATUS_ACC_ST_STATUS_SUCCESSED                                     UINT8_C(0x02)

/*! Selftest is done and returned: fail */
#define BMI423_USR_SELFTEST_STATUS_ACC_ST_STATUS_FAIL                                          UINT8_C(0x03)

/*!Macros to define the supported gyr_st_status values */
/*! Selftest has not been started yet */
#define BMI423_USR_SELFTEST_STATUS_GYR_ST_STATUS_OPEN                                          UINT8_C(0x00)

/*! Selftest is in progress */
#define BMI423_USR_SELFTEST_STATUS_GYR_ST_STATUS_RUN                                           UINT8_C(0x01)

/*! Selftest is done and returned: successed */
#define BMI423_USR_SELFTEST_STATUS_GYR_ST_STATUS_SUCCESSED                                     UINT8_C(0x02)

/*! Selftest is done and returned: fail */
#define BMI423_USR_SELFTEST_STATUS_GYR_ST_STATUS_FAIL                                          UINT8_C(0x03)

/*!Macros to define the supported cor_config values */
/*! clear-on-read (CoR) behaviour where all bits of a register are cleared after it has been read */
#define BMI423_USR_HIF_CONFIG_COR_CONFIG_COR                                                   UINT8_C(0x00)

/*! clear-on-write (CoW) behaviour where a bit of a register is only cleared by an explicit write to 0b1 */
#define BMI423_USR_HIF_CONFIG_COR_CONFIG_COW                                                   UINT8_C(0x01)

/*!Macros to define the supported fifo_stop_on_full values */
/*! Continue writing to the data buffer by overwriting oldest samples */
#define BMI423_USR_FIFO_CONF_FIFO_STOP_ON_FULL_DISABLE                                         UINT8_C(0x00)

/*! Stop writing into the FIFO data buffer when full */
#define BMI423_USR_FIFO_CONF_FIFO_STOP_ON_FULL_ENABLE                                          UINT8_C(0x01)

/*!Macros to define the supported fifo_en values */
/*! FIFO is disabled. No data is written into the FIFO memory. */
#define BMI423_USR_FIFO_CONF_FIFO_EN_DISABLE                                                   UINT8_C(0x00)

/*! FIFO is enabled. Data may be written into the FIFO memory. */
#define BMI423_USR_FIFO_CONF_FIFO_EN_ENABLE                                                    UINT8_C(0x01)

/*!Macros to define the supported fifo_acc_en values */
/*! Accelerometer data not included. */
#define BMI423_USR_FIFO_CONF_FIFO_ACC_EN_DISABLE                                               UINT8_C(0x00)

/*! Accelerometer data is included. */
#define BMI423_USR_FIFO_CONF_FIFO_ACC_EN_ENABLE                                                UINT8_C(0x01)

/*!Macros to define the supported fifo_gyr_en values */
/*! Gyroscope data not included. */
#define BMI423_USR_FIFO_CONF_FIFO_GYR_EN_DISABLE                                               UINT8_C(0x00)

/*! Gyroscope data is included. */
#define BMI423_USR_FIFO_CONF_FIFO_GYR_EN_ENABLE                                                UINT8_C(0x01)

/*!Macros to define the supported fifo_temp_en values */
/*! Temperature data not included. */
#define BMI423_USR_FIFO_CONF_FIFO_TEMP_EN_DISABLE                                              UINT8_C(0x00)

/*! Temperature data is included. */
#define BMI423_USR_FIFO_CONF_FIFO_TEMP_EN_ENABLE                                               UINT8_C(0x01)

/*!Macros to define the supported fifo_sensor_time values */
/*! No sensor time is recoded in the FIFO data buffer. */
#define BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_OFF                                              UINT8_C(0x00)

/*! Sensor time is only provided as dedicated frame after FIFO becomes empty during a read burst. */
#define BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_DEDICATED_FRAME                                  UINT8_C(0x01)

/*! Current sensor time is included in each FIFO data buffer frame. */
#define BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_EACH_FRAME                                       UINT8_C(0x02)

/*!Macros to define the supported int1_lvl values */
/*! active low */
#define BMI423_USR_IO_INT_CTRL_INT1_LVL_ACTIVE_LOW                                             UINT8_C(0x00)

/*! active high */
#define BMI423_USR_IO_INT_CTRL_INT1_LVL_ACTIVE_HIGH                                            UINT8_C(0x01)

/*!Macros to define the supported int1_od values */
/*! push-pull */
#define BMI423_USR_IO_INT_CTRL_INT1_OD_PUSH_PULL                                               UINT8_C(0x00)

/*! open drain */
#define BMI423_USR_IO_INT_CTRL_INT1_OD_OPEN_DRAIN                                              UINT8_C(0x01)

/*!Macros to define the supported int2_lvl values */
/*! active low */
#define BMI423_USR_IO_INT_CTRL_INT2_LVL_ACTIVE_LOW                                             UINT8_C(0x00)

/*! active high */
#define BMI423_USR_IO_INT_CTRL_INT2_LVL_ACTIVE_HIGH                                            UINT8_C(0x01)

/*!Macros to define the supported int2_od values */
/*! push-pull */
#define BMI423_USR_IO_INT_CTRL_INT2_OD_PUSH_PULL                                               UINT8_C(0x00)

/*! open drain */
#define BMI423_USR_IO_INT_CTRL_INT2_OD_OPEN_DRAIN                                              UINT8_C(0x01)

/*!Macros to define the supported int1_mode values */
/*! Output disabled. */
#define BMI423_USR_INT_CONF_INT1_MODE_OFF                                                      UINT8_C(0x00)

/*! Latched interrupts mode. */
#define BMI423_USR_INT_CONF_INT1_MODE_LATCHED                                                  UINT8_C(0x01)

/*! Pulsed interrupt mode with short pulses. */
#define BMI423_USR_INT_CONF_INT1_MODE_PULSED_SHORT                                             UINT8_C(0x02)

/*! Pulsed interrupt mode with long pulses. */
#define BMI423_USR_INT_CONF_INT1_MODE_PULSED_LONG                                              UINT8_C(0x03)

/*!Macros to define the supported int2_mode values */
/*! Output disabled. */
#define BMI423_USR_INT_CONF_INT2_MODE_OFF                                                      UINT8_C(0x00)

/*! Latched interrupts mode. */
#define BMI423_USR_INT_CONF_INT2_MODE_LATCHED                                                  UINT8_C(0x01)

/*! Pulsed interrupt mode with short pulses. */
#define BMI423_USR_INT_CONF_INT2_MODE_PULSED_SHORT                                             UINT8_C(0x02)

/*! Pulsed interrupt mode with long pulses. */
#define BMI423_USR_INT_CONF_INT2_MODE_PULSED_LONG                                              UINT8_C(0x03)

/*!Macros to define the supported acc_drdy_int_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_HW_ACC_DRDY_INT_MAP_UNMAPPED                                        UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_HW_ACC_DRDY_INT_MAP_INT1                                            UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_HW_ACC_DRDY_INT_MAP_INT2                                            UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_HW_ACC_DRDY_INT_MAP_IBI                                             UINT8_C(0x03)

/*!Macros to define the supported gyr_drdy_int_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_HW_GYR_DRDY_INT_MAP_UNMAPPED                                        UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_HW_GYR_DRDY_INT_MAP_INT1                                            UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_HW_GYR_DRDY_INT_MAP_INT2                                            UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_HW_GYR_DRDY_INT_MAP_IBI                                             UINT8_C(0x03)

/*!Macros to define the supported temp_drdy_int_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_HW_TEMP_DRDY_INT_MAP_UNMAPPED                                       UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_HW_TEMP_DRDY_INT_MAP_INT1                                           UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_HW_TEMP_DRDY_INT_MAP_INT2                                           UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_HW_TEMP_DRDY_INT_MAP_IBI                                            UINT8_C(0x03)

/*!Macros to define the supported fifo_wm_int_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_HW_FIFO_WM_INT_MAP_UNMAPPED                                         UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_HW_FIFO_WM_INT_MAP_INT1                                             UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_HW_FIFO_WM_INT_MAP_INT2                                             UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_HW_FIFO_WM_INT_MAP_IBI                                              UINT8_C(0x03)

/*!Macros to define the supported fifo_full_int_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_HW_FIFO_FULL_INT_MAP_UNMAPPED                                       UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_HW_FIFO_FULL_INT_MAP_INT1                                           UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_HW_FIFO_FULL_INT_MAP_INT2                                           UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_HW_FIFO_FULL_INT_MAP_IBI                                            UINT8_C(0x03)

/*!Macros to define the supported lp_wup_int_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_HW_LP_WUP_INT_MAP_UNMAPPED                                          UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_HW_LP_WUP_INT_MAP_INT1                                              UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_HW_LP_WUP_INT_MAP_INT2                                              UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_HW_LP_WUP_INT_MAP_IBI                                               UINT8_C(0x03)

/*!Macros to define the supported sd_scwm_sigmo_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_FEAT_ENG_SD_SCWM_SIGMO_MAP_UNMAPPED                                 UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_SD_SCWM_SIGMO_MAP_INT1                                     UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_SD_SCWM_SIGMO_MAP_INT2                                     UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_FEAT_ENG_SD_SCWM_SIGMO_MAP_IBI                                      UINT8_C(0x03)

/*!Macros to define the supported gen_int_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_FEAT_ENG_GEN_INT_MAP_UNMAPPED                                       UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_GEN_INT_MAP_INT1                                           UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_GEN_INT_MAP_INT2                                           UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_FEAT_ENG_GEN_INT_MAP_IBI                                            UINT8_C(0x03)

/*!Macros to define the supported tap_int_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_FEAT_ENG_TAP_INT_MAP_UNMAPPED                                       UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_TAP_INT_MAP_INT1                                           UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_TAP_INT_MAP_INT2                                           UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_FEAT_ENG_TAP_INT_MAP_IBI                                            UINT8_C(0x03)

/*!Macros to define the supported www_wgd_int_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_FEAT_ENG_WWW_WGD_INT_MAP_UNMAPPED                                   UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_WWW_WGD_INT_MAP_INT1                                       UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_WWW_WGD_INT_MAP_INT2                                       UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_FEAT_ENG_WWW_WGD_INT_MAP_IBI                                        UINT8_C(0x03)

/*! Macros to define the supported act_change_map enum values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_FEAT_ENG_ACT_CHANGE_MAP_UNMAPPED                                    UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_ACT_CHANGE_MAP_INT1                                        UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_ACT_CHANGE_MAP_INT2                                        UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_FEAT_ENG_ACT_CHANGE_MAP_IBI                                         UINT8_C(0x03)

/*!Macros to define the supported vad_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_FEAT_ENG_VAD_MAP_UNMAPPED                                           UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_VAD_MAP_INT1                                               UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_VAD_MAP_INT2                                               UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_FEAT_ENG_VAD_MAP_IBI                                                UINT8_C(0x03)

/*!Macros to define the supported cmd_exe_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_FEAT_ENG_CMD_EXE_MAP_UNMAPPED                                       UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_CMD_EXE_MAP_INT1                                           UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_CMD_EXE_MAP_INT2                                           UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_FEAT_ENG_CMD_EXE_MAP_IBI                                            UINT8_C(0x03)

/*!Macros to define the supported lpwup_dur values */
/*! one sample */
#define BMI423_USR_LPWUP_CFG_LPWUP_DUR_ONE                                                     UINT8_C(0x00)

/*! two samples */
#define BMI423_USR_LPWUP_CFG_LPWUP_DUR_TWO                                                     UINT8_C(0x01)

/*! three samples */
#define BMI423_USR_LPWUP_CFG_LPWUP_DUR_THREE                                                   UINT8_C(0x02)

/*! four samples */
#define BMI423_USR_LPWUP_CFG_LPWUP_DUR_FOUR                                                    UINT8_C(0x03)

/*! five samples */
#define BMI423_USR_LPWUP_CFG_LPWUP_DUR_FIVE                                                    UINT8_C(0x04)

/*! six samples */
#define BMI423_USR_LPWUP_CFG_LPWUP_DUR_SIX                                                     UINT8_C(0x05)

/*! seven samples */
#define BMI423_USR_LPWUP_CFG_LPWUP_DUR_SEVEN                                                   UINT8_C(0x06)

/*! eight samples */
#define BMI423_USR_LPWUP_CFG_LPWUP_DUR_EIGHT                                                   UINT8_C(0x07)

/*!Macros to define the supported feat_eng_mode values */
/*! Memory is un-powered, feature engine is disabled. */
#define BMI423_USR_FEAT_ENG_GLOB_CTRL_FEAT_ENG_MODE_FEAT_ENG_OFF                               UINT8_C(0x00)

/*! The feature data port is ready, but the feature engine is disabled. */
#define BMI423_USR_FEAT_ENG_GLOB_CTRL_FEAT_ENG_MODE_FEAT_DATA_RDY                              UINT8_C(0x01)

/*! The feature data port and feature engine are ready. */
#define BMI423_USR_FEAT_ENG_GLOB_CTRL_FEAT_ENG_MODE_FEAT_ENG_ON                                UINT8_C(0x03)

/*!Macros to define the supported wake_on_trig values */
/*! The feature engine will not be enabled in case of LP-WAKEUP event */
#define BMI423_USR_FEAT_ENG_GLOB_CTRL_WAKE_ON_TRIG_DISABLE                                     UINT8_C(0x00)

/*! The feature engine will be enabled in case of LP-WAKEUP event independent of feat_eng_mode setting */
#define BMI423_USR_FEAT_ENG_GLOB_CTRL_WAKE_ON_TRIG_ENABLE                                      UINT8_C(0x01)

/*!Macros to define the supported data_addr values */
/*! address (0x2) to access register GENERAL_SETTINGS */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GENERAL_SETTINGS                              UINT8_C(0x02)

/*! address (0x3) to access register FEATURE_ODR_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_FEATURE_ODR_1                                 UINT8_C(0x03)

/*! address (0x4) to access register FEATURE_ODR_2 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_FEATURE_ODR_2                                 UINT8_C(0x04)

/*! address (0x7) to access register GEN_INT_ANYMO_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_ANYMO_1                               UINT8_C(0x07)

/*! address (0x8) to access register GEN_INT_ANYMO_2 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_ANYMO_2                               UINT8_C(0x08)

/*! address (0x9) to access register GEN_INT_ANYMO_3 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_ANYMO_3                               UINT8_C(0x09)

/*! address (0xa) to access register GEN_INT_ANYMO_4 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_ANYMO_4                               UINT8_C(0x0A)

/*! address (0xb) to access register GEN_INT_ANYMO_5 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_ANYMO_5                               UINT8_C(0x0B)

/*! address (0xc) to access register GEN_INT_ANYMO_6 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_ANYMO_6                               UINT8_C(0x0C)

/*! address (0xd) to access register GEN_INT_ANYMO_7 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_ANYMO_7                               UINT8_C(0x0D)

/*! address (0xe) to access register GEN_INT_NOMO_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_NOMO_1                                UINT8_C(0x0E)

/*! address (0xf) to access register GEN_INT_NOMO_2 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_NOMO_2                                UINT8_C(0x0F)

/*! address (0x10) to access register GEN_INT_NOMO_3 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_NOMO_3                                UINT8_C(0x10)

/*! address (0x11) to access register GEN_INT_NOMO_4 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_NOMO_4                                UINT8_C(0x11)

/*! address (0x12) to access register GEN_INT_NOMO_5 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_NOMO_5                                UINT8_C(0x12)

/*! address (0x13) to access register GEN_INT_NOMO_6 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_NOMO_6                                UINT8_C(0x13)

/*! address (0x14) to access register GEN_INT_NOMO_7 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_NOMO_7                                UINT8_C(0x14)

/*! address (0x15) to access register GEN_INT_LOWG_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_LOWG_1                                UINT8_C(0x15)

/*! address (0x16) to access register GEN_INT_LOWG_2 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_LOWG_2                                UINT8_C(0x16)

/*! address (0x17) to access register GEN_INT_LOWG_3 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_LOWG_3                                UINT8_C(0x17)

/*! address (0x18) to access register GEN_INT_LOWG_4 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_LOWG_4                                UINT8_C(0x18)

/*! address (0x19) to access register GEN_INT_LOWG_5 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_LOWG_5                                UINT8_C(0x19)

/*! address (0x1a) to access register GEN_INT_LOWG_6 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_LOWG_6                                UINT8_C(0x1A)

/*! address (0x1b) to access register GEN_INT_LOWG_7 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_LOWG_7                                UINT8_C(0x1B)

/*! address (0x1c) to access register GEN_INT_HIGHG_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_HIGHG_1                               UINT8_C(0x1C)

/*! address (0x1d) to access register GEN_INT_HIGHG_2 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_HIGHG_2                               UINT8_C(0x1D)

/*! address (0x1e) to access register GEN_INT_HIGHG_3 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_HIGHG_3                               UINT8_C(0x1E)

/*! address (0x1f) to access register GEN_INT_HIGHG_4 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_HIGHG_4                               UINT8_C(0x1F)

/*! address (0x20) to access register GEN_INT_HIGHG_5 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_HIGHG_5                               UINT8_C(0x20)

/*! address (0x21) to access register GEN_INT_HIGHG_6 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_HIGHG_6                               UINT8_C(0x21)

/*! address (0x22) to access register GEN_INT_HIGHG_7 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GEN_INT_HIGHG_7                               UINT8_C(0x22)

/*! address (0x23) to access register TAP_DETECTOR_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_TAP_DETECTOR_1                                UINT8_C(0x23)

/*! address (0x24) to access register TAP_DETECTOR_2 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_TAP_DETECTOR_2                                UINT8_C(0x24)

/*! address (0x25) to access register TAP_DETECTOR_3 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_TAP_DETECTOR_3                                UINT8_C(0x25)

/*! address (0x26) to access register STEP_COUNTER_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_1                                UINT8_C(0x26)

/*! address (0x27) to access register STEP_COUNTER_2 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_2                                UINT8_C(0x27)

/*! address (0x28) to access register STEP_COUNTER_3 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_3                                UINT8_C(0x28)

/*! address (0x29) to access register STEP_COUNTER_4 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_4                                UINT8_C(0x29)

/*! address (0x2a) to access register STEP_COUNTER_5 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_5                                UINT8_C(0x2A)

/*! address (0x2b) to access register STEP_COUNTER_6 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_6                                UINT8_C(0x2B)

/*! address (0x2c) to access register STEP_COUNTER_7 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_7                                UINT8_C(0x2C)

/*! address (0x2d) to access register STEP_COUNTER_8 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_8                                UINT8_C(0x2D)

/*! address (0x2e) to access register STEP_COUNTER_9 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_9                                UINT8_C(0x2E)

/*! address (0x2f) to access register STEP_COUNTER_10 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_10                               UINT8_C(0x2F)

/*! address (0x30) to access register STEP_COUNTER_11 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_11                               UINT8_C(0x30)

/*! address (0x31) to access register STEP_COUNTER_12 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_12                               UINT8_C(0x31)

/*! address (0x32) to access register STEP_COUNTER_13 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_13                               UINT8_C(0x32)

/*! address (0x33) to access register STEP_COUNTER_14 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_14                               UINT8_C(0x33)

/*! address (0x34) to access register STEP_COUNTER_15 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_15                               UINT8_C(0x34)

/*! address (0x35) to access register STEP_COUNTER_16 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_16                               UINT8_C(0x35)

/*! address (0x36) to access register STEP_COUNTER_17 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_17                               UINT8_C(0x36)

/*! address (0x37) to access register STEP_COUNTER_18 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_STEP_COUNTER_18                               UINT8_C(0x37)

/*! address (0x38) to access register SIGNIFICANT_MOTION_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_SIGNIFICANT_MOTION_1                          UINT8_C(0x38)

/*! address (0x39) to access register SIGNIFICANT_MOTION_2 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_SIGNIFICANT_MOTION_2                          UINT8_C(0x39)

/*! address (0x3a) to access register SIGNIFICANT_MOTION_3 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_SIGNIFICANT_MOTION_3                          UINT8_C(0x3A)

/*! Address (0x3b) to access register WRIST_GESTURE_DETECTOR_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_GESTURE_DETECTOR_1                      UINT8_C(0x3B)

/*! Address (0x3c) to access register WRIST_GESTURE_DETECTOR_2 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_GESTURE_DETECTOR_2                      UINT8_C(0x3C)

/*! Address (0x3d) to access register WRIST_GESTURE_DETECTOR_3 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_GESTURE_DETECTOR_3                      UINT8_C(0x3D)

/*! Address (0x3e) to access register WRIST_GESTURE_DETECTOR_4 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_GESTURE_DETECTOR_4                      UINT8_C(0x3E)

/*! Address (0x3f) to access register WRIST_GESTURE_DETECTOR_5 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_GESTURE_DETECTOR_5                      UINT8_C(0x3F)

/*! Address (0x40) to access register WRIST_GESTURE_DETECTOR_6 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_GESTURE_DETECTOR_6                      UINT8_C(0x40)

/*! Address (0x43) to access register WRIST_GESTURE_DETECTOR_7 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_GESTURE_DETECTOR_7                      UINT8_C(0x43)

/*! Address (0x44) to access register WRIST_GESTURE_DETECTOR_8 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_GESTURE_DETECTOR_8                      UINT8_C(0x44)

/*! Address (0x45) to access register WRIST_WEAR_WAKEUP_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_WEAR_WAKEUP_1                           UINT8_C(0x45)

/*! Address (0x46) to access register WRIST_WEAR_WAKEUP_2 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_WEAR_WAKEUP_2                           UINT8_C(0x46)

/*! Address (0x47) to access register WRIST_WEAR_WAKEUP_3 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_WEAR_WAKEUP_3                           UINT8_C(0x47)

/*! Address (0x48) to access register WRIST_WEAR_WAKEUP_4 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_WEAR_WAKEUP_4                           UINT8_C(0x48)

/*! Address (0x49) to access register WRIST_WEAR_WAKEUP_5 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_WEAR_WAKEUP_5                           UINT8_C(0x49)

/*! Address (0x4a) to access register WRIST_WEAR_WAKEUP_6 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_WRIST_WEAR_WAKEUP_6                           UINT8_C(0x4A)

/*! address (0x4f) to access register VAD_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_VAD_1                                         UINT8_C(0x4F)

/*! Address (0x78) to access register ACC_ST */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_ACC_ST                                        UINT8_C(0x78)

/*! address (0x7d) to access register ACC_OFFS_EST_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_ACC_OFFS_EST_1                                UINT8_C(0x7D)

/*! address (0x7e) to access register GYR_ST_CONF_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GYR_ST_CONF_1                                 UINT8_C(0x7E)

/*! address (0x7f) to access register GYR_ST_CONF_2 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GYR_ST_CONF_2                                 UINT8_C(0x7F)

/*! address (0x81) to access register GYR_OFFS_EST_1 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GYR_OFFS_EST_1                                UINT8_C(0x81)

/*! address (0x82) to access register GYR_OFFS_EST_2 */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GYR_OFFS_EST_2                                UINT8_C(0x82)

/*! address (0x8f) to access register ST_RESULT */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_ST_RESULT                                     UINT8_C(0x8F)

/*! address (0x90) to access register ACC_OFFS_EST_8G_X */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_ACC_OFFS_EST_8G_X                             UINT8_C(0x90)

/*! address (0x91) to access register ACC_OFFS_EST_8G_Y */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_ACC_OFFS_EST_8G_Y                             UINT8_C(0x91)

/*! address (0x92) to access register ACC_OFFS_EST_8G_Z */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_ACC_OFFS_EST_8G_Z                             UINT8_C(0x92)

/*! address (0x93) to access register ACC_OFFS_EST_32G_X */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_ACC_OFFS_EST_32G_X                            UINT8_C(0x93)

/*! address (0x94) to access register ACC_OFFS_EST_32G_Y */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_ACC_OFFS_EST_32G_Y                            UINT8_C(0x94)

/*! address (0x95) to access register ACC_OFFS_EST_32G_Z */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_ACC_OFFS_EST_32G_Z                            UINT8_C(0x95)

/*! Address (0x96) to access register GYR_OFFS_EST_X */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GYR_OFFS_EST_X                                UINT8_C(0x96)

/*! Address (0x97) to access register GYR_OFFS_EST_Y */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GYR_OFFS_EST_Y                                UINT8_C(0x97)

/*! Address (0x98) to access register GYR_OFFS_EST_Z */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_GYR_OFFS_EST_Z                                UINT8_C(0x98)

/*! address (0x9d) to access register AXIS_MAP */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR_A_AXIS_MAP                                      UINT8_C(0x9D)

/*!Macros to define the supported data_cmd values */

/*! Terminates any active feature data transaction. Strongly recommended after a feature data read or write transaction
 * has been completed. */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD_TERMINATE                                        UINT8_C(0x00)

/*! Initializes a feature data read transaction. A new feature data read transaction can be initialized without
 * terminating any prior transaction. */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD_INIT_FEAT_DATA_READ                              UINT8_C(0x01)

/*! Initializes a feature data write transaction. A new feature data write transaction can be initialized without
 * terminating any prior transaction. */
#define BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD_INIT_FEAT_DATA_WRITE                             UINT8_C(0x02)

/*!Macros to define the supported spi_mode values */
/*! SPI 4-wire mode */
#define BMI423_USR_IO_IF_CONF_SPI_MODE_SPI4W                                                   UINT8_C(0x00)

/*! SPI 3-wire mode */
#define BMI423_USR_IO_IF_CONF_SPI_MODE_SPI3W                                                   UINT8_C(0x01)

/*!Macros to define the supported if_proto_force values */
/*! Auto protocol detection for serial interface (I2C/I3C by default with dummy read access to switch to SPI) */
#define BMI423_USR_IO_PAD_STRENGTH_IF_PROTO_FORCE_AUTO_DETECT                                  UINT8_C(0x00)

/*! I2C/I3C protocol force, not switching to SPI anymore with CSB toggling. Requires I2C communication and clearing of
 * NVM register to be able to use SPI again. */
#define BMI423_USR_IO_PAD_STRENGTH_IF_PROTO_FORCE_I2C_I3C                                      UINT8_C(0x01)

/*! SPI protocol force, directly using SPI after power-up. Requires SPI communication and clearing of NVM register to be
 * able to use I2C/I3C again after reboot. */
#define BMI423_USR_IO_PAD_STRENGTH_IF_PROTO_FORCE_SPI                                          UINT8_C(0x02)

/*! Not used, Same effect as Auto_detect */
#define BMI423_USR_IO_PAD_STRENGTH_IF_PROTO_FORCE_UNUSED                                       UINT8_C(0x03)

/*! Macros to define the supported leg_fatal_err enum values */
/*! No error */
#define BMI423_USR_LEG_ERR_REG_LEG_FATAL_ERR_OKAY                                              UINT8_C(0x00)

/*! Error */
#define BMI423_USR_LEG_ERR_REG_LEG_FATAL_ERR_ERROR                                             UINT8_C(0x01)

/*! Macros to define the supported leg_gyr_err enum values */
/*! No error */
#define BMI423_USR_LEG_ERR_REG_LEG_GYR_ERR_OKAY                                                UINT8_C(0x00)

/*! Error */
#define BMI423_USR_LEG_ERR_REG_LEG_GYR_ERR_ERROR                                               UINT8_C(0x01)

/*!Macros to define the supported leg_nvm_prog_err values */
/*! No error during NVM_PROG command execution */
#define BMI423_USR_LEG_ERR_REG_LEG_NVM_PROG_ERR_OKAY                                           UINT8_C(0x00)

/*! Error during NVM_PROG command execution */
#define BMI423_USR_LEG_ERR_REG_LEG_NVM_PROG_ERR_ERROR                                          UINT8_C(0x01)

/*!Macros to define the supported leg_acc_conf_err values */
/*! accel sensor configuration okay */
#define BMI423_USR_LEG_ERR_REG_LEG_ACC_CONF_ERR_OKAY                                           UINT8_C(0x00)

/*! accel sensor configuration invalid */
#define BMI423_USR_LEG_ERR_REG_LEG_ACC_CONF_ERR_ERROR                                          UINT8_C(0x01)

/*!Macros to define the supported leg_gyr_conf_err values */
/*! gyro sensor configuration okay */
#define BMI423_USR_LEG_ERR_REG_LEG_GYR_CONF_ERR_OKAY                                           UINT8_C(0x00)

/*! gyro sensor configuration invalid */
#define BMI423_USR_LEG_ERR_REG_LEG_GYR_CONF_ERR_ERROR                                          UINT8_C(0x01)

/*! Macros to define the supported leg_i3c_te0_err enum values */
/*! No error */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE0_ERR_OKAY                                            UINT8_C(0x00)

/*! Error */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE0_ERR_ERROR                                           UINT8_C(0x01)

/*! Macros to define the supported leg_i3c_te1_err enum values */
/*! No error */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE1_ERR_OKAY                                            UINT8_C(0x00)

/*! Error */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE1_ERR_ERROR                                           UINT8_C(0x01)

/*! Macros to define the supported leg_i3c_te2_err enum values */
/*! No error */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE2_ERR_OKAY                                            UINT8_C(0x00)

/*! Error */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE2_ERR_ERROR                                           UINT8_C(0x01)

/*! Macros to define the supported leg_i3c_te3_err enum values */
/*! No error */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE3_ERR_OKAY                                            UINT8_C(0x00)

/*! Error */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE3_ERR_ERROR                                           UINT8_C(0x01)

/*! Macros to define the supported leg_i3c_te4_err enum values */
/*! No error */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE4_ERR_OKAY                                            UINT8_C(0x00)

/*! Error */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE4_ERR_ERROR                                           UINT8_C(0x01)

/*! Macros to define the supported leg_i3c_te5_err enum values */
/*! No error */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE5_ERR_OKAY                                            UINT8_C(0x00)

/*! Error */
#define BMI423_USR_LEG_ERR_REG_LEG_I3C_TE5_ERR_ERROR                                           UINT8_C(0x01)

/*! Macros to define the supported leg_cmd_rdy enum values */
/*! Command in progress. */
#define BMI423_USR_LEG_STATUS_LEG_CMD_RDY_BUSY                                                 UINT8_C(0x00)

/*! Command decoder is ready to accept a new command. */
#define BMI423_USR_LEG_STATUS_LEG_CMD_RDY_READY                                                UINT8_C(0x01)

/*! Macros to define the supported legacy_range_conf enum values */
/*! 24 bit representation */
#define BMI423_USR_LEGACY_CONF_LEGACY_RANGE_CONF_NON_LEGACY                                    UINT8_C(0x00)

/*! 16 bit representation (legacy width) */
#define BMI423_USR_LEGACY_CONF_LEGACY_RANGE_CONF_LEGACY                                        UINT8_C(0x01)

/*! Macros to define the supported cmd enum values */
/*! Trigger the command related features based on FEAT_ENG_GP1.cmd_feature_select */
#define BMI423_USR_CMD_CMD_SW_CMD_TRIGGER                                                      UINT16_C(0x100)

/*! Trigger NVM User Prog: Do NVM_ERASE + NVM_PROG but for the user register pairs in NVM */
#define BMI423_USR_CMD_CMD_NVM_PROG                                                            UINT16_C(0xC0DE)

/*! Triggers a reset, all user configuration settings are overwritten with their default state */
#define BMI423_USR_CMD_CMD_SOFTRESET                                                           UINT16_C(0xDEAF)

/*! Macros to define the supported opt_sw_pwr_save_en enum values */
/*! Disable optimal power saving option in SW */
#define BMI423_GENERAL_SETTINGS_GENERAL_SETTINGS_OPT_SW_PWR_SAVE_EN_DISABLE                    UINT8_C(0x00)

/*! Enable optimal power saving option in SW */
#define BMI423_GENERAL_SETTINGS_GENERAL_SETTINGS_OPT_SW_PWR_SAVE_EN_ENABLE                     UINT8_C(0x01)

/*!Macros to define the supported rate_anymo values */
/*! ODR = 6.25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO_HZ6P25                                     UINT8_C(0x04)

/*! ODR = 12.5Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO_HZ12P5                                     UINT8_C(0x05)

/*! ODR = 25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO_HZ25                                       UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO_HZ50                                       UINT8_C(0x07)

/*! ODR = 100Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO_HZ100                                      UINT8_C(0x08)

/*! ODR = 200Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO_HZ200                                      UINT8_C(0x09)

/*! ODR = 400Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO_HZ400                                      UINT8_C(0x0A)

/*!Macros to define the supported rate_nomo values */
/*! ODR = 6.25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO_HZ6P25                                      UINT8_C(0x04)

/*! ODR = 12.5Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO_HZ12P5                                      UINT8_C(0x05)

/*! ODR = 25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO_HZ25                                        UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO_HZ50                                        UINT8_C(0x07)

/*! ODR = 100Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO_HZ100                                       UINT8_C(0x08)

/*! ODR = 200Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO_HZ200                                       UINT8_C(0x09)

/*! ODR = 400Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO_HZ400                                       UINT8_C(0x0A)

/*!Macros to define the supported rate_lowg values */
/*! ODR = 6.25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_LOWG_HZ6P25                                      UINT8_C(0x04)

/*! ODR = 12.5Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_LOWG_HZ12P5                                      UINT8_C(0x05)

/*! ODR = 25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_LOWG_HZ25                                        UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_LOWG_HZ50                                        UINT8_C(0x07)

/*! ODR = 100Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_LOWG_HZ100                                       UINT8_C(0x08)

/*! ODR = 200Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_LOWG_HZ200                                       UINT8_C(0x09)

/*! ODR = 400Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_LOWG_HZ400                                       UINT8_C(0x0A)

/*!Macros to define the supported rate_highg values */
/*! ODR = 6.25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_HIGHG_HZ6P25                                     UINT8_C(0x04)

/*! ODR = 12.5Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_HIGHG_HZ12P5                                     UINT8_C(0x05)

/*! ODR = 25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_HIGHG_HZ25                                       UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_HIGHG_HZ50                                       UINT8_C(0x07)

/*! ODR = 100Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_HIGHG_HZ100                                      UINT8_C(0x08)

/*! ODR = 200Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_HIGHG_HZ200                                      UINT8_C(0x09)

/*! ODR = 400Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_HIGHG_HZ400                                      UINT8_C(0x0A)

/*!Macros to define the supported sc_sample_rate values */
/*! ODR = 25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_SC_SAMPLE_RATE_HZ25                                   UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_SC_SAMPLE_RATE_HZ50                                   UINT8_C(0x07)

/*!Macros to define the supported sigmo_sample_rate values */
/*! ODR = 25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_SIGMO_SAMPLE_RATE_HZ25                                UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_SIGMO_SAMPLE_RATE_HZ50                                UINT8_C(0x07)

/*!Macros to define the supported www_sample_rate values */
/*! ODR = 12.5Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_WWW_SAMPLE_RATE_HZ12P5                                UINT8_C(0x05)

/*! ODR = 25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_WWW_SAMPLE_RATE_HZ25                                  UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_WWW_SAMPLE_RATE_HZ50                                  UINT8_C(0x07)

/*!Macros to define the supported wgd_sample_rate values */
/*! ODR = 25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_WGD_SAMPLE_RATE_HZ25                                  UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_2_WGD_SAMPLE_RATE_HZ50                                  UINT8_C(0x07)

/*!Macros to define the supported comb_sel_anymo values */

/*! One of the enabled axis should meet the
 * set condition */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_COMB_SEL_ANYMO_LOGICAL_OR                         UINT8_C(0x00)

/*! All of the enabled axis should meet the set
 * condition */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_COMB_SEL_ANYMO_LOGICAL_AND                        UINT8_C(0x01)

/*!Macros to define the supported axis_sel_anymo values */
/*! Select x-axis for any-motion */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_AXIS_SEL_ANYMO_AXIS_X                             UINT8_C(0x01)

/*! Select y-axis for any-motion */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_AXIS_SEL_ANYMO_AXIS_Y                             UINT8_C(0x02)

/*! Select x- and y-axis for any-motion */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_AXIS_SEL_ANYMO_AXIS_XY                            UINT8_C(0x03)

/*! Select z-axis for any-motion */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_AXIS_SEL_ANYMO_AXIS_Z                             UINT8_C(0x04)

/*! Select x- and z-axis selection for any-motion */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_AXIS_SEL_ANYMO_AXIS_XZ                            UINT8_C(0x05)

/*! Select y- and z-axis for any-motion */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_AXIS_SEL_ANYMO_AXIS_YZ                            UINT8_C(0x06)

/*! Select x-, y- and z-axis for any-motion */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_AXIS_SEL_ANYMO_AXIS_XYZ                           UINT8_C(0x07)

/*!Macros to define the supported criterion_sel_anymo values */

/*! Evaluate the condition for stationary state
 * of the device */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_CRITERION_SEL_ANYMO_INACTIVITY                    UINT8_C(0x00)

/*! Evaluate the condition for motion state of
 * the device */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_CRITERION_SEL_ANYMO_ACTIVITY                      UINT8_C(0x01)

/*!Macros to define the supported acc_ref_up_anymo values */
/*! On detection of the event */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_ACC_REF_UP_ANYMO_ONEVENT                          UINT8_C(0x00)

/*! On update of acceleration signal */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_ACC_REF_UP_ANYMO_ALWAYS                           UINT8_C(0x01)

/*! Manually update by host */
#define BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_ACC_REF_UP_ANYMO_MANUAL                           UINT8_C(0x02)

/*!Macros to define the supported comb_sel_nomo values */

/*! One of the enabled axis should meet the
 * set condition */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_COMB_SEL_NOMO_LOGICAL_OR                            UINT8_C(0x00)

/*! All of the enabled axis should meet the set
 * condition */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_COMB_SEL_NOMO_LOGICAL_AND                           UINT8_C(0x01)

/*!Macros to define the supported axis_sel_nomo values */
/*! Select x-axis for no-motion */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_AXIS_SEL_NOMO_AXIS_X                                UINT8_C(0x01)

/*! Select y-axis for no-motion */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_AXIS_SEL_NOMO_AXIS_Y                                UINT8_C(0x02)

/*! Select x- and y-axis for no-motion */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_AXIS_SEL_NOMO_AXIS_XY                               UINT8_C(0x03)

/*! Select z-axis for no-motion */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_AXIS_SEL_NOMO_AXIS_Z                                UINT8_C(0x04)

/*! Select x- and z-axis selection for no-motion */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_AXIS_SEL_NOMO_AXIS_XZ                               UINT8_C(0x05)

/*! Select y- and z-axis for no-motion */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_AXIS_SEL_NOMO_AXIS_YZ                               UINT8_C(0x06)

/*! Select x-, y- and z-axis for no-motion */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_AXIS_SEL_NOMO_AXIS_XYZ                              UINT8_C(0x07)

/*!Macros to define the supported criterion_sel_nomo values */

/*! Evaluate the condition for stationary state
 * of the device */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_CRITERION_SEL_NOMO_INACTIVITY                       UINT8_C(0x00)

/*! Evaluate the condition for motion state of
 * the device */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_CRITERION_SEL_NOMO_ACTIVITY                         UINT8_C(0x01)

/*!Macros to define the supported acc_ref_up_nomo values */
/*! On detection of the event */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_ACC_REF_UP_NOMO_ONEVENT                             UINT8_C(0x00)

/*! On update of acceleration signal */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_ACC_REF_UP_NOMO_ALWAYS                              UINT8_C(0x01)

/*! Manually update by host */
#define BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_ACC_REF_UP_NOMO_MANUAL                              UINT8_C(0x02)

/*!Macros to define the supported comb_sel_lowg values */

/*! One of the enabled axis should meet the
 * set condition */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_COMB_SEL_LOWG_LOGICAL_OR                            UINT8_C(0x00)

/*! All of the enabled axis should meet the set
 * condition */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_COMB_SEL_LOWG_LOGICAL_AND                           UINT8_C(0x01)

/*!Macros to define the supported axis_sel_lowg values */
/*! Select x-axis for low-g */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_AXIS_SEL_LOWG_AXIS_X                                UINT8_C(0x01)

/*! Select y-axis for low-g */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_AXIS_SEL_LOWG_AXIS_Y                                UINT8_C(0x02)

/*! Select x- and y-axis for low-g */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_AXIS_SEL_LOWG_AXIS_XY                               UINT8_C(0x03)

/*! Select z-axis for low-g */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_AXIS_SEL_LOWG_AXIS_Z                                UINT8_C(0x04)

/*! Select x- and z-axis selection for low-g */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_AXIS_SEL_LOWG_AXIS_XZ                               UINT8_C(0x05)

/*! Select y- and z-axis for low-g */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_AXIS_SEL_LOWG_AXIS_YZ                               UINT8_C(0x06)

/*! Select x-, y- and z-axis for low-g */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_AXIS_SEL_LOWG_AXIS_XYZ                              UINT8_C(0x07)

/*!Macros to define the supported criterion_sel_lowg values */

/*! Evaluate the condition for stationary state
 * of the device */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_CRITERION_SEL_LOWG_INACTIVITY                       UINT8_C(0x00)

/*! Evaluate the condition for motion state of
 * the device */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_CRITERION_SEL_LOWG_ACTIVITY                         UINT8_C(0x01)

/*!Macros to define the supported acc_ref_up_lowg values */
/*! On detection of the event */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_ACC_REF_UP_LOWG_ONEVENT                             UINT8_C(0x00)

/*! On update of acceleration signal */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_ACC_REF_UP_LOWG_ALWAYS                              UINT8_C(0x01)

/*! Manually update by host */
#define BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_ACC_REF_UP_LOWG_MANUAL                              UINT8_C(0x02)

/*!Macros to define the supported comb_sel_highg values */

/*! One of the enabled axis should meet the
 * set condition */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_COMB_SEL_HIGHG_LOGICAL_OR                         UINT8_C(0x00)

/*! All of the enabled axis should meet the set
 * condition */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_COMB_SEL_HIGHG_LOGICAL_AND                        UINT8_C(0x01)

/*!Macros to define the supported axis_sel_highg values */
/*! Select x-axis for high-g */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_AXIS_SEL_HIGHG_AXIS_X                             UINT8_C(0x01)

/*! Select y-axis for high-g */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_AXIS_SEL_HIGHG_AXIS_Y                             UINT8_C(0x02)

/*! Select x- and y-axis for high-g */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_AXIS_SEL_HIGHG_AXIS_XY                            UINT8_C(0x03)

/*! Select z-axis for high-g */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_AXIS_SEL_HIGHG_AXIS_Z                             UINT8_C(0x04)

/*! Select x- and z-axis selection for high-g */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_AXIS_SEL_HIGHG_AXIS_XZ                            UINT8_C(0x05)

/*! Select y- and z-axis for high-g */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_AXIS_SEL_HIGHG_AXIS_YZ                            UINT8_C(0x06)

/*! Select x-, y- and z-axis for high-g */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_AXIS_SEL_HIGHG_AXIS_XYZ                           UINT8_C(0x07)

/*!Macros to define the supported criterion_sel_highg values */

/*! Evaluate the condition for stationary state
 * of the device */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_CRITERION_SEL_HIGHG_INACTIVITY                    UINT8_C(0x00)

/*! Evaluate the condition for motion state of
 * the device */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_CRITERION_SEL_HIGHG_ACTIVITY                      UINT8_C(0x01)

/*!Macros to define the supported acc_ref_up_highg values */
/*! On detection of the event */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_ACC_REF_UP_HIGHG_ONEVENT                          UINT8_C(0x00)

/*! On update of acceleration signal */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_ACC_REF_UP_HIGHG_ALWAYS                           UINT8_C(0x01)

/*! Manually update by host */
#define BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_ACC_REF_UP_HIGHG_MANUAL                           UINT8_C(0x02)

/*!Macros to define the supported axis_sel values */
/*! Use x-axis for tap detection */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_AXIS_SEL_AXIS_X                                     UINT8_C(0x00)

/*! Use y-axis for tap detection */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_AXIS_SEL_AXIS_Y                                     UINT8_C(0x01)

/*! Use z-axis for tap detection */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_AXIS_SEL_AXIS_Z                                     UINT8_C(0x02)

/*!Macros to define the supported wait_for_timeout values */
/*! Report the gesture when detected */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_WAIT_FOR_TIMEOUT_DISABLE                            UINT8_C(0x00)

/*! Report the gesture after confirmation */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_WAIT_FOR_TIMEOUT_ENABLE                             UINT8_C(0x01)

/*!Macros to define the supported mode values */
/*! Sensitive detection mode */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_MODE_SENSITIVE                                      UINT8_C(0x00)

/*! Normal detection mode */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_MODE_NORMAL                                         UINT8_C(0x01)

/*! Robust detection mode */
#define BMI423_TAP_DETECTOR_TAP_DETECTOR_1_MODE_ROBUST                                         UINT8_C(0x02)

/*!Macros to define the supported reset_counter values */
/*! Do not reset */
#define BMI423_STEP_COUNTER_STEP_COUNTER_1_RESET_COUNTER_NO_RESET                              UINT8_C(0x00)

/*! Reset step count */
#define BMI423_STEP_COUNTER_STEP_COUNTER_1_RESET_COUNTER_RESET                                 UINT8_C(0x01)

/*! Macros to define the supported device_wear_position enum values */
/*! Left arm / wrist */
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_8_DEVICE_WEAR_POSITION_LEFT       UINT8_C(0x00)

/*! Right arm / wrist */
#define BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_8_DEVICE_WEAR_POSITION_RIGHT      UINT8_C(0x01)

/*! Macros to define the supported enable_drop enum values */

/*! Disable wrist wear drop detection
 * position */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6_ENABLE_DROP_DISABLE                       UINT8_C(0x00)

/*! Enable wrist wear drop detection
 * position */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6_ENABLE_DROP_ENABLE                        UINT8_C(0x01)

/*! Macros to define the supported enable_arm_stretch_pulldown enum values */

/*! Disable detection of stretch ad pull down use case
 * position */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6_ENABLE_ARM_STRETCH_PULLDOWN_DISABLE       UINT8_C(0x00)

/*! Enable detection of stretch ad pull down use case
 * position */
#define BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6_ENABLE_ARM_STRETCH_PULLDOWN_ENABLE        UINT8_C(0x01)

/*!Macros to define the supported en_vad_chnl values */
/*! Disable voice activity detection */
#define BMI423_VAD_VAD_1_EN_VAD_CHNL_DISABLE                                                   UINT8_C(0x00)

/*! Enable voice activity detection for channel x-only */
#define BMI423_VAD_VAD_1_EN_VAD_CHNL_X                                                         UINT8_C(0x01)

/*! Enable voice activity detection for channel y-only */
#define BMI423_VAD_VAD_1_EN_VAD_CHNL_Y                                                         UINT8_C(0x02)

/*! Enable voice activity detection for channel x and y-only */
#define BMI423_VAD_VAD_1_EN_VAD_CHNL_YX                                                        UINT8_C(0x03)

/*! Enable voice activity detection for channel z-only */
#define BMI423_VAD_VAD_1_EN_VAD_CHNL_Z                                                         UINT8_C(0x04)

/*! Enable voice activity detection for channel x and z-only */
#define BMI423_VAD_VAD_1_EN_VAD_CHNL_ZX                                                        UINT8_C(0x05)

/*! Enable voice activity detection for channel y and z-only */
#define BMI423_VAD_VAD_1_EN_VAD_CHNL_ZY                                                        UINT8_C(0x06)

/*! Enable voice activity detection for all channels */
#define BMI423_VAD_VAD_1_EN_VAD_CHNL_ZYX                                                       UINT8_C(0x07)

/*!Macros to define the supported cls_mode values */
/*! Sensitive mode of voice detection */
#define BMI423_VAD_VAD_1_CLS_MODE_SENSITIVE                                                    UINT8_C(0x00)

/*! Robust mode of voice detection */
#define BMI423_VAD_VAD_1_CLS_MODE_ROBUST                                                       UINT8_C(0x01)

/*!Macros to define the supported axis_1g values */
/*! Z-axis shows 1G */
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_AXIS_1G_Z_PLUS_1G                                   UINT8_C(0x00)

/*! Z-axis shows -1G */
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_AXIS_1G_Z_MINUS_1G                                  UINT8_C(0x01)

/*! Y-axis shows 1G */
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_AXIS_1G_Y_PLUS_1G                                   UINT8_C(0x02)

/*! Y-axis shows -1G */
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_AXIS_1G_Y_MINUS_1G                                  UINT8_C(0x03)

/*! X-axis shows 1G */
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_AXIS_1G_X_PLUS_1G                                   UINT8_C(0x04)

/*! X-axis shows -1G */
#define BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_AXIS_1G_X_MINUS_1G                                  UINT8_C(0x05)

/*!Macros to define the supported acc_sens_x_ok values */
/*! Self-test succeeded */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_X_OK_SUCCESS                               UINT8_C(0x01)

/*! Self-test failed */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_X_OK_FAIL                                  UINT8_C(0x00)

/*!Macros to define the supported acc_sens_y_ok values */
/*! Self-test succeeded */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_Y_OK_SUCCESS                               UINT8_C(0x01)

/*! Self-test failed */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_Y_OK_FAIL                                  UINT8_C(0x00)

/*!Macros to define the supported acc_sens_z_ok values */
/*! Self-test succeeded */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_Z_OK_SUCCESS                               UINT8_C(0x01)

/*! Self-test failed */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_Z_OK_FAIL                                  UINT8_C(0x00)

/*!Macros to define the supported gyr_sens_x_ok values */
/*! Self-test succeeded */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_X_OK_SUCCESS                               UINT8_C(0x01)

/*! Self-test failed */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_X_OK_FAIL                                  UINT8_C(0x00)

/*!Macros to define the supported gyr_sens_y_ok values */
/*! Self-test succeeded */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_Y_OK_SUCCESS                               UINT8_C(0x01)

/*! Self-test failed */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_Y_OK_FAIL                                  UINT8_C(0x00)

/*!Macros to define the supported gyr_sens_z_ok values */
/*! Self-test succeeded */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_Z_OK_SUCCESS                               UINT8_C(0x01)

/*! Self-test failed */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_Z_OK_FAIL                                  UINT8_C(0x00)

/*!Macros to define the supported gyr_drive_ok values */
/*! Self-test succeeded */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_DRIVE_OK_SUCCESS                                UINT8_C(0x01)

/*! Self-test failed */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_DRIVE_OK_FAIL                                   UINT8_C(0x00)

/*!Macros to define the supported acc_st_ok values */
/*! Self-test succeeded */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_ST_OK_SUCCESS                                   UINT8_C(0x01)

/*! Self-test failed */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_ST_OK_FAIL                                      UINT8_C(0x00)

/*!Macros to define the supported gyr_st_ok values */
/*! Self-test succeeded */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_ST_OK_SUCCESS                                   UINT8_C(0x01)

/*! Self-test failed */
#define BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_ST_OK_FAIL                                      UINT8_C(0x00)

/*!Macros to define the supported axis_ex values */
/*! x_new=x_old; y_new=y_old; z_new=z_old; */
#define BMI423_AXIS_MAP_AXIS_MAP_AXIS_EX_XYZ                                                   UINT8_C(0x00)

/*! x_new=y_old; y_new=x_old; z_new=z_old; */
#define BMI423_AXIS_MAP_AXIS_MAP_AXIS_EX_YXZ                                                   UINT8_C(0x01)

/*! x_new=x_old; y_new=z_old; z_new=y_old; */
#define BMI423_AXIS_MAP_AXIS_MAP_AXIS_EX_XZY                                                   UINT8_C(0x02)

/*! x_new=z_old; y_new=x_old; z_new=y_old; */
#define BMI423_AXIS_MAP_AXIS_MAP_AXIS_EX_ZXY                                                   UINT8_C(0x03)

/*! x_new=y_old; y_new=z_old; z_new=x_old; */
#define BMI423_AXIS_MAP_AXIS_MAP_AXIS_EX_YZX                                                   UINT8_C(0x04)

/*! x_new=z_old; y_new=y_old; z_new=x_old; */
#define BMI423_AXIS_MAP_AXIS_MAP_AXIS_EX_ZYX                                                   UINT8_C(0x05)

/*! same as 0 */
#define BMI423_AXIS_MAP_AXIS_MAP_AXIS_EX_XYZ6                                                  UINT8_C(0x06)

/*! same as 0 */
#define BMI423_AXIS_MAP_AXIS_MAP_AXIS_EX_XYZ7                                                  UINT8_C(0x07)

/*!Macros to define the supported invert_x values */
/*! Clear this bit to not invert the sign of the x axis */
#define BMI423_AXIS_MAP_AXIS_MAP_INVERT_X_NOT_INVERT                                           UINT8_C(0x00)

/*! Set this bit to invert the sign of the x axis */
#define BMI423_AXIS_MAP_AXIS_MAP_INVERT_X_INVERT                                               UINT8_C(0x01)

/*!Macros to define the supported invert_y values */
/*! Clear this bit to not invert the sign of the y axis */
#define BMI423_AXIS_MAP_AXIS_MAP_INVERT_Y_NOT_INVERT                                           UINT8_C(0x00)

/*! Set this bit to invert the sign of the y axis */
#define BMI423_AXIS_MAP_AXIS_MAP_INVERT_Y_INVERT                                               UINT8_C(0x01)

/*!Macros to define the supported invert_z values */
/*! Clear this bit to not invert the sign of the z axis */
#define BMI423_AXIS_MAP_AXIS_MAP_INVERT_Z_NOT_INVERT                                           UINT8_C(0x00)

/*! Set this bit to invert the sign of the z axis */
#define BMI423_AXIS_MAP_AXIS_MAP_INVERT_Z_INVERT                                               UINT8_C(0x01)

/*! Macros to define Interrupt configuration */
#define BMI423_INTERRUPT_CONFIG_1                                                              UINT8_C(0)
#define BMI423_INTERRUPT_CONFIG_2                                                              UINT8_C(1)
#define BMI423_ACCEL_CONFIG_1                                                                  UINT8_C(0)
#define BMI423_ACCEL_CONFIG_2                                                                  UINT8_C(1)
#define BMI423_ACCEL_CONFIG_LEGACY_1                                                           UINT8_C(0)
#define BMI423_ACCEL_CONFIG_LEGACY_2                                                           UINT8_C(1)
#define BMI423_RATE_CONFIG_1                                                                   UINT8_C(0)
#define BMI423_RATE_CONFIG_2                                                                   UINT8_C(1)
#define BMI423_RATE_CONFIG_LEGACY_1                                                            UINT8_C(0)
#define BMI423_RATE_CONFIG_LEGACY_2                                                            UINT8_C(1)

#define  BMI423_DMA_OFFSET_X_ADDR                                                              UINT16_C(0x390)
#define  BMI423_DMA_OFFSET_Y_ADDR                                                              UINT16_C(0x392)
#define  BMI423_DMA_OFFSET_Z_ADDR                                                              UINT16_C(0x394)
#define  BMI423_DMA_UNCERTAINTY_ADDR                                                           UINT16_C(0x396)

/******************************************************************************/
/**************** Macros for DMA page base address definitions ****************/
/******************************************************************************/
/*! Configuration parameters common across all features */
#define BMI423_BASE_GENERAL_SETTINGS                                                           UINT8_C(0x02)

/*! Configure the operating sample rate for algorithms */
#define BMI423_BASE_FEATURE_ODR                                                                UINT8_C(0x03)

/*! Configurations for detection of generic
 * interrupt */
#define BMI423_BASE_GEN_INT_ANYMO                                                              UINT8_C(0x07)

/*! Configurations for detection of generic
 * interrupt */
#define BMI423_BASE_GEN_INT_NOMO                                                               UINT8_C(0x0E)

/*! Configurations for detection of generic
 * interrupt */
#define BMI423_BASE_GEN_INT_LOWG                                                               UINT8_C(0x15)

/*! Configurations for detection of generic
 * interrupt */
#define BMI423_BASE_GEN_INT_HIGHG                                                              UINT8_C(0x1C)

/*! Configurations for tap detection */
#define BMI423_BASE_TAP_DETECTOR                                                               UINT8_C(0x23)

/*! Configuration for step detector and counting */
#define BMI423_BASE_STEP_COUNTER                                                               UINT8_C(0x26)

/*! Configuration for detection of significant
 * motion */
#define BMI423_BASE_SIGNIFICANT_MOTION                                                         UINT8_C(0x38)

/*! Configuration for wristgesture detection */
#define BMI423_BASE_WRIST_GESTURE_DETECTOR                                                     UINT8_C(0x3B)

/*! Configuration for detection of wrist wear wakeup and drop gestures */
#define BMI423_BASE_WRIST_WEAR_WAKEUP                                                          UINT8_C(0x45)

/*! Configurations for voice activity detection */
#define BMI423_BASE_VAD                                                                        UINT8_C(0x4F)

/*! Accelerometer self-test configuration registers */
#define BMI423_BASE_ACC_ST                                                                     UINT8_C(0x78)

/*! Accelerometer offset error estimation configuration */
#define BMI423_BASE_ACC_OFFS_EST                                                               UINT8_C(0x7D)

/*! Gyroscope self-test configuration registers */
#define BMI423_BASE_GYR_ST                                                                     UINT8_C(0x7E)

/*! Gyroscope offset error estimation configuration registers */
#define BMI423_BASE_GYR_OFFS_EST                                                               UINT8_C(0x81)

/*! Self-test (accelerometer and gyroscope) result registers */
#define BMI423_BASE_GYR_ACC_ST_RESULT                                                          UINT8_C(0x8F)

/*! Accelerometer offset error estimation results */
#define BMI423_BASE_ACC_OFFS_RESULT                                                            UINT8_C(0x90)

/*! Gyroscope offset error estimation results */
#define BMI423_BASE_GYR_OFFS_RESULT                                                            UINT8_C(0x96)

/*! Describes axis map settings */
#define BMI423_BASE_AXIS_MAP                                                                   UINT8_C(0x9D)

/*!Do not change this value. This is the max FIFO buffer size. */
#define BMI423_FIFO_BUFFER_SIZE_MAX                                                            UINT16_C(4096)

/*! Minimum FIFO buffer size */
#define BMI423_FIFO_BUFFER_SIZE_MIN                                                            UINT16_C(1)

/*! Shift value for DMA command in MCU control register */
#define BMI423_USR_MCU_DMA_CTRL_DMA_CMD_SHIFT                                                  UINT8_C(14)

#ifdef __cplusplus
}
#endif /*!End of CPP guard */

#endif /*_BMI423_DEFS_H */
