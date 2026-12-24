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
* @file       bmi423_sig.h
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
*
*/

#ifndef _BMI423_SIG_H
#define _BMI423_SIG_H

/*! CPP guard */
#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#include "bmi423_common.h"

/******************************************************************************/
/********************** Function prototype declarations ***********************/
/******************************************************************************/

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_fatal_error bmi423_sig_get_fatal_error
 * \code
 * int8_t bmi423_sig_get_fatal_error(uint8_t *fatal_error, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the fatal Error, chip is not in operational state (Boot-, power-system). This flag will be reset only by power-on-reset
 *          or softreset.
 *
 * @param[out] fatal_error : Fatal Error, chip is not in operational state (Boot-, power-system). This flag will be reset only by
 *          power-on-reset or softreset.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_fatal_error(uint8_t *fatal_error, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_config_error bmi423_sig_get_accel_config_error
 * \code
 * int8_t bmi423_sig_get_accel_config_error(uint8_t *accel_config_error, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the unsupported accelerometer configuration set by user. This flag will be reset when configuration has been corrected.
 *
 * @param[out] accel_config_error : Unsupported accelerometer configuration set by user. This flag will be reset when configuration
 *          has been corrected.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_config_error(uint8_t *accel_config_error, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_config_error bmi423_sig_get_rate_config_error
 * \code
 * int8_t bmi423_sig_get_rate_config_error(uint8_t *rate_config_error, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the unsupported rate configuration set by user. This flag will be reset when configuration has been corrected.
 *
 * @param[out] rate_config_error : Unsupported rate configuration set by user. This flag will be reset when configuration has been
 *          corrected.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_config_error(uint8_t *rate_config_error, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_interrupt_mode_1 bmi423_sig_get_interrupt_mode_1
 * \code
 * int8_t bmi423_sig_get_interrupt_mode_1(uint8_t *interrupt_mode_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt output mode
 *
 * @param[out] interrupt_mode_1 : Interrupt output mode
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_interrupt_mode_1(uint8_t *interrupt_mode_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_interrupt_mode_1 bmi423_sig_set_interrupt_mode_1
 * \code
 * int8_t bmi423_sig_set_interrupt_mode_1(const uint8_t interrupt_mode_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt output mode
 *
 * @param[out] interrupt_mode_1 : Interrupt output mode
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_interrupt_mode_1(const uint8_t interrupt_mode_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_interrupt_mode_2 bmi423_sig_get_interrupt_mode_2
 * \code
 * int8_t bmi423_sig_get_interrupt_mode_2(uint8_t *interrupt_mode_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt output mode
 *
 * @param[out] interrupt_mode_2 : Interrupt output mode
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_interrupt_mode_2(uint8_t *interrupt_mode_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_interrupt_mode_2 bmi423_sig_set_interrupt_mode_2
 * \code
 * int8_t bmi423_sig_set_interrupt_mode_2(const uint8_t interrupt_mode_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt output mode
 *
 * @param[out] interrupt_mode_2 : Interrupt output mode
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_interrupt_mode_2(const uint8_t interrupt_mode_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_interrupt_level_1 bmi423_sig_get_interrupt_level_1
 * \code
 * int8_t bmi423_sig_get_interrupt_level_1(uint8_t *interrupt_level_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt output level
 *
 * @param[out] interrupt_level_1 : Interrupt output level
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_interrupt_level_1(uint8_t *interrupt_level_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_interrupt_level_1 bmi423_sig_set_interrupt_level_1
 * \code
 * int8_t bmi423_sig_set_interrupt_level_1(const uint8_t interrupt_level_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt output level
 *
 * @param[out] interrupt_level_1 : Interrupt output level
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_interrupt_level_1(const uint8_t interrupt_level_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_interrupt_level_2 bmi423_sig_get_interrupt_level_2
 * \code
 * int8_t bmi423_sig_get_interrupt_level_2(uint8_t *interrupt_level_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt output level
 *
 * @param[out] interrupt_level_2 : Interrupt output level
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_interrupt_level_2(uint8_t *interrupt_level_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_interrupt_level_2 bmi423_sig_set_interrupt_level_2
 * \code
 * int8_t bmi423_sig_set_interrupt_level_2(const uint8_t interrupt_level_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt output level
 *
 * @param[out] interrupt_level_2 : Interrupt output level
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_interrupt_level_2(const uint8_t interrupt_level_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_interrupt_out_drive_1 bmi423_sig_get_interrupt_out_drive_1
 * \code
 * int8_t bmi423_sig_get_interrupt_out_drive_1(uint8_t *interrupt_out_drive_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt output drive
 *
 * @param[out] interrupt_out_drive_1 : Interrupt output drive
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_interrupt_out_drive_1(uint8_t *interrupt_out_drive_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_interrupt_out_drive_1 bmi423_sig_set_interrupt_out_drive_1
 * \code
 * int8_t bmi423_sig_set_interrupt_out_drive_1(const uint8_t interrupt_out_drive_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt output drive
 *
 * @param[out] interrupt_out_drive_1 : Interrupt output drive
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_interrupt_out_drive_1(const uint8_t interrupt_out_drive_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_interrupt_out_drive_2 bmi423_sig_get_interrupt_out_drive_2
 * \code
 * int8_t bmi423_sig_get_interrupt_out_drive_2(uint8_t *interrupt_out_drive_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt output drive
 *
 * @param[out] interrupt_out_drive_2 : Interrupt output drive
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_interrupt_out_drive_2(uint8_t *interrupt_out_drive_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_interrupt_out_drive_2 bmi423_sig_set_interrupt_out_drive_2
 * \code
 * int8_t bmi423_sig_set_interrupt_out_drive_2(const uint8_t interrupt_out_drive_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt output drive
 *
 * @param[out] interrupt_out_drive_2 : Interrupt output drive
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_interrupt_out_drive_2(const uint8_t interrupt_out_drive_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_interrupt_output_en_1 bmi423_sig_get_interrupt_output_en_1
 * \code
 * int8_t bmi423_sig_get_interrupt_output_en_1(uint8_t *interrupt_output_en_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt output enable
 *
 * @param[out] interrupt_output_en_1 : Interrupt output enable
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_interrupt_output_en_1(uint8_t *interrupt_output_en_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_interrupt_output_en_1 bmi423_sig_set_interrupt_output_en_1
 * \code
 * int8_t bmi423_sig_set_interrupt_output_en_1(const uint8_t interrupt_output_en_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt output enable
 *
 * @param[out] interrupt_output_en_1 : Interrupt output enable
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_interrupt_output_en_1(const uint8_t interrupt_output_en_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_interrupt_output_en_2 bmi423_sig_get_interrupt_output_en_2
 * \code
 * int8_t bmi423_sig_get_interrupt_output_en_2(uint8_t *interrupt_output_en_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt output enable
 *
 * @param[out] interrupt_output_en_2 : Interrupt output enable
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_interrupt_output_en_2(uint8_t *interrupt_output_en_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_interrupt_output_en_2 bmi423_sig_set_interrupt_output_en_2
 * \code
 * int8_t bmi423_sig_set_interrupt_output_en_2(const uint8_t interrupt_output_en_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt output enable
 *
 * @param[out] interrupt_output_en_2 : Interrupt output enable
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_interrupt_output_en_2(const uint8_t interrupt_output_en_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_filter_order bmi423_sig_get_accel_filter_order
 * \code
 * int8_t bmi423_sig_get_accel_filter_order(uint8_t *accel_filter_order, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer IIR filter order
 *
 * @param[out] accel_filter_order : Accelerometer IIR filter order
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_filter_order(uint8_t *accel_filter_order, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_filter_order bmi423_sig_set_accel_filter_order
 * \code
 * int8_t bmi423_sig_set_accel_filter_order(const uint8_t accel_filter_order, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer IIR filter order
 *
 * @param[out] accel_filter_order : Accelerometer IIR filter order
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_filter_order(const uint8_t accel_filter_order, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_saturation_ctrl bmi423_sig_get_accel_saturation_ctrl
 * \code
 * int8_t bmi423_sig_get_accel_saturation_ctrl(uint8_t *accel_saturation_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the set accelerometer saturation
 *
 * @param[out] accel_saturation_ctrl : Set accelerometer saturation
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_saturation_ctrl(uint8_t *accel_saturation_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_saturation_ctrl bmi423_sig_set_accel_saturation_ctrl
 * \code
 * int8_t bmi423_sig_set_accel_saturation_ctrl(const uint8_t accel_saturation_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the set accelerometer saturation
 *
 * @param[out] accel_saturation_ctrl : Set accelerometer saturation
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_saturation_ctrl(const uint8_t accel_saturation_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_filter_order_alternate bmi423_sig_get_accel_filter_order_alternate
 * \code
 * int8_t bmi423_sig_get_accel_filter_order_alternate(uint8_t *accel_filter_order_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the alternate accelerometer IIR filter order
 *
 * @param[out] accel_filter_order_alternate : Alternate accelerometer IIR filter order
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_filter_order_alternate(uint8_t *accel_filter_order_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_filter_order_alternate bmi423_sig_set_accel_filter_order_alternate
 * \code
 * int8_t bmi423_sig_set_accel_filter_order_alternate(const uint8_t accel_filter_order_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the alternate accelerometer IIR filter order
 *
 * @param[out] accel_filter_order_alternate : Alternate accelerometer IIR filter order
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_filter_order_alternate(const uint8_t accel_filter_order_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_output_data_rate_user bmi423_sig_get_accel_output_data_rate_user
 * \code
 * int8_t bmi423_sig_get_accel_output_data_rate_user(uint8_t *accel_output_data_rate_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the output data rate of the accelerometer
 *
 * @param[out] accel_output_data_rate_user : Output data rate of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_output_data_rate_user(uint8_t *accel_output_data_rate_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_output_data_rate_user bmi423_sig_set_accel_output_data_rate_user
 * \code
 * int8_t bmi423_sig_set_accel_output_data_rate_user(const uint8_t accel_output_data_rate_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the output data rate of the accelerometer
 *
 * @param[out] accel_output_data_rate_user : Output data rate of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_output_data_rate_user(const uint8_t accel_output_data_rate_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_range_user bmi423_sig_get_accel_range_user
 * \code
 * int8_t bmi423_sig_get_accel_range_user(uint8_t *accel_range_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the range of the accelerometer (non-legacy mode)
 *
 * @param[out] accel_range_user : Range of the accelerometer (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_range_user(uint8_t *accel_range_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_range_user bmi423_sig_set_accel_range_user
 * \code
 * int8_t bmi423_sig_set_accel_range_user(const uint8_t accel_range_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the range of the accelerometer (non-legacy mode)
 *
 * @param[out] accel_range_user : Range of the accelerometer (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_range_user(const uint8_t accel_range_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_range_legacy_user bmi423_sig_get_accel_range_legacy_user
 * \code
 * int8_t bmi423_sig_get_accel_range_legacy_user(uint8_t *accel_range_legacy_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the range of the accelerometer (legacy mode)
 *
 * @param[out] accel_range_legacy_user : Range of the accelerometer (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_range_legacy_user(uint8_t *accel_range_legacy_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_range_legacy_user bmi423_sig_set_accel_range_legacy_user
 * \code
 * int8_t bmi423_sig_set_accel_range_legacy_user(const uint8_t accel_range_legacy_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the range of the accelerometer (legacy mode)
 *
 * @param[out] accel_range_legacy_user : Range of the accelerometer (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_range_legacy_user(const uint8_t accel_range_legacy_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_bandwidth_user bmi423_sig_get_accel_bandwidth_user
 * \code
 * int8_t bmi423_sig_get_accel_bandwidth_user(uint8_t *accel_bandwidth_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the bandwidth of the accelerometer
 *
 * @param[out] accel_bandwidth_user : Bandwidth of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_bandwidth_user(uint8_t *accel_bandwidth_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_bandwidth_user bmi423_sig_set_accel_bandwidth_user
 * \code
 * int8_t bmi423_sig_set_accel_bandwidth_user(const uint8_t accel_bandwidth_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the bandwidth of the accelerometer
 *
 * @param[out] accel_bandwidth_user : Bandwidth of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_bandwidth_user(const uint8_t accel_bandwidth_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_sample_average_number_user bmi423_sig_get_accel_sample_average_number_user
 * \code
 * int8_t bmi423_sig_get_accel_sample_average_number_user(uint8_t *accel_sample_average_number_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the number of samples to be averaged
 *
 * @param[out] accel_sample_average_number_user : Number of samples to be averaged
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_sample_average_number_user(uint8_t *accel_sample_average_number_user,
                                                       struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_sample_average_number_user bmi423_sig_set_accel_sample_average_number_user
 * \code
 * int8_t bmi423_sig_set_accel_sample_average_number_user(const uint8_t accel_sample_average_number_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the number of samples to be averaged
 *
 * @param[out] accel_sample_average_number_user : Number of samples to be averaged
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_sample_average_number_user(const uint8_t accel_sample_average_number_user,
                                                       struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_mode_user bmi423_sig_get_accel_mode_user
 * \code
 * int8_t bmi423_sig_get_accel_mode_user(uint8_t *accel_mode_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the mode of the accelerometer
 *
 * @param[out] accel_mode_user : Mode of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_mode_user(uint8_t *accel_mode_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_mode_user bmi423_sig_set_accel_mode_user
 * \code
 * int8_t bmi423_sig_set_accel_mode_user(const uint8_t accel_mode_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the mode of the accelerometer
 *
 * @param[out] accel_mode_user : Mode of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_mode_user(const uint8_t accel_mode_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_output_data_rate_alternate bmi423_sig_get_accel_output_data_rate_alternate
 * \code
 * int8_t bmi423_sig_get_accel_output_data_rate_alternate(uint8_t *accel_output_data_rate_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the output data rate of the accelerometer
 *
 * @param[out] accel_output_data_rate_alternate : Output data rate of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_output_data_rate_alternate(uint8_t *accel_output_data_rate_alternate,
                                                       struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_output_data_rate_alternate bmi423_sig_set_accel_output_data_rate_alternate
 * \code
 * int8_t bmi423_sig_set_accel_output_data_rate_alternate(const uint8_t accel_output_data_rate_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the output data rate of the accelerometer
 *
 * @param[out] accel_output_data_rate_alternate : Output data rate of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_output_data_rate_alternate(const uint8_t accel_output_data_rate_alternate,
                                                       struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_range_alternate bmi423_sig_get_accel_range_alternate
 * \code
 * int8_t bmi423_sig_get_accel_range_alternate(uint8_t *accel_range_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the range of the accelerometer
 *
 * @param[out] accel_range_alternate : Range of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_range_alternate(uint8_t *accel_range_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_range_alternate bmi423_sig_set_accel_range_alternate
 * \code
 * int8_t bmi423_sig_set_accel_range_alternate(const uint8_t accel_range_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the range of the accelerometer
 *
 * @param[out] accel_range_alternate : Range of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_range_alternate(const uint8_t accel_range_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_range_legacy_alternate bmi423_sig_get_accel_range_legacy_alternate
 * \code
 * int8_t bmi423_sig_get_accel_range_legacy_alternate(uint8_t *accel_range_legacy_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the range of the accelerometer (legacy mode)
 *
 * @param[out] accel_range_legacy_alternate : Range of the accelerometer (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_range_legacy_alternate(uint8_t *accel_range_legacy_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_range_legacy_alternate bmi423_sig_set_accel_range_legacy_alternate
 * \code
 * int8_t bmi423_sig_set_accel_range_legacy_alternate(const uint8_t accel_range_legacy_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the range of the accelerometer (legacy mode)
 *
 * @param[out] accel_range_legacy_alternate : Range of the accelerometer (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_range_legacy_alternate(const uint8_t accel_range_legacy_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_bandwidth_alternate bmi423_sig_get_accel_bandwidth_alternate
 * \code
 * int8_t bmi423_sig_get_accel_bandwidth_alternate(uint8_t *accel_bandwidth_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the bandwidth of the accelerometer
 *
 * @param[out] accel_bandwidth_alternate : Bandwidth of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_bandwidth_alternate(uint8_t *accel_bandwidth_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_bandwidth_alternate bmi423_sig_set_accel_bandwidth_alternate
 * \code
 * int8_t bmi423_sig_set_accel_bandwidth_alternate(const uint8_t accel_bandwidth_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the bandwidth of the accelerometer
 *
 * @param[out] accel_bandwidth_alternate : Bandwidth of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_bandwidth_alternate(const uint8_t accel_bandwidth_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_sample_average_number_alternate bmi423_sig_get_accel_sample_average_number_alternate
 * \code
 * int8_t bmi423_sig_get_accel_sample_average_number_alternate(uint8_t *accel_sample_average_number_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the number of samples to be averaged
 *
 * @param[out] accel_sample_average_number_alternate : Number of samples to be averaged
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_sample_average_number_alternate(uint8_t *accel_sample_average_number_alternate,
                                                            struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_sample_average_number_alternate bmi423_sig_set_accel_sample_average_number_alternate
 * \code
 * int8_t bmi423_sig_set_accel_sample_average_number_alternate(const uint8_t accel_sample_average_number_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the number of samples to be averaged
 *
 * @param[out] accel_sample_average_number_alternate : Number of samples to be averaged
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_sample_average_number_alternate(const uint8_t accel_sample_average_number_alternate,
                                                            struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_mode_alternate bmi423_sig_get_accel_mode_alternate
 * \code
 * int8_t bmi423_sig_get_accel_mode_alternate(uint8_t *accel_mode_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the mode of the accelerometer
 *
 * @param[out] accel_mode_alternate : Mode of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_mode_alternate(uint8_t *accel_mode_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_mode_alternate bmi423_sig_set_accel_mode_alternate
 * \code
 * int8_t bmi423_sig_set_accel_mode_alternate(const uint8_t accel_mode_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the mode of the accelerometer
 *
 * @param[out] accel_mode_alternate : Mode of the accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_mode_alternate(const uint8_t accel_mode_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_x bmi423_sig_get_accel_data_x
 * \code
 * int8_t bmi423_sig_get_accel_data_x(int32_t *accel_data_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in the x-axis
 *
 * @param[out] accel_data_x : Acceleration in the x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_data_x(int32_t *accel_data_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_y bmi423_sig_get_accel_data_y
 * \code
 * int8_t bmi423_sig_get_accel_data_y(int32_t *accel_data_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in the y-axis
 *
 * @param[out] accel_data_y : Acceleration in the y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_data_y(int32_t *accel_data_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_z bmi423_sig_get_accel_data_z
 * \code
 * int8_t bmi423_sig_get_accel_data_z(int32_t *accel_data_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in the z-axis
 *
 * @param[out] accel_data_z : Acceleration in the z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_data_z(int32_t *accel_data_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_x bmi423_sig_get_accel_data_x
 * \code
 * int8_t bmi423_sig_get_accel_data_x(int32_t *accel_data_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in the x-axis
 *
 * @param[out] accel_data_x : Acceleration in the x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_data_sat_flag_en_x(int32_t *accel_data_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_y bmi423_sig_get_accel_data_y
 * \code
 * int8_t bmi423_sig_get_accel_data_y(int32_t *accel_data_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in the y-axis
 *
 * @param[out] accel_data_y : Acceleration in the y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_data_sat_flag_en_y(int32_t *accel_data_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_z bmi423_sig_get_accel_data_z
 * \code
 * int8_t bmi423_sig_get_accel_data_z(int32_t *accel_data_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in the z-axis
 *
 * @param[out] accel_data_z : Acceleration in the z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_data_sat_flag_en_z(int32_t *accel_data_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_x bmi423_sig_get_accel_sat_flag_data_sat_flag_en_x
 * \code
 * int8_t bmi423_sig_get_accel_sat_flag_data_sat_flag_en_x(uint8_t *sat_flag_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the saturation flag in the x-axis
 *
 * @param[out] sat_flag_x : Saturation flag in the x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_sat_flag_data_sat_flag_en_x(uint8_t *sat_flag_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_flag_data_sat_flag_en_y bmi423_sig_get_accel_sat_flag_data_sat_flag_en_y
 * \code
 * int8_t bmi423_sig_get_accel_sat_flag_data_sat_flag_en_y(uint8_t *sat_flag_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the saturation flag in the y-axis
 *
 * @param[out] sat_flag_y : Saturation flag in the y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_sat_flag_data_sat_flag_en_y(uint8_t *sat_flag_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_z bmi423_sig_get_accel_sat_flag_data_sat_flag_en_z
 * \code
 * int8_t bmi423_sig_get_accel_sat_flag_data_sat_flag_en_z(uint8_t *sat_flag_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the saturation flag in the z-axis
 *
 * @param[out] sat_flag_z : Saturation flag in the z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_sat_flag_data_sat_flag_en_z(uint8_t *sat_flag_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_compact_x bmi423_sig_get_accel_data_compact_x
 * \code
 * int8_t bmi423_sig_get_accel_data_compact_x(int32_t *accel_data_compact_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in the x-axis
 *
 * @param[out] accel_data_compact_x : Acceleration in the x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_data_compact_x(int32_t *accel_data_compact_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_compact_y bmi423_sig_get_accel_data_compact_y
 * \code
 * int8_t bmi423_sig_get_accel_data_compact_y(int32_t *accel_data_compact_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in the y-axis
 *
 * @param[out] accel_data_compact_y : Acceleration in the y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_data_compact_y(int32_t *accel_data_compact_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_compact_z bmi423_sig_get_accel_data_compact_z
 * \code
 * int8_t bmi423_sig_get_accel_data_compact_z(int32_t *accel_data_compact_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration in the z-axis
 *
 * @param[out] accel_data_compact_z : Acceleration in the z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_data_compact_z(int32_t *accel_data_compact_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_legacy_x bmi423_sig_get_accel_data_legacy_x
 * \code
 * int8_t bmi423_sig_get_accel_data_legacy_x(int16_t *accel_data_legacy_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the legacy acceleration in the x-axis
 *
 * @param[out] accel_data_legacy_x : Legacy acceleration in the x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_data_legacy_x(int16_t *accel_data_legacy_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_legacy_y bmi423_sig_get_accel_data_legacy_y
 * \code
 * int8_t bmi423_sig_get_accel_data_legacy_y(int16_t *accel_data_legacy_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the legacy acceleration in the y-axis
 *
 * @param[out] accel_data_legacy_y : Legacy acceleration in the y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_data_legacy_y(int16_t *accel_data_legacy_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_data_legacy_z bmi423_sig_get_accel_data_legacy_z
 * \code
 * int8_t bmi423_sig_get_accel_data_legacy_z(int16_t *accel_data_legacy_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the legacy acceleration in the z-axis
 *
 * @param[out] accel_data_legacy_z : Legacy acceleration in the z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_data_legacy_z(int16_t *accel_data_legacy_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_offset_x_32g bmi423_sig_get_accel_offset_x_32g
 * \code
 * int8_t bmi423_sig_get_accel_offset_x_32g(int8_t *accel_offset_x_32g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset parameter in the x-axis for ±32 g range
 *
 * @param[out] accel_offset_x_32g : Accelerometer offset parameter in the x-axis for ±32 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_offset_x_32g(int8_t *accel_offset_x_32g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_offset_x_32g bmi423_sig_set_accel_offset_x_32g
 * \code
 * int8_t bmi423_sig_set_accel_offset_x_32g(const int8_t accel_offset_x_32g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset parameter in the x-axis for ±32 g range
 *
 * @param[out] accel_offset_x_32g : Accelerometer offset parameter in the x-axis for ±32 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_offset_x_32g(const int8_t accel_offset_x_32g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_offset_y_32g bmi423_sig_get_accel_offset_y_32g
 * \code
 * int8_t bmi423_sig_get_accel_offset_y_32g(int8_t *accel_offset_y_32g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset parameter in the y-axis for ±32 g range
 *
 * @param[out] accel_offset_y_32g : Accelerometer offset parameter in the y-axis for ±32 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_offset_y_32g(int8_t *accel_offset_y_32g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_offset_y_32g bmi423_sig_set_accel_offset_y_32g
 * \code
 * int8_t bmi423_sig_set_accel_offset_y_32g(const int8_t accel_offset_y_32g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset parameter in the y-axis for ±32 g range
 *
 * @param[out] accel_offset_y_32g : Accelerometer offset parameter in the y-axis for ±32 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_offset_y_32g(const int8_t accel_offset_y_32g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_offset_z_32g bmi423_sig_get_accel_offset_z_32g
 * \code
 * int8_t bmi423_sig_get_accel_offset_z_32g(int8_t *accel_offset_z_32g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset parameter in the z-axis for ±32 g range
 *
 * @param[out] accel_offset_z_32g : Accelerometer offset parameter in the z-axis for ±32 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_offset_z_32g(int8_t *accel_offset_z_32g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_offset_z_32g bmi423_sig_set_accel_offset_z_32g
 * \code
 * int8_t bmi423_sig_set_accel_offset_z_32g(const int8_t accel_offset_z_32g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset parameter in the z-axis for ±32 g range
 *
 * @param[out] accel_offset_z_32g : Accelerometer offset parameter in the z-axis for ±32 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_offset_z_32g(const int8_t accel_offset_z_32g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_offset_x_8g bmi423_sig_get_accel_offset_x_8g
 * \code
 * int8_t bmi423_sig_get_accel_offset_x_8g(int8_t *accel_offset_x_8g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset parameter in the x-axis for ±8 g range
 *
 * @param[out] accel_offset_x_8g : Accelerometer offset parameter in the x-axis for ±8 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_offset_x_8g(int8_t *accel_offset_x_8g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_offset_x_8g bmi423_sig_set_accel_offset_x_8g
 * \code
 * int8_t bmi423_sig_set_accel_offset_x_8g(const int8_t accel_offset_x_8g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset parameter in the x-axis for ±8 g range
 *
 * @param[out] accel_offset_x_8g : Accelerometer offset parameter in the x-axis for ±8 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_offset_x_8g(const int8_t accel_offset_x_8g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_offset_y_8g bmi423_sig_get_accel_offset_y_8g
 * \code
 * int8_t bmi423_sig_get_accel_offset_y_8g(int8_t *accel_offset_y_8g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset parameter in the y-axis for ±8 g range
 *
 * @param[out] accel_offset_y_8g : Accelerometer offset parameter in the y-axis for ±8 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_offset_y_8g(int8_t *accel_offset_y_8g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_offset_y_8g bmi423_sig_set_accel_offset_y_8g
 * \code
 * int8_t bmi423_sig_set_accel_offset_y_8g(const int8_t accel_offset_y_8g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset parameter in the y-axis for ±8 g range
 *
 * @param[out] accel_offset_y_8g : Accelerometer offset parameter in the y-axis for ±8 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_offset_y_8g(const int8_t accel_offset_y_8g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_offset_z_8g bmi423_sig_get_accel_offset_z_8g
 * \code
 * int8_t bmi423_sig_get_accel_offset_z_8g(int8_t *accel_offset_z_8g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset parameter in the z-axis for ±8 g range
 *
 * @param[out] accel_offset_z_8g : Accelerometer offset parameter in the z-axis for ±8 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_offset_z_8g(int8_t *accel_offset_z_8g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_offset_z_8g bmi423_sig_set_accel_offset_z_8g
 * \code
 * int8_t bmi423_sig_set_accel_offset_z_8g(const int8_t accel_offset_z_8g, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset parameter in the z-axis for ±8 g range
 *
 * @param[out] accel_offset_z_8g : Accelerometer offset parameter in the z-axis for ±8 g range
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_offset_z_8g(const int8_t accel_offset_z_8g, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_gain_correction_s0_x bmi423_sig_get_accel_gain_correction_s0_x
 * \code
 * int8_t bmi423_sig_get_accel_gain_correction_s0_x(int8_t *accel_gain_correction_s0_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the temperature independent gain correction in x-axis for accelerometer
 *
 * @param[out] accel_gain_correction_s0_x : Temperature independent gain correction in x-axis for accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_gain_correction_s0_x(int8_t *accel_gain_correction_s0_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_gain_correction_s0_x bmi423_sig_set_accel_gain_correction_s0_x
 * \code
 * int8_t bmi423_sig_set_accel_gain_correction_s0_x(const int8_t accel_gain_correction_s0_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the temperature independent gain correction in x-axis for accelerometer
 *
 * @param[out] accel_gain_correction_s0_x : Temperature independent gain correction in x-axis for accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_gain_correction_s0_x(const int8_t accel_gain_correction_s0_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_gain_correction_s0_y bmi423_sig_get_accel_gain_correction_s0_y
 * \code
 * int8_t bmi423_sig_get_accel_gain_correction_s0_y(int8_t *accel_gain_correction_s0_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the temperature independent gain correction in y-axis for accelerometer
 *
 * @param[out] accel_gain_correction_s0_y : Temperature independent gain correction in y-axis for accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_gain_correction_s0_y(int8_t *accel_gain_correction_s0_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_gain_correction_s0_y bmi423_sig_set_accel_gain_correction_s0_y
 * \code
 * int8_t bmi423_sig_set_accel_gain_correction_s0_y(const int8_t accel_gain_correction_s0_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the temperature independent gain correction in y-axis for accelerometer
 *
 * @param[out] accel_gain_correction_s0_y : Temperature independent gain correction in y-axis for accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_gain_correction_s0_y(const int8_t accel_gain_correction_s0_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_gain_correction_s0_z bmi423_sig_get_accel_gain_correction_s0_z
 * \code
 * int8_t bmi423_sig_get_accel_gain_correction_s0_z(int8_t *accel_gain_correction_s0_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the temperature independent gain correction in z-axis for accelerometer
 *
 * @param[out] accel_gain_correction_s0_z : Temperature independent gain correction in z-axis for accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_gain_correction_s0_z(int8_t *accel_gain_correction_s0_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_gain_correction_s0_z bmi423_sig_set_accel_gain_correction_s0_z
 * \code
 * int8_t bmi423_sig_set_accel_gain_correction_s0_z(const int8_t accel_gain_correction_s0_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the temperature independent gain correction in z-axis for accelerometer
 *
 * @param[out] accel_gain_correction_s0_z : Temperature independent gain correction in z-axis for accelerometer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_gain_correction_s0_z(const int8_t accel_gain_correction_s0_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_filter_order bmi423_sig_get_rate_filter_order
 * \code
 * int8_t bmi423_sig_get_rate_filter_order(uint8_t *rate_filter_order, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate IIR filter order
 *
 * @param[out] rate_filter_order : Rate IIR filter order
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_filter_order(uint8_t *rate_filter_order, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_filter_order bmi423_sig_set_rate_filter_order
 * \code
 * int8_t bmi423_sig_set_rate_filter_order(const uint8_t rate_filter_order, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the rate IIR filter order
 *
 * @param[out] rate_filter_order : Rate IIR filter order
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_filter_order(const uint8_t rate_filter_order, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_saturation_ctrl bmi423_sig_get_rate_saturation_ctrl
 * \code
 * int8_t bmi423_sig_get_rate_saturation_ctrl(uint8_t *rate_saturation_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the set rate saturation
 *
 * @param[out] rate_saturation_ctrl : Set rate saturation
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_saturation_ctrl(uint8_t *rate_saturation_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_saturation_ctrl bmi423_sig_set_rate_saturation_ctrl
 * \code
 * int8_t bmi423_sig_set_rate_saturation_ctrl(const uint8_t rate_saturation_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the set rate saturation
 *
 * @param[out] rate_saturation_ctrl : Set rate saturation
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_saturation_ctrl(const uint8_t rate_saturation_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_filter_order_alternate bmi423_sig_get_rate_filter_order_alternate
 * \code
 * int8_t bmi423_sig_get_rate_filter_order_alternate(uint8_t *rate_filter_order_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the alternate rate IIR filter order
 *
 * @param[out] rate_filter_order_alternate : Alternate rate IIR filter order
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_filter_order_alternate(uint8_t *rate_filter_order_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_filter_order_alternate bmi423_sig_set_rate_filter_order_alternate
 * \code
 * int8_t bmi423_sig_set_rate_filter_order_alternate(const uint8_t rate_filter_order_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the alternate rate IIR filter order
 *
 * @param[out] rate_filter_order_alternate : Alternate rate IIR filter order
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_filter_order_alternate(const uint8_t rate_filter_order_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_output_data_rate_user bmi423_sig_get_rate_output_data_rate_user
 * \code
 * int8_t bmi423_sig_get_rate_output_data_rate_user(uint8_t *rate_output_data_rate_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the output data rate of the rate
 *
 * @param[out] rate_output_data_rate_user : Output data rate of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_output_data_rate_user(uint8_t *rate_output_data_rate_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_output_data_rate_user bmi423_sig_set_rate_output_data_rate_user
 * \code
 * int8_t bmi423_sig_set_rate_output_data_rate_user(const uint8_t rate_output_data_rate_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the output data rate of the rate
 *
 * @param[out] rate_output_data_rate_user : Output data rate of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_output_data_rate_user(const uint8_t rate_output_data_rate_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_range_user bmi423_sig_get_rate_range_user
 * \code
 * int8_t bmi423_sig_get_rate_range_user(uint8_t *rate_range_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the range of the rate (non-legacy mode)
 *
 * @param[out] rate_range_user : Range of the rate (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_range_user(uint8_t *rate_range_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_range_user bmi423_sig_set_rate_range_user
 * \code
 * int8_t bmi423_sig_set_rate_range_user(const uint8_t rate_range_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the range of the rate (non-legacy mode)
 *
 * @param[out] rate_range_user : Range of the rate (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_range_user(const uint8_t rate_range_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_range_legacy_user bmi423_sig_get_rate_range_legacy_user
 * \code
 * int8_t bmi423_sig_get_rate_range_legacy_user(uint8_t *rate_range_legacy_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the range of the rate (legacy mode)
 *
 * @param[out] rate_range_legacy_user : Range of the rate (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_range_legacy_user(uint8_t *rate_range_legacy_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_range_legacy_user bmi423_sig_set_rate_range_legacy_user
 * \code
 * int8_t bmi423_sig_set_rate_range_legacy_user(const uint8_t rate_range_legacy_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the range of the rate (legacy mode)
 *
 * @param[out] rate_range_legacy_user : Range of the rate (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_range_legacy_user(const uint8_t rate_range_legacy_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_bandwidth_user bmi423_sig_get_rate_bandwidth_user
 * \code
 * int8_t bmi423_sig_get_rate_bandwidth_user(uint8_t *rate_bandwidth_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the bandwidth of the rate
 *
 * @param[out] rate_bandwidth_user : Bandwidth of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_bandwidth_user(uint8_t *rate_bandwidth_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_bandwidth_user bmi423_sig_set_rate_bandwidth_user
 * \code
 * int8_t bmi423_sig_set_rate_bandwidth_user(const uint8_t rate_bandwidth_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the bandwidth of the rate
 *
 * @param[out] rate_bandwidth_user : Bandwidth of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_bandwidth_user(const uint8_t rate_bandwidth_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_sample_average_number_user bmi423_sig_get_rate_sample_average_number_user
 * \code
 * int8_t bmi423_sig_get_rate_sample_average_number_user(uint8_t *rate_sample_average_number_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the number of samples to be averaged
 *
 * @param[out] rate_sample_average_number_user : Number of samples to be averaged
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_sample_average_number_user(uint8_t *rate_sample_average_number_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_sample_average_number_user bmi423_sig_set_rate_sample_average_number_user
 * \code
 * int8_t bmi423_sig_set_rate_sample_average_number_user(const uint8_t rate_sample_average_number_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the number of samples to be averaged
 *
 * @param[out] rate_sample_average_number_user : Number of samples to be averaged
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_sample_average_number_user(const uint8_t rate_sample_average_number_user,
                                                      struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_mode_user bmi423_sig_get_rate_mode_user
 * \code
 * int8_t bmi423_sig_get_rate_mode_user(uint8_t *rate_mode_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the mode of the rate
 *
 * @param[out] rate_mode_user : Mode of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_mode_user(uint8_t *rate_mode_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_mode_user bmi423_sig_set_rate_mode_user
 * \code
 * int8_t bmi423_sig_set_rate_mode_user(const uint8_t rate_mode_user, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the mode of the rate
 *
 * @param[out] rate_mode_user : Mode of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_mode_user(const uint8_t rate_mode_user, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_output_data_rate_alternate bmi423_sig_get_rate_output_data_rate_alternate
 * \code
 * int8_t bmi423_sig_get_rate_output_data_rate_alternate(uint8_t *rate_output_data_rate_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the output data rate of the rate
 *
 * @param[out] rate_output_data_rate_alternate : Output data rate of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_output_data_rate_alternate(uint8_t *rate_output_data_rate_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_output_data_rate_alternate bmi423_sig_set_rate_output_data_rate_alternate
 * \code
 * int8_t bmi423_sig_set_rate_output_data_rate_alternate(const uint8_t rate_output_data_rate_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the output data rate of the rate
 *
 * @param[out] rate_output_data_rate_alternate : Output data rate of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_output_data_rate_alternate(const uint8_t rate_output_data_rate_alternate,
                                                      struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_range_alternate bmi423_sig_get_rate_range_alternate
 * \code
 * int8_t bmi423_sig_get_rate_range_alternate(uint8_t *rate_range_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the range of the rate (non-legacy mode)
 *
 * @param[out] rate_range_alternate : Range of the rate (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_range_alternate(uint8_t *rate_range_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_range_alternate bmi423_sig_set_rate_range_alternate
 * \code
 * int8_t bmi423_sig_set_rate_range_alternate(const uint8_t rate_range_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the range of the rate (non-legacy mode)
 *
 * @param[out] rate_range_alternate : Range of the rate (non-legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_range_alternate(const uint8_t rate_range_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_range_legacy_alternate bmi423_sig_get_rate_range_legacy_alternate
 * \code
 * int8_t bmi423_sig_get_rate_range_legacy_alternate(uint8_t *rate_range_legacy_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the range of the rate (legacy mode)
 *
 * @param[out] rate_range_legacy_alternate : Range of the rate (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_range_legacy_alternate(uint8_t *rate_range_legacy_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_range_legacy_alternate bmi423_sig_set_rate_range_legacy_alternate
 * \code
 * int8_t bmi423_sig_set_rate_range_legacy_alternate(const uint8_t rate_range_legacy_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the range of the rate (legacy mode)
 *
 * @param[out] rate_range_legacy_alternate : Range of the rate (legacy mode)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_range_legacy_alternate(const uint8_t rate_range_legacy_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_bandwidth_alternate bmi423_sig_get_rate_bandwidth_alternate
 * \code
 * int8_t bmi423_sig_get_rate_bandwidth_alternate(uint8_t *rate_bandwidth_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the bandwidth of the rate
 *
 * @param[out] rate_bandwidth_alternate : Bandwidth of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_bandwidth_alternate(uint8_t *rate_bandwidth_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_bandwidth_alternate bmi423_sig_set_rate_bandwidth_alternate
 * \code
 * int8_t bmi423_sig_set_rate_bandwidth_alternate(const uint8_t rate_bandwidth_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the bandwidth of the rate
 *
 * @param[out] rate_bandwidth_alternate : Bandwidth of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_bandwidth_alternate(const uint8_t rate_bandwidth_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_sample_average_number_alternate bmi423_sig_get_rate_sample_average_number_alternate
 * \code
 * int8_t bmi423_sig_get_rate_sample_average_number_alternate(uint8_t *rate_sample_average_number_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the number of samples to be averaged
 *
 * @param[out] rate_sample_average_number_alternate : Number of samples to be averaged
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_sample_average_number_alternate(uint8_t *rate_sample_average_number_alternate,
                                                           struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_sample_average_number_alternate bmi423_sig_set_rate_sample_average_number_alternate
 * \code
 * int8_t bmi423_sig_set_rate_sample_average_number_alternate(const uint8_t rate_sample_average_number_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the number of samples to be averaged
 *
 * @param[out] rate_sample_average_number_alternate : Number of samples to be averaged
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_sample_average_number_alternate(const uint8_t rate_sample_average_number_alternate,
                                                           struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_mode_alternate bmi423_sig_get_rate_mode_alternate
 * \code
 * int8_t bmi423_sig_get_rate_mode_alternate(uint8_t *rate_mode_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the mode of the rate
 *
 * @param[out] rate_mode_alternate : Mode of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_mode_alternate(uint8_t *rate_mode_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_mode_alternate bmi423_sig_set_rate_mode_alternate
 * \code
 * int8_t bmi423_sig_set_rate_mode_alternate(const uint8_t rate_mode_alternate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the mode of the rate
 *
 * @param[out] rate_mode_alternate : Mode of the rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_mode_alternate(const uint8_t rate_mode_alternate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_x bmi423_sig_get_rate_data_x
 * \code
 * int8_t bmi423_sig_get_rate_data_x(int32_t *rate_data_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in the x-axis
 *
 * @param[out] rate_data_x : Rate data in the x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_data_x(int32_t *rate_data_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_y bmi423_sig_get_rate_data_y
 * \code
 * int8_t bmi423_sig_get_rate_data_y(int32_t *rate_data_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in the y-axis
 *
 * @param[out] rate_data_y : Rate data in the y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_data_y(int32_t *rate_data_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_z bmi423_sig_get_rate_data_z
 * \code
 * int8_t bmi423_sig_get_rate_data_z(int32_t *rate_data_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in the z-axis
 *
 * @param[out] rate_data_z : Rate data in the z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_data_z(int32_t *rate_data_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_x bmi423_sig_get_rate_data_x
 * \code
 * int8_t bmi423_sig_get_rate_data_x(int32_t *rate_data_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in the x-axis
 *
 * @param[out] rate_data_x : Rate data in the x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_data_sat_flag_en_x(int32_t *rate_data_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_y bmi423_sig_get_rate_data_y
 * \code
 * int8_t bmi423_sig_get_rate_data_y(int32_t *rate_data_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in the y-axis
 *
 * @param[out] rate_data_y : Rate data in the y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_data_sat_flag_en_y(int32_t *rate_data_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_z bmi423_sig_get_rate_data_z
 * \code
 * int8_t bmi423_sig_get_rate_data_z(int32_t *rate_data_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in the z-axis
 *
 * @param[out] rate_data_z : Rate data in the z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_data_sat_flag_en_z(int32_t *rate_data_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_x bmi423_sig_get_rate_sat_flag_data_sat_flag_en_x
 * \code
 * int8_t bmi423_sig_get_rate_sat_flag_data_sat_flag_en_x(uint8_t *sat_flag_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the saturation flag in the x-axis
 *
 * @param[out] sat_flag_x : Saturation flag in the x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_sat_flag_data_sat_flag_en_x(uint8_t *sat_flag_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_flag_data_sat_flag_en_y bmi423_sig_get_rate_sat_flag_data_sat_flag_en_y
 * \code
 * int8_t bmi423_sig_get_rate_sat_flag_data_sat_flag_en_y(uint8_t *sat_flag_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the saturation flag in the y-axis
 *
 * @param[out] sat_flag_y : Saturation flag in the y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_sat_flag_data_sat_flag_en_y(uint8_t *sat_flag_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_z bmi423_sig_get_rate_sat_flag_data_sat_flag_en_z
 * \code
 * int8_t bmi423_sig_get_rate_sat_flag_data_sat_flag_en_z(uint8_t *sat_flag_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the saturation flag in the z-axis
 *
 * @param[out] sat_flag_z : Saturation flag in the z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_sat_flag_data_sat_flag_en_z(uint8_t *sat_flag_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_compact_x bmi423_sig_get_rate_data_compact_x
 * \code
 * int8_t bmi423_sig_get_rate_data_compact_x(int32_t *rate_data_compact_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in the x-axis
 *
 * @param[out] rate_data_compact_x : Rate data in the x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_data_compact_x(int32_t *rate_data_compact_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_compact_y bmi423_sig_get_rate_data_compact_y
 * \code
 * int8_t bmi423_sig_get_rate_data_compact_y(int32_t *rate_data_compact_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in the y-axis
 *
 * @param[out] rate_data_compact_y : Rate data in the y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_data_compact_y(int32_t *rate_data_compact_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_compact_z bmi423_sig_get_rate_data_compact_z
 * \code
 * int8_t bmi423_sig_get_rate_data_compact_z(int32_t *rate_data_compact_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate data in the z-axis
 *
 * @param[out] rate_data_compact_z : Rate data in the z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_data_compact_z(int32_t *rate_data_compact_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_legacy_x bmi423_sig_get_rate_data_legacy_x
 * \code
 * int8_t bmi423_sig_get_rate_data_legacy_x(int16_t *rate_data_legacy_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the legacy rate data in the x-axis
 *
 * @param[out] rate_data_legacy_x : Legacy rate data in the x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_data_legacy_x(int16_t *rate_data_legacy_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_legacy_y bmi423_sig_get_rate_data_legacy_y
 * \code
 * int8_t bmi423_sig_get_rate_data_legacy_y(int16_t *rate_data_legacy_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the legacy rate data in the y-axis
 *
 * @param[out] rate_data_legacy_y : Legacy rate data in the y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_data_legacy_y(int16_t *rate_data_legacy_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_data_legacy_z bmi423_sig_get_rate_data_legacy_z
 * \code
 * int8_t bmi423_sig_get_rate_data_legacy_z(int16_t *rate_data_legacy_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the legacy rate data in the z-axis
 *
 * @param[out] rate_data_legacy_z : Legacy rate data in the z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_data_legacy_z(int16_t *rate_data_legacy_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_offset_x bmi423_sig_get_rate_offset_x
 * \code
 * int8_t bmi423_sig_get_rate_offset_x(int8_t *rate_offset_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate offset parameter in the x-axis
 *
 * @param[out] rate_offset_x : Rate offset parameter in the x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_offset_x(int8_t *rate_offset_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_offset_x bmi423_sig_set_rate_offset_x
 * \code
 * int8_t bmi423_sig_set_rate_offset_x(const int8_t rate_offset_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the rate offset parameter in the x-axis
 *
 * @param[out] rate_offset_x : Rate offset parameter in the x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_offset_x(const int8_t rate_offset_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_offset_y bmi423_sig_get_rate_offset_y
 * \code
 * int8_t bmi423_sig_get_rate_offset_y(int8_t *rate_offset_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate offset parameter in the y-axis
 *
 * @param[out] rate_offset_y : Rate offset parameter in the y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_offset_y(int8_t *rate_offset_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_offset_y bmi423_sig_set_rate_offset_y
 * \code
 * int8_t bmi423_sig_set_rate_offset_y(const int8_t rate_offset_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the rate offset parameter in the y-axis
 *
 * @param[out] rate_offset_y : Rate offset parameter in the y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_offset_y(const int8_t rate_offset_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_offset_z bmi423_sig_get_rate_offset_z
 * \code
 * int8_t bmi423_sig_get_rate_offset_z(int8_t *rate_offset_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the rate offset parameter in the z-axis
 *
 * @param[out] rate_offset_z : Rate offset parameter in the z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_offset_z(int8_t *rate_offset_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_offset_z bmi423_sig_set_rate_offset_z
 * \code
 * int8_t bmi423_sig_set_rate_offset_z(const int8_t rate_offset_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the rate offset parameter in the z-axis
 *
 * @param[out] rate_offset_z : Rate offset parameter in the z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_offset_z(const int8_t rate_offset_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_gain_correction_s0_x bmi423_sig_get_rate_gain_correction_s0_x
 * \code
 * int8_t bmi423_sig_get_rate_gain_correction_s0_x(int8_t *rate_gain_correction_s0_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the temperature independent gain correction in x-axis for rate
 *
 * @param[out] rate_gain_correction_s0_x : Temperature independent gain correction in x-axis for rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_gain_correction_s0_x(int8_t *rate_gain_correction_s0_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_gain_correction_s0_x bmi423_sig_set_rate_gain_correction_s0_x
 * \code
 * int8_t bmi423_sig_set_rate_gain_correction_s0_x(const int8_t rate_gain_correction_s0_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the temperature independent gain correction in x-axis for rate
 *
 * @param[out] rate_gain_correction_s0_x : Temperature independent gain correction in x-axis for rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_gain_correction_s0_x(const int8_t rate_gain_correction_s0_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_gain_correction_s0_y bmi423_sig_get_rate_gain_correction_s0_y
 * \code
 * int8_t bmi423_sig_get_rate_gain_correction_s0_y(int8_t *rate_gain_correction_s0_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the temperature independent gain correction in y-axis for rate
 *
 * @param[out] rate_gain_correction_s0_y : Temperature independent gain correction in y-axis for rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_gain_correction_s0_y(int8_t *rate_gain_correction_s0_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_gain_correction_s0_y bmi423_sig_set_rate_gain_correction_s0_y
 * \code
 * int8_t bmi423_sig_set_rate_gain_correction_s0_y(const int8_t rate_gain_correction_s0_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the temperature independent gain correction in y-axis for rate
 *
 * @param[out] rate_gain_correction_s0_y : Temperature independent gain correction in y-axis for rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_gain_correction_s0_y(const int8_t rate_gain_correction_s0_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_gain_correction_s0_z bmi423_sig_get_rate_gain_correction_s0_z
 * \code
 * int8_t bmi423_sig_get_rate_gain_correction_s0_z(int8_t *rate_gain_correction_s0_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the temperature independent gain correction in z-axis for rate
 *
 * @param[out] rate_gain_correction_s0_z : Temperature independent gain correction in z-axis for rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_gain_correction_s0_z(int8_t *rate_gain_correction_s0_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_gain_correction_s0_z bmi423_sig_set_rate_gain_correction_s0_z
 * \code
 * int8_t bmi423_sig_set_rate_gain_correction_s0_z(const int8_t rate_gain_correction_s0_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the temperature independent gain correction in z-axis for rate
 *
 * @param[out] rate_gain_correction_s0_z : Temperature independent gain correction in z-axis for rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_gain_correction_s0_z(const int8_t rate_gain_correction_s0_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_temperature bmi423_sig_get_temperature
 * \code
 * int8_t bmi423_sig_get_temperature(int16_t *temperature, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the sensor temperature
 *
 * @param[out] temperature : Sensor temperature
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_temperature(int16_t *temperature, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_temperature_legacy bmi423_sig_get_temperature_legacy
 * \code
 * int8_t bmi423_sig_get_temperature_legacy(int16_t *temperature_legacy, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the legacy sensor temperature
 *
 * @param[out] temperature_legacy : Legacy sensor temperature
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_temperature_legacy(int16_t *temperature_legacy, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_sensor_time bmi423_sig_get_sensor_time
 * \code
 * int8_t bmi423_sig_get_sensor_time(uint32_t *sensor_time, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the sensor time
 *
 * @param[out] sensor_time : Sensor time
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_sensor_time(uint32_t *sensor_time, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_sensor_time_legacy bmi423_sig_get_sensor_time_legacy
 * \code
 * int8_t bmi423_sig_get_sensor_time_legacy(uint32_t *sensor_time_legacy, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the legacy sensor time
 *
 * @param[out] sensor_time_legacy : Legacy sensor time
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_sensor_time_legacy(uint32_t *sensor_time_legacy, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_alternate_config_ctrl bmi423_sig_get_accel_alternate_config_ctrl
 * \code
 * int8_t bmi423_sig_get_accel_alternate_config_ctrl(uint8_t *accel_alternate_config_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control the possibility to switch to the alternate configuration for accelerometer.
 *
 * @param[out] accel_alternate_config_ctrl : Control the possibility to switch to the alternate configuration for accelerometer.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_alternate_config_ctrl(uint8_t *accel_alternate_config_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_accel_alternate_config_ctrl bmi423_sig_set_accel_alternate_config_ctrl
 * \code
 * int8_t bmi423_sig_set_accel_alternate_config_ctrl(const uint8_t accel_alternate_config_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control the possibility to switch to the alternate configuration for accelerometer.
 *
 * @param[out] accel_alternate_config_ctrl : Control the possibility to switch to the alternate configuration for accelerometer.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_accel_alternate_config_ctrl(const uint8_t accel_alternate_config_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_alternate_config_ctrl bmi423_sig_get_rate_alternate_config_ctrl
 * \code
 * int8_t bmi423_sig_get_rate_alternate_config_ctrl(uint8_t *rate_alternate_config_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control the possibility to switch to the alternate configuration for rate.
 *
 * @param[out] rate_alternate_config_ctrl : Control the possibility to switch to the alternate configuration for rate.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_alternate_config_ctrl(uint8_t *rate_alternate_config_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_rate_alternate_config_ctrl bmi423_sig_set_rate_alternate_config_ctrl
 * \code
 * int8_t bmi423_sig_set_rate_alternate_config_ctrl(const uint8_t rate_alternate_config_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control the possibility to switch to the alternate configuration for rate.
 *
 * @param[out] rate_alternate_config_ctrl : Control the possibility to switch to the alternate configuration for rate.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_rate_alternate_config_ctrl(const uint8_t rate_alternate_config_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_reset_config_on_write_ctrl bmi423_sig_get_reset_config_on_write_ctrl
 * \code
 * int8_t bmi423_sig_get_reset_config_on_write_ctrl(uint8_t *reset_config_on_write_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the if enabled, any write to the accelerometer or rate user configuration will instantly switch back to associated user
 *          configuration.
 *
 * @param[out] reset_config_on_write_ctrl : If enabled, any write to the accelerometer or rate user configuration will instantly
 *          switch back to associated user configuration.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_reset_config_on_write_ctrl(uint8_t *reset_config_on_write_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_reset_config_on_write_ctrl bmi423_sig_set_reset_config_on_write_ctrl
 * \code
 * int8_t bmi423_sig_set_reset_config_on_write_ctrl(const uint8_t reset_config_on_write_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the if enabled, any write to the accelerometer or rate user configuration will instantly switch back to associated user
 *          configuration.
 *
 * @param[out] reset_config_on_write_ctrl : If enabled, any write to the accelerometer or rate user configuration will instantly
 *          switch back to associated user configuration.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_reset_config_on_write_ctrl(const uint8_t reset_config_on_write_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_accel_config_status bmi423_sig_get_accel_config_status
 * \code
 * int8_t bmi423_sig_get_accel_config_status(uint8_t *accel_config_status, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the whether the accelerometer config is set to user or alternate configuration
 *
 * @param[out] accel_config_status : Whether the accelerometer config is set to user or alternate configuration
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_accel_config_status(uint8_t *accel_config_status, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_rate_config_status bmi423_sig_get_rate_config_status
 * \code
 * int8_t bmi423_sig_get_rate_config_status(uint8_t *rate_config_status, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the whether the rate config is set to user or alternate configuration
 *
 * @param[out] rate_config_status : Whether the rate config is set to user or alternate configuration
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_rate_config_status(uint8_t *rate_config_status, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_legacy_mode_ctrl bmi423_sig_get_legacy_mode_ctrl
 * \code
 * int8_t bmi423_sig_get_legacy_mode_ctrl(uint8_t *legacy_mode_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control the legacy mode
 *
 * @param[out] legacy_mode_ctrl : Control the legacy mode
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_legacy_mode_ctrl(uint8_t *legacy_mode_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_legacy_mode_ctrl bmi423_sig_set_legacy_mode_ctrl
 * \code
 * int8_t bmi423_sig_set_legacy_mode_ctrl(const uint8_t legacy_mode_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control the legacy mode
 *
 * @param[out] legacy_mode_ctrl : Control the legacy mode
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_legacy_mode_ctrl(const uint8_t legacy_mode_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_dma_command bmi423_sig_set_dma_command
 * \code
 * int8_t bmi423_sig_set_dma_command(const uint8_t dma_command, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the command to initialize a read, or write or terminate a DMA transaction
 *
 * @param[out] dma_command : Command to initialize a read, or write or terminate a DMA transaction
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_dma_command(const uint8_t dma_command, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_dma_start_address bmi423_sig_set_dma_start_address
 * \code
 * int8_t bmi423_sig_set_dma_start_address(const uint16_t dma_start_address, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the set the dma start address
 *
 * @param[out] dma_start_address : Set the dma start address
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_dma_start_address(const uint16_t dma_start_address, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_chip_id bmi423_sig_get_chip_id
 * \code
 * int8_t bmi423_sig_get_chip_id(uint8_t *chip_id, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the chip ID
 *
 * @param[out] chip_id : Chip ID
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_chip_id(uint8_t *chip_id, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_generic_interrupt_1_ctrl bmi423_sig_get_generic_interrupt_1_ctrl
 * \code
 * int8_t bmi423_sig_get_generic_interrupt_1_ctrl(uint8_t *generic_interrupt_1_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control generic interrupt 1
 *
 * @param[out] generic_interrupt_1_ctrl : Control generic interrupt 1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_generic_interrupt_1_ctrl(uint8_t *generic_interrupt_1_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_generic_interrupt_1_ctrl bmi423_sig_set_generic_interrupt_1_ctrl
 * \code
 * int8_t bmi423_sig_set_generic_interrupt_1_ctrl(const uint8_t generic_interrupt_1_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control generic interrupt 1
 *
 * @param[out] generic_interrupt_1_ctrl : Control generic interrupt 1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_generic_interrupt_1_ctrl(const uint8_t generic_interrupt_1_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_generic_interrupt_2_ctrl bmi423_sig_get_generic_interrupt_2_ctrl
 * \code
 * int8_t bmi423_sig_get_generic_interrupt_2_ctrl(uint8_t *generic_interrupt_2_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control generic interrupt 2
 *
 * @param[out] generic_interrupt_2_ctrl : Control generic interrupt 2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_generic_interrupt_2_ctrl(uint8_t *generic_interrupt_2_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_generic_interrupt_2_ctrl bmi423_sig_set_generic_interrupt_2_ctrl
 * \code
 * int8_t bmi423_sig_set_generic_interrupt_2_ctrl(const uint8_t generic_interrupt_2_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control generic interrupt 2
 *
 * @param[out] generic_interrupt_2_ctrl : Control generic interrupt 2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_generic_interrupt_2_ctrl(const uint8_t generic_interrupt_2_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_generic_interrupt_3_ctrl bmi423_sig_get_generic_interrupt_3_ctrl
 * \code
 * int8_t bmi423_sig_get_generic_interrupt_3_ctrl(uint8_t *generic_interrupt_3_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control generic interrupt 3
 *
 * @param[out] generic_interrupt_3_ctrl : Control generic interrupt 3
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_generic_interrupt_3_ctrl(uint8_t *generic_interrupt_3_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_generic_interrupt_3_ctrl bmi423_sig_set_generic_interrupt_3_ctrl
 * \code
 * int8_t bmi423_sig_set_generic_interrupt_3_ctrl(const uint8_t generic_interrupt_3_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control generic interrupt 3
 *
 * @param[out] generic_interrupt_3_ctrl : Control generic interrupt 3
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_generic_interrupt_3_ctrl(const uint8_t generic_interrupt_3_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_generic_interrupt_4_ctrl bmi423_sig_get_generic_interrupt_4_ctrl
 * \code
 * int8_t bmi423_sig_get_generic_interrupt_4_ctrl(uint8_t *generic_interrupt_4_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control generic interrupt 4
 *
 * @param[out] generic_interrupt_4_ctrl : Control generic interrupt 4
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_generic_interrupt_4_ctrl(uint8_t *generic_interrupt_4_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_generic_interrupt_4_ctrl bmi423_sig_set_generic_interrupt_4_ctrl
 * \code
 * int8_t bmi423_sig_set_generic_interrupt_4_ctrl(const uint8_t generic_interrupt_4_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control generic interrupt 4
 *
 * @param[out] generic_interrupt_4_ctrl : Control generic interrupt 4
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_generic_interrupt_4_ctrl(const uint8_t generic_interrupt_4_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_single_tap_ctrl bmi423_sig_get_single_tap_ctrl
 * \code
 * int8_t bmi423_sig_get_single_tap_ctrl(uint8_t *single_tap_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control single tap
 *
 * @param[out] single_tap_ctrl : Control single tap
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_single_tap_ctrl(uint8_t *single_tap_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_single_tap_ctrl bmi423_sig_set_single_tap_ctrl
 * \code
 * int8_t bmi423_sig_set_single_tap_ctrl(const uint8_t single_tap_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control single tap
 *
 * @param[out] single_tap_ctrl : Control single tap
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_single_tap_ctrl(const uint8_t single_tap_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_double_tap_ctrl bmi423_sig_get_double_tap_ctrl
 * \code
 * int8_t bmi423_sig_get_double_tap_ctrl(uint8_t *double_tap_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control double tap
 *
 * @param[out] double_tap_ctrl : Control double tap
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_double_tap_ctrl(uint8_t *double_tap_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_double_tap_ctrl bmi423_sig_set_double_tap_ctrl
 * \code
 * int8_t bmi423_sig_set_double_tap_ctrl(const uint8_t double_tap_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control double tap
 *
 * @param[out] double_tap_ctrl : Control double tap
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_double_tap_ctrl(const uint8_t double_tap_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_triple_tap_ctrl bmi423_sig_get_triple_tap_ctrl
 * \code
 * int8_t bmi423_sig_get_triple_tap_ctrl(uint8_t *triple_tap_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control triple tap
 *
 * @param[out] triple_tap_ctrl : Control triple tap
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_triple_tap_ctrl(uint8_t *triple_tap_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_triple_tap_ctrl bmi423_sig_set_triple_tap_ctrl
 * \code
 * int8_t bmi423_sig_set_triple_tap_ctrl(const uint8_t triple_tap_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control triple tap
 *
 * @param[out] triple_tap_ctrl : Control triple tap
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_triple_tap_ctrl(const uint8_t triple_tap_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_generic_interrupt_1_status bmi423_sig_get_generic_interrupt_1_status
 * \code
 * int8_t bmi423_sig_get_generic_interrupt_1_status(uint8_t *generic_interrupt_1_status, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the status of generic interrupt 1
 *
 * @param[out] generic_interrupt_1_status : Status of generic interrupt 1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_generic_interrupt_1_status(uint8_t *generic_interrupt_1_status, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_generic_interrupt_2_status bmi423_sig_get_generic_interrupt_2_status
 * \code
 * int8_t bmi423_sig_get_generic_interrupt_2_status(uint8_t *generic_interrupt_2_status, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the status of generic interrupt 2
 *
 * @param[out] generic_interrupt_2_status : Status of generic interrupt 2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_generic_interrupt_2_status(uint8_t *generic_interrupt_2_status, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_generic_interrupt_3_status bmi423_sig_get_generic_interrupt_3_status
 * \code
 * int8_t bmi423_sig_get_generic_interrupt_3_status(uint8_t *generic_interrupt_3_status, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the status of generic interrupt 3
 *
 * @param[out] generic_interrupt_3_status : Status of generic interrupt 3
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_generic_interrupt_3_status(uint8_t *generic_interrupt_3_status, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_generic_interrupt_4_status bmi423_sig_get_generic_interrupt_4_status
 * \code
 * int8_t bmi423_sig_get_generic_interrupt_4_status(uint8_t *generic_interrupt_4_status, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the status of generic interrupt 4
 *
 * @param[out] generic_interrupt_4_status : Status of generic interrupt 4
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_generic_interrupt_4_status(uint8_t *generic_interrupt_4_status, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_single_tap_status bmi423_sig_get_single_tap_status
 * \code
 * int8_t bmi423_sig_get_single_tap_status(uint8_t *single_tap_status, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the status of single tap
 *
 * @param[out] single_tap_status : Status of single tap
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_single_tap_status(uint8_t *single_tap_status, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_double_tap_status bmi423_sig_get_double_tap_status
 * \code
 * int8_t bmi423_sig_get_double_tap_status(uint8_t *double_tap_status, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the status of double tap
 *
 * @param[out] double_tap_status : Status of double tap
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_double_tap_status(uint8_t *double_tap_status, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_triple_tap_status bmi423_sig_get_triple_tap_status
 * \code
 * int8_t bmi423_sig_get_triple_tap_status(uint8_t *triple_tap_status, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the status of triple tap
 *
 * @param[out] triple_tap_status : Status of triple tap
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_triple_tap_status(uint8_t *triple_tap_status, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_ww_wakeup_ctrl bmi423_sig_get_ww_wakeup_ctrl
 * \code
 * int8_t bmi423_sig_get_ww_wakeup_ctrl(uint8_t *ww_wakeup_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control wrist wear wakeup
 *
 * @param[out] ww_wakeup_ctrl : Control wrist wear wakeup
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_ww_wakeup_ctrl(uint8_t *ww_wakeup_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_ww_wakeup_ctrl bmi423_sig_set_ww_wakeup_ctrl
 * \code
 * int8_t bmi423_sig_set_ww_wakeup_ctrl(const uint8_t ww_wakeup_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control wrist wear wakeup
 *
 * @param[out] ww_wakeup_ctrl : Control wrist wear wakeup
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_ww_wakeup_ctrl(const uint8_t ww_wakeup_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_wg_detect_ctrl bmi423_sig_get_wg_detect_ctrl
 * \code
 * int8_t bmi423_sig_get_wg_detect_ctrl(uint8_t *wg_detect_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control wrist gesture detector
 *
 * @param[out] wg_detect_ctrl : Control wrist gesture detector
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_wg_detect_ctrl(uint8_t *wg_detect_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_wg_detect_ctrl bmi423_sig_set_wg_detect_ctrl
 * \code
 * int8_t bmi423_sig_set_wg_detect_ctrl(const uint8_t wg_detect_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control wrist gesture detector
 *
 * @param[out] wg_detect_ctrl : Control wrist gesture detector
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_wg_detect_ctrl(const uint8_t wg_detect_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_activity_recognizer_ctrl bmi423_sig_get_activity_recognizer_ctrl
 * \code
 * int8_t bmi423_sig_get_activity_recognizer_ctrl(uint8_t *activity_recognizer_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control activity recognizer
 *
 * @param[out] activity_recognizer_ctrl : Control activity recognizer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_activity_recognizer_ctrl(uint8_t *activity_recognizer_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_activity_recognizer_ctrl bmi423_sig_set_activity_recognizer_ctrl
 * \code
 * int8_t bmi423_sig_set_activity_recognizer_ctrl(const uint8_t activity_recognizer_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control activity recognizer
 *
 * @param[out] activity_recognizer_ctrl : Control activity recognizer
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_activity_recognizer_ctrl(const uint8_t activity_recognizer_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_get_vad_ctrl bmi423_sig_get_vad_ctrl
 * \code
 * int8_t bmi423_sig_get_vad_ctrl(uint8_t *vad_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the control voice activity detector
 *
 * @param[out] vad_ctrl : Control voice activity detector
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_get_vad_ctrl(uint8_t *vad_ctrl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_sig_set_vad_ctrl bmi423_sig_set_vad_ctrl
 * \code
 * int8_t bmi423_sig_set_vad_ctrl(const uint8_t vad_ctrl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control voice activity detector
 *
 * @param[out] vad_ctrl : Control voice activity detector
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_sig_set_vad_ctrl(const uint8_t vad_ctrl, struct bmi423_dev *dev);

#ifdef __cplusplus
}
#endif /* End of CPP guard */

#endif /*_BMI423_SIG_H */
