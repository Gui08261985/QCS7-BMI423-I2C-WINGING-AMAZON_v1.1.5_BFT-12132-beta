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
* @file       bmi423_head_motion_reg.h
* @date       2026-09-11
* @version    V2.9.0
*
*/

#ifndef _BMI423_HEAD_MOTION_REG_H
#define _BMI423_HEAD_MOTION_REG_H

/*! CPP guard */
#ifdef __cplusplus
extern "C" {
#endif

/***************************** HEADER FILES *******************************/

#include "bmi423_defs.h"
#include "bmi423_common.h"
#include "bmi423_dma_common.h"
#include "bmi423_head_motion_defs.h"

/************************* STRUCTURES DECLARATION *************************/

/*! @brief Structure holding INT1 Status Register.
 * This register is clear-on-read or clear-on-write configurable. */
struct bmi423_head_motion_int_status_int1
{
    /*! Accelerometer data ready interrupt status */
    uint8_t drdy_acc_int1;

    /*! Gyroscope data ready interrupt status */
    uint8_t drdy_gyr_int1;

    /*! Temperature data ready/drive_st (selectable through select register from INT_CONF register) interrupt status */
    uint8_t drdy_temp_int1;

    /*! FIFO watermark interrupt status */
    uint8_t fifo_wm_int1;

    /*! FIFO full interrupt status */
    uint8_t fifo_full_int1;

    /*! Low power wake up interrupt status */
    uint8_t lp_wup_int1;

    /*! Multiplexed interrupt status for step detector, step counter watermark and significant motion */
    uint8_t sd_scwm_sigmo_int1;

    /*! Generic interrupt instance (1, 2, 3 and 4) interrupt status */
    uint8_t gen_int_int1;

    /*! Tap detector interrupt status */
    uint8_t tap_det_int1;

    /*! Head orientation interrupt status */
    uint8_t head_orient_int1;

    /*! Head gesture interrupt status */
    uint8_t head_gest_int1;

    /*! Voice activity detection interrupt status */
    uint8_t vad_int1;

    /*! Gyro offset calibrator interrupt status */
    uint8_t gyr_off_calib_int1;

    /*! Command execution status */
    uint8_t cmd_exe_int1;

};

/*! @brief Structure holding INT2 Status Register.
 * This register is clear-on-read or clear-on-write configurable. */
struct bmi423_head_motion_int_status_int2
{
    /*! Accelerometer data ready interrupt status */
    uint8_t drdy_acc_int2;

    /*! Gyroscope data ready interrupt status */
    uint8_t drdy_gyr_int2;

    /*! Temperature data ready/drive_st (selectable through select register from INT_CONF register) interrupt status */
    uint8_t drdy_temp_int2;

    /*! FIFO watermark interrupt status */
    uint8_t fifo_wm_int2;

    /*! FIFO full interrupt status */
    uint8_t fifo_full_int2;

    /*! Low power wake up interrupt status */
    uint8_t lp_wup_int2;

    /*! Multiplexed interrupt status for step detector, step counter watermark and significant motion */
    uint8_t sd_scwm_sigmo_int2;

    /*! Generic interrupt instance (1, 2, 3 and 4) interrupt status */
    uint8_t gen_int_int2;

    /*! Tap detector interrupt status */
    uint8_t tap_det_int2;

    /*! Head orientation interrupt status */
    uint8_t head_orient_int2;

    /*! Head gesture interrupt status */
    uint8_t head_gest_int2;

    /*! Voice activity detection interrupt status */
    uint8_t vad_int2;

    /*! Gyro offset calibrator interrupt status */
    uint8_t gyr_off_calib_int2;

    /*! Command execution status */
    uint8_t cmd_exe_int2;

};

/*! @brief Structure holding I3C IBI Status Register.
 * This register is clear-on-read or clear-on-write configurable. */
struct bmi423_head_motion_int_status_ibi
{
    /*! Accelerometer data ready interrupt status */
    uint8_t drdy_acc_ibi;

    /*! Gyroscope data ready interrupt status */
    uint8_t drdy_gyr_ibi;

    /*! Temperature data ready/drive_st (selectable through select register from INT_CONF register) interrupt status */
    uint8_t drdy_temp_ibi;

    /*! FIFO watermark interrupt status */
    uint8_t fifo_wm_ibi;

    /*! FIFO full interrupt status */
    uint8_t fifo_full_ibi;

    /*! Low power wake up interrupt status */
    uint8_t lp_wup_ibi;

    /*! Multiplexed interrupt status for step detector, step counter watermark and significant motion */
    uint8_t sd_scwm_sigmo_ibi;

    /*! Generic interrupt instance (1, 2, 3 and 4) interrupt status */
    uint8_t gen_int_ibi;

    /*! Tap detector interrupt status */
    uint8_t tap_det_ibi;

    /*! Head orientation interrupt status */
    uint8_t head_orient_ibi;

    /*! Head gesture interrupt status */
    uint8_t head_gest_ibi;

    /*! Voice activity detection interrupt status */
    uint8_t vad_ibi;

    /*! Gyro offset calibrator interrupt status */
    uint8_t gyr_off_calib_ibi;

    /*! Command execution status */
    uint8_t cmd_exe_ibi;

};

/*! @brief Structure holding feature configuration register (requires feature_io_sync to be written to 0b1 before written
 * value can be read-back). */
struct bmi423_head_motion_feature_io_2
{
    /*! Enable / disable the step detection */
    uint8_t en_step_detect;

    /*! Enable / disable the step counting */
    uint8_t en_step_count;

    /*! Enable / disable significant motion feature */
    uint8_t en_sig_motion;

    /*! Enable / disable the generic interrupt any-motion */
    uint8_t en_gen_int_anymo;

    /*! Enable / disable the generic interrupt no-motion */
    uint8_t en_gen_int_nomo;

    /*! Enable / disable the generic interrupt low-g */
    uint8_t en_gen_int_lowg;

    /*! Enable / disable the generic interrupt high-g */
    uint8_t en_gen_int_highg;

    /*! Enable / disable the single-tap detection by tap detector */
    uint8_t en_single_tap;

    /*! Enable / disable the double-tap detection by tap detector */
    uint8_t en_double_tap;

    /*! Enable / disable the triple-tap detection by tap detector */
    uint8_t en_triple_tap;

    /*! Enable / disable the wrist wear wakeup gesture */
    uint8_t en_head_orientation;

    /*! Enable / disable the wrist gesture detector */
    uint8_t en_head_gesture;

    /*! Enable / disable the activity recognizer */
    uint8_t en_gyr_off_calib;

    /*! Enable / disable voice activity detector */
    uint8_t en_vad;

};

/*! @brief Structure holding interrupt Mapping Register for outputs provided by the feature engine (’feat_eng’). */
struct bmi423_head_motion_int_map_feat_eng
{
    /*! Multiplexed interrupt mapping for step detector, step counter watermark and significant motion */
    uint8_t sd_scwm_sigmo_map;

    /*! Generic interrupt mapping */
    uint8_t gen_int_map;

    /*! Tap interrupt mapping */
    uint8_t tap_int_map;

    /*! Head orientation interrupt mapping */
    uint8_t head_orient_int_map;

    /*! Head gesture interrupt mapping */
    uint8_t head_gest_int_map;

    /*! Voice activity detection interrupt mapping */
    uint8_t vad_map;

    /*! Gyro offset calibrator interrupt mapping */
    uint8_t gyr_off_calib_int_map;

    /*! Command execution interrupt mapping */
    uint8_t cmd_exe_map;

};

/*! @brief Structure holding head Misalignment Calibrator Parameters */
struct bmi423_hmc_calib_params
{
    /*! HMC Calibration Mode */
    uint8_t mode;

    /*! Trigger HMC Calibration (as per selected mode in mode parameter) */
    uint8_t calib_trigger;

    /*! HMC Calibration Status */
    uint8_t calib_status;

    /*! Enable or disable initial heading correction */
    uint8_t initial_head_corr_en;

};

/*! @brief Structure holding gyro offset calibrator configuration */
struct bmi423_gyro_offset_calib_1
{
    /*! Restore the offset of gyroscope from the output */
    uint8_t init_offset;

    /*! Decimation factor for mean estimation of angular rate */
    uint8_t decimation_factor;

    /*! Minimum step size for update of gyroscope bias */
    uint8_t gyro_bias_update_min;

};

/*! @name Structure to store head orientation output */
struct bmi423_head_orientation_output
{
    /*! Vector_x lsb_msb output */
    int32_t vector_x;

    /*! Vector_y lsb_msb output */
    int32_t vector_y;

    /*! Vector_z lsb_msb output */
    int32_t vector_z;

    /*! Scalar_w lsb_msb output */
    int32_t scalar_w;

};

/*! @name Structure to store HMC correction quaternion */
struct bmi423_hmc_output
{
    /*! HMC output for X */
    int32_t hmc_output_x;

    /*! HMC output for Y */
    int32_t hmc_output_y;

    /*! HMC output for Z */
    int32_t hmc_output_z;

    /*! HMC output for W */
    int32_t hmc_output_w;
};

/*! @name Structure to store HMC correction input quaternion */
struct bmi423_hmc_input
{
    /*! HMC input for X */
    int32_t hmc_input_x;

    /*! HMC input for Y */
    int32_t hmc_input_y;

    /*! HMC input for Z */
    int32_t hmc_input_z;

    /*! HMC input for W */
    int32_t hmc_input_w;
};

/*! @name Structure to store semi-automatic calibration vector for HMC */
struct bmi423_semi_calib_vector_input
{
    /*! x0 output */
    int32_t vector_x0;

    /*! x1 output */
    int32_t vector_x1;

    /*! x2 output */
    int32_t vector_x2;

};

/*! @name Structure to store head orientation feature data */
struct bmi423_head_orientation_feature_data
{
    /*! Head orientation quaternion output */
    struct bmi423_head_orientation_output head_orien_quaterion_output;

    /*! HMC correction quaternion output */
    struct bmi423_hmc_output hmc_correction_quaterion_output;

};

/*! @name Structure to store gyroscope self-calibration offset */
struct bmi423_gyro_sc_offset
{
    /*! Gyroscope self-calibration offset for X axis */
    int32_t x;

    /*! Gyroscope self-calibration offset for Y axis */
    int32_t y;

    /*! Gyroscope self-calibration offset for Z axis */
    int32_t z;
};

/*! @name Structure to configure gyroscope calibration */
struct bmi423_gyro_calib_config
{
    /*! Initial offset for gyroscope calibration */
    uint8_t init_offset;

    /*! Decimation factor for gyroscope calibration */
    uint8_t decimation_factor;

    /*! Minimum number of samples required for gyroscope calibration */
    uint8_t gyro_bias_update_min;

};

/**************************** FUNCTION DECLARATIONS ***************************/

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_get_int_status_int1 bmi423_head_motion_reg_get_int_status_int1
 * \code
 * int8_t bmi423_head_motion_reg_get_int_status_int1(struct bmi423_head_motion_int_status_int1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the INT1 Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 *
 * @param[out] config : Structure instance of bmi423_head_motion_int_status_int1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_int_status_int1(struct bmi423_head_motion_int_status_int1 *config,
                                                  struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_clear_int_status_int1 bmi423_head_motion_reg_clear_int_status_int1
 * \code
 * int8_t bmi423_head_motion_reg_clear_int_status_int1(const struct bmi423_head_motion_int_status_int1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the INT1 Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 *
 * @param[in] config : Structure instance of bmi423_head_motion_int_status_int1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_clear_int_status_int1(const struct bmi423_head_motion_int_status_int1 *config,
                                                    struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_get_int_status_int2 bmi423_head_motion_reg_get_int_status_int2
 * \code
 * int8_t bmi423_head_motion_reg_get_int_status_int2(struct bmi423_head_motion_int_status_int2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the INT2 Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 *
 * @param[out] config : Structure instance of bmi423_head_motion_int_status_int2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_int_status_int2(struct bmi423_head_motion_int_status_int2 *config,
                                                  struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_clear_int_status_int2 bmi423_head_motion_reg_clear_int_status_int2
 * \code
 * int8_t bmi423_head_motion_reg_clear_int_status_int2(const struct bmi423_head_motion_int_status_int2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the INT2 Status Register.
 *          This register is clear-on-read or clear-on-write configurable.

 * @param[in] config : Structure instance of bmi423_head_motion_int_status_int2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_clear_int_status_int2(const struct bmi423_head_motion_int_status_int2 *config,
                                                    struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_get_int_status_ibi bmi423_head_motion_reg_get_int_status_ibi
 * \code
 * int8_t bmi423_head_motion_reg_get_int_status_ibi(struct bmi423_head_motion_int_status_ibi *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the I3C IBI Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 *
 * @param[out] config : Structure instance of bmi423_head_motion_int_status_ibi
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_int_status_ibi(struct bmi423_head_motion_int_status_ibi *config,
                                                 struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_clear_int_status_ibi bmi423_head_motion_reg_clear_int_status_ibi
 * \code
 * int8_t bmi423_head_motion_reg_clear_int_status_ibi(const struct bmi423_head_motion_int_status_ibi *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the I3C IBI Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 *
 * @param[in] config : Structure instance of bmi423_head_motion_int_status_ibi
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_clear_int_status_ibi(const struct bmi423_head_motion_int_status_ibi *config,
                                                   struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_get_feature_status_1 bmi423_head_motion_reg_get_head_motion_feature_status_1
 * \code
 * int8_t bmi423_head_motion_reg_get_feature_status_1(uint8_t *head_gesture, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the feature status information register 1
 *
 * @param[out] head_gesture : Head gesture information
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_feature_status_1(uint8_t *head_gesture, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_get_feature_io_2 bmi423_head_motion_reg_get_feature_io_2
 * \code
 * int8_t bmi423_head_motion_reg_get_feature_io_2(struct bmi423_head_motion_feature_io_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the feature configuration register (requires feature_io_sync to be written to 0b1 before written value can be read-back).
 *
 * @param[out] config : Structure instance of bmi423_head_motion_feature_io_2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_feature_io_2(struct bmi423_head_motion_feature_io_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_set_feature_io_2 bmi423_head_motion_reg_set_feature_io_2
 * \code
 * int8_t bmi423_head_motion_reg_set_feature_io_2(const struct bmi423_head_motion_feature_io_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the feature configuration register (requires feature_io_sync to be written to 0b1 before written value can be read-back).
 *
 * @param[in] config : Structure instance of bmi423_head_motion_feature_io_2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_feature_io_2(const struct bmi423_head_motion_feature_io_2 *config,
                                               struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_get_int_map_feat_eng bmi423_head_motion_reg_get_int_map_feat_eng
 * \code
 * int8_t bmi423_head_motion_reg_get_int_map_feat_eng(struct bmi423_head_motion_int_map_feat_eng *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt Mapping Register for outputs provided by the feature engine (’feat_eng’).
 *
 * @param[out] config : Structure instance of bmi423_head_motion_int_map_feat_eng
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_int_map_feat_eng(struct bmi423_head_motion_int_map_feat_eng *config,
                                                   struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_set_int_map_feat_eng bmi423_head_motion_reg_set_int_map_feat_eng
 * \code
 * int8_t bmi423_head_motion_reg_set_int_map_feat_eng(const struct bmi423_head_motion_int_map_feat_eng *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt Mapping Register for outputs provided by the feature engine (’feat_eng’).
 *
 * @param[in] config : Structure instance of bmi423_head_motion_int_map_feat_eng
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_int_map_feat_eng(const struct bmi423_head_motion_int_map_feat_eng *config,
                                                   struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_get_feature_odr_3 bmi423_head_motion_reg_get_feature_odr_3
 * \code
 * int8_t bmi423_head_motion_reg_get_feature_odr_3(uint8_t *head_motion_sample_rate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the execution sample rate of activity recognizer, multi-tap detector, Voice activity detection, IMU Fusion
 *
 * @param[out] head_motion_sample_rate : Head motion feature execution sample rate
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_feature_odr_3(uint8_t *head_motion_sample_rate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_head_motion_reg_set_feature_odr_3 bmi423_head_motion_reg_set_feature_odr_3
 * \code
 * int8_t bmi423_head_motion_reg_set_feature_odr_3(uint8_t head_motion_sample_rate, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the execution sample rate of activity recognizer, multi-tap detector, Voice activity detection, IMU Fusion
 *
 * @param[in] head_motion_sample_rate : Head motion feature execution sample rate
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_feature_odr_3(const uint8_t head_motion_sample_rate, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_calib_params bmi423_head_motion_reg_get_hmc_calib_params
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_calib_params(struct bmi423_hmc_calib_params *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Misalignment Calibrator Parameters
 *
 * @param[out] config : Structure instance of bmi423_hmc_calib_params
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_calib_params(struct bmi423_hmc_calib_params *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_hmc_calib_params bmi423_head_motion_reg_set_hmc_calib_params
 * \code
 * int8_t bmi423_head_motion_reg_set_hmc_calib_params(const struct bmi423_hmc_calib_params *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the head Misalignment Calibrator Parameters
 *
 * @param[in] config : Structure instance of bmi423_hmc_calib_params
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_hmc_calib_params(const struct bmi423_hmc_calib_params *config,
                                                   struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_in_x_lsb bmi423_head_motion_reg_get_hmc_in_x_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_in_x_lsb(uint16_t *quat_x_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X0_LSB)and Head Misalignment Correction Quaternion
 *          Input(HMC_Vector_X_LSB).
 *
 * @param[out] quat_x_15_0 : Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X0_LSB)and Head Misalignment Correction
 *          Quaternion Input(HMC_Vector_X_LSB)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_in_x_lsb(uint16_t *quat_x_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_hmc_in_x_lsb bmi423_head_motion_reg_set_hmc_in_x_lsb
 * \code
 * int8_t bmi423_head_motion_reg_set_hmc_in_x_lsb(const uint16_t quat_x_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X0_LSB)and Head Misalignment Correction Quaternion
 *          Input(HMC_Vector_X_LSB).
 *
 * @param[in] quat_x_15_0 : Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X0_LSB)and Head Misalignment Correction
 *          Quaternion Input(HMC_Vector_X_LSB)
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_hmc_in_x_lsb(const uint16_t quat_x_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_in_x_msb bmi423_head_motion_reg_get_hmc_in_x_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_in_x_msb(uint16_t *quat_x_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X0_MSB)and Head Misalignment Correction Quaternion
 *          Input(HMC_Vector_X_MSB)
 *
 * @param[out] quat_x_31_16 : Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X0_MSB)and Head Misalignment Correction
 *          Quaternion Input(HMC_Vector_X_MSB)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_in_x_msb(uint16_t *quat_x_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_hmc_in_x_msb bmi423_head_motion_reg_set_hmc_in_x_msb
 * \code
 * int8_t bmi423_head_motion_reg_set_hmc_in_x_msb(const uint16_t quat_x_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X0_MSB)and Head Misalignment Correction Quaternion
 *          Input(HMC_Vector_X_MSB)
 *
 * @param[in] quat_x_31_16 : Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X0_MSB)and Head Misalignment Correction
 *          Quaternion Input(HMC_Vector_X_MSB)
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_hmc_in_x_msb(const uint16_t quat_x_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_in_y_lsb bmi423_head_motion_reg_get_hmc_in_y_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_in_y_lsb(uint16_t *quat_y_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X1_LSB)and Head Misalignment Correction Quaternion
 *          Input(HMC_Vector_Y_LSB)
 *
 * @param[out] quat_y_15_0 : Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X1_LSB)and Head Misalignment Correction
 *          Quaternion Input(HMC_Vector_Y_LSB)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_in_y_lsb(uint16_t *quat_y_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_hmc_in_y_lsb bmi423_head_motion_reg_set_hmc_in_y_lsb
 * \code
 * int8_t bmi423_head_motion_reg_set_hmc_in_y_lsb(const uint16_t quat_y_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X1_LSB)and Head Misalignment Correction Quaternion
 *          Input(HMC_Vector_Y_LSB)
 *
 * @param[in] quat_y_15_0 : Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X1_LSB)and Head Misalignment Correction
 *          Quaternion Input(HMC_Vector_Y_LSB)
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_hmc_in_y_lsb(const uint16_t quat_y_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_in_y_msb bmi423_head_motion_reg_get_hmc_in_y_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_in_y_msb(uint16_t *quat_y_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X1_MSB)and Head Misalignment Correction Quaternion
 *          Input(HMC_Vector_Y_MSB)
 *
 * @param[out] quat_y_31_16 : Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X1_MSB)and Head Misalignment Correction
 *          Quaternion Input(HMC_Vector_Y_MSB)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_in_y_msb(uint16_t *quat_y_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_hmc_in_y_msb bmi423_head_motion_reg_set_hmc_in_y_msb
 * \code
 * int8_t bmi423_head_motion_reg_set_hmc_in_y_msb(const uint16_t quat_y_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X1_MSB)and Head Misalignment Correction Quaternion
 *          Input(HMC_Vector_Y_MSB)
 *
 * @param[in] quat_y_31_16 : Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X1_MSB)and Head Misalignment Correction
 *          Quaternion Input(HMC_Vector_Y_MSB)
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_hmc_in_y_msb(const uint16_t quat_y_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_in_z_lsb bmi423_head_motion_reg_get_hmc_in_z_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_in_z_lsb(uint16_t *quat_z_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X2_LSB)and Head Misalignment Correction Quaternion
 *          Input(HMC_Vector_Z_LSB)
 *
 * @param[out] quat_z_15_0 : Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X2_LSB)and Head Misalignment Correction
 *          Quaternion Input(HMC_Vector_Z_LSB)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_in_z_lsb(uint16_t *quat_z_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_hmc_in_z_lsb bmi423_head_motion_reg_set_hmc_in_z_lsb
 * \code
 * int8_t bmi423_head_motion_reg_set_hmc_in_z_lsb(const uint16_t quat_z_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X2_LSB)and Head Misalignment Correction Quaternion
 *          Input(HMC_Vector_Z_LSB)
 *
 * @param[in] quat_z_15_0 : Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X2_LSB)and Head Misalignment Correction
 *          Quaternion Input(HMC_Vector_Z_LSB)
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_hmc_in_z_lsb(const uint16_t quat_z_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_in_z_msb bmi423_head_motion_reg_get_hmc_in_z_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_in_z_msb(uint16_t *quat_z_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X2_MSB)and Head Misalignment Correction Quaternion
 *          Input(HMC_Vector_Z_MSB)
 *
 * @param[out] quat_z_31_16 : Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X2_MSB)and Head Misalignment Correction
 *          Quaternion Input(HMC_Vector_Z_MSB)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_in_z_msb(uint16_t *quat_z_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_hmc_in_z_msb bmi423_head_motion_reg_set_hmc_in_z_msb
 * \code
 * int8_t bmi423_head_motion_reg_set_hmc_in_z_msb(const uint16_t quat_z_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X2_MSB)and Head Misalignment Correction Quaternion
 *          Input(HMC_Vector_Z_MSB)
 *
 * @param[in] quat_z_31_16 : Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X2_MSB)and Head Misalignment Correction
 *          Quaternion Input(HMC_Vector_Z_MSB)
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_hmc_in_z_msb(const uint16_t quat_z_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_in_w_lsb bmi423_head_motion_reg_get_hmc_in_w_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_in_w_lsb(uint16_t *quat_w_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Misalignment Correction Quaternion Input(HMC_Scalar_W_LSB)
 *
 * @param[out] quat_w_15_0 : Head Misalignment Correction Quaternion Input(HMC_Scalar_W_LSB)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_in_w_lsb(uint16_t *quat_w_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_hmc_in_w_lsb bmi423_head_motion_reg_set_hmc_in_w_lsb
 * \code
 * int8_t bmi423_head_motion_reg_set_hmc_in_w_lsb(const uint16_t quat_w_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the head Misalignment Correction Quaternion Input(HMC_Scalar_W_LSB)
 *
 * @param[in] quat_w_15_0 : Head Misalignment Correction Quaternion Input(HMC_Scalar_W_LSB)
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_hmc_in_w_lsb(const uint16_t quat_w_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_in_w_msb bmi423_head_motion_reg_get_hmc_in_w_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_in_w_msb(uint16_t *quat_w_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Misalignment Correction Quaternion Input(HMC_Scalar_W_MSB)
 *
 * @param[out] quat_w_31_16 : Head Misalignment Correction Quaternion Input(HMC_Scalar_W_MSB)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_in_w_msb(uint16_t *quat_w_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_hmc_in_w_msb bmi423_head_motion_reg_set_hmc_in_w_msb
 * \code
 * int8_t bmi423_head_motion_reg_set_hmc_in_w_msb(const uint16_t quat_w_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the head Misalignment Correction Quaternion Input(HMC_Scalar_W_MSB)
 *
 * @param[in] quat_w_31_16 : Head Misalignment Correction Quaternion Input(HMC_Scalar_W_MSB)
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_hmc_in_w_msb(const uint16_t quat_w_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_head_gesture_setting_1 bmi423_head_motion_reg_get_head_gesture_setting_1
 * \code
 * int8_t bmi423_head_motion_reg_get_head_gesture_setting_1(uint16_t *thres_prim_mot_shake, struct BMI423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the angular rate threshold for shake detection
 *
 * @param[out] thres_prim_mot_shake : Angular rate threshold for shake detection
 * @param[in]  dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_head_gesture_setting_1(uint16_t *thres_prim_mot_shake, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_head_gesture_setting_1 bmi423_head_motion_reg_set_head_gesture_setting_1
 * \code
 * int8_t bmi423_head_motion_reg_set_head_gesture_setting_1(const uint16_t thres_prim_mot_shake, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the angular rate threshold for shake detection
 *
 * @param[in] thres_prim_mot_shake : Angular rate threshold for shake detection
 * @param[in] dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_head_gesture_setting_1(const uint16_t thres_prim_mot_shake, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_head_gesture_setting_2 bmi423_head_motion_reg_get_head_gesture_setting_2
 * \code
 * int8_t bmi423_head_motion_reg_get_head_gesture_setting_2(uint16_t *thres_prim_mot_nod, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the angular rate threshold for nod detection
 *
 * @param[out] thres_prim_mot_nod : Angular rate threshold for nod detection
 * @param[in]  dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_head_gesture_setting_2(uint16_t *thres_prim_mot_nod, struct bmi423_dev *dev);

/*!
 * \ingroup bmi4x0ApiRegs
 * \page BMI423_api_bmi423_reg_set_head_gesture_setting_2bmi423_head_motion_reg_set_head_gesture_setting_2
 * \code
 * int8_t bmi423_head_motion_reg_set_head_gesture_setting_2(const uint16_t thres_prim_mot_nod, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the angular rate threshold for nod detection
 *
 * @param[in] thres_prim_mot_nod : Angular rate threshold for nod detection
 * @param[in] dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_head_gesture_setting_2(const uint16_t thres_prim_mot_nod, struct bmi423_dev *dev);

/*!
 * \ingroup bmi4x0ApiRegs
 * \page BMI423_api_bmi423_reg_get_head_gesture_setting_3 bmi423_head_motion_reg_get_head_gesture_setting_3
 * \code
 * int8_t bmi423_head_motion_reg_get_head_gesture_setting_3(uint16_t *thres_prim_mot_tilt, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the angular rate threshold for tilt detection
 *
 * @param[out] thres_prim_mot_tilt : Angular rate threshold for tilt detection
 * @param[in]  dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_head_gesture_setting_3(uint16_t *thres_prim_mot_tilt, struct bmi423_dev *dev);

/*!
 * \ingroup bmi4x0ApiRegs
 * \page BMI423_api_bmi423_reg_set_head_gesture_setting_3 bmi423_head_motion_reg_set_head_gesture_setting_3
 * \code
 * int8_t bmi423_head_motion_reg_set_head_gesture_setting_3(const uint16_t thres_prim_mot_tilt, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the angular rate threshold for tilt detection
 *
 * @param[in] thres_prim_mot_tilt : Angular rate threshold for tilt detection
 * @param[in] dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_head_gesture_setting_3(const uint16_t thres_prim_mot_tilt, struct bmi423_dev *dev);

/*!
 * \ingroup bmi4x0ApiRegs
 * \page BMI423_api_bmi423_reg_get_head_gesture_setting_4 bmi423_head_motion_reg_get_head_gesture_setting_4
 * \code
 * int8_t bmi423_head_motion_reg_get_head_gesture_setting_4(uint16_t *t_param_shake, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the minimum duration of motion required for shake detection
 *
 * @param[out] t_param_shake : Minimum duration of motion required for shake detection
 * @param[in]  dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_head_gesture_setting_4(uint16_t *t_param_shake, struct bmi423_dev *dev);

/*!
 * \ingroup bmi4x0ApiRegs
 * \page BMI423_api_bmi423_reg_set_head_gesture_setting_4 bmi423_head_motion_reg_set_head_gesture_setting_4
 * \code
 * int8_t bmi423_head_motion_reg_set_head_gesture_setting_4(const uint16_t t_param_shake, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the minimum duration of motion required for shake detection
 *
 * @param[in] t_param_shake : Minimum duration of motion required for shake detection
 * @param[in] dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_head_gesture_setting_4(const uint16_t t_param_shake, struct bmi423_dev *dev);

/*!
 * \ingroup bmi4x0ApiRegs
 * \page BMI423_api_bmi423_reg_get_head_gesture_setting_5 bmi423_head_motion_reg_get_head_gesture_setting_5
 * \code
 * int8_t bmi423_head_motion_reg_get_head_gesture_setting_5(uint16_t *t_param_nod, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the minimum duration of motion required for nod detection
 *
 * @param[out] t_param_nod : Minimum duration of motion required for nod detection
 * @param[in]  dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_head_gesture_setting_5(uint16_t *t_param_nod, struct bmi423_dev *dev);

/*!
 * \ingroup bmi4x0ApiRegs
 * \page BMI423_api_bmi423_reg_set_head_gesture_setting_5 bmi423_head_motion_reg_set_head_gesture_setting_5
 * \code
 * int8_t bmi423_head_motion_reg_set_head_gesture_setting_5(const uint16_t t_param_nod, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the minimum duration of motion required for nod detection
 *
 * @param[in] t_param_nod : Minimum duration of motion required for nod detection
 * @param[in] dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_head_gesture_setting_5(const uint16_t t_param_nod, struct bmi423_dev *dev);

/*!
 * \ingroup bmi4x0ApiRegs
 * \page BMI423_api_bmi423_reg_get_head_gesture_setting_6 bmi423_head_motion_reg_get_head_gesture_setting_6
 * \code
 * int8_t bmi423_head_motion_reg_get_head_gesture_setting_6(uint16_t *t_param_tilt, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the minimum duration of motion required for tilt detection
 *
 * @param[out] t_param_tilt : Minimum duration of motion required for tilt detection
 * @param[in]  dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_head_gesture_setting_6(uint16_t *t_param_tilt, struct bmi423_dev *dev);

/*!
 * \ingroup bmi4x0ApiRegs
 * \page BMI423_api_bmi423_reg_set_head_gesture_setting_6 bmi423_head_motion_reg_set_head_gesture_setting_6
 * \code
 * int8_t bmi423_head_motion_reg_set_head_gesture_setting_6(const uint16_t t_param_tilt, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the minimum duration of motion required for tilt detection
 *
 * @param[in] t_param_tilt : Minimum duration of motion required for tilt detection
 * @param[in] dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_head_gesture_setting_6(const uint16_t t_param_tilt, struct bmi423_dev *dev);

/*!
 * \ingroup bmi4x0ApiRegs
 * \page BMI423_api_bmi423_reg_get_head_gesture_setting_7 bmi423_head_motion_reg_get_head_gesture_setting_7
 * \code
 * int8_t bmi423_head_motion_reg_get_head_gesture_setting_7(uint16_t *t_param_output, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the maximum duration of gesture persist
 *
 * @param[out] t_param_output : Maximum duration a confirmed head gesture output is held before being automatically cleared back to HG_GESTURE_NONE
 * @param[in]  dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_head_gesture_setting_7(uint16_t *t_param_output, struct bmi423_dev *dev);

/*!
 * \ingroup bmi4x0ApiRegs
 * \page BMI423_api_bmi423_reg_set_head_gesture_setting_7 bmi423_head_motion_reg_set_head_gesture_setting_7
 * \code
 * int8_t bmi423_head_motion_reg_set_head_gesture_setting_7(const uint16_t t_param_output, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the maximum duration of gesture persist
 *
 * @param[in] t_param_output : Maximum duration a confirmed head gesture output is held before being automatically cleared back to HG_GESTURE_NONE
 * @param[in] dev : Structure instance of BMI423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_head_gesture_setting_7(const uint16_t t_param_output, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_sc_offs_x_lsb bmi423_head_motion_reg_get_gyr_sc_offs_x_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_gyr_sc_offs_x_lsb(uint16_t *gyr_sc_offs_x_lsb_value, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the offset value obtained by gyroscope self-calibration on x-axis LSB
 *
 * @param[out] gyr_sc_offs_x_lsb_value : Offset value obtained by gyroscope self-calibration on x-axis LSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyr_sc_offs_x_lsb(uint16_t *gyr_sc_offs_x_lsb_value, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyr_sc_offs_x_lsb bmi423_head_motion_reg_set_gyr_sc_offs_x_lsb
 * \code
 * int8_t bmi423_head_motion_reg_set_gyr_sc_offs_x_lsb(const uint16_t gyr_sc_offs_x_lsb_value, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the offset value obtained by gyroscope self-calibration on x-axis LSB
 *
 * @param[in] gyr_sc_offs_x_lsb_value : Offset value obtained by gyroscope self-calibration on x-axis LSB
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyr_sc_offs_x_lsb(const uint16_t gyr_sc_offs_x_lsb_value, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_sc_offs_y_lsb bmi423_head_motion_reg_get_gyr_sc_offs_y_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_gyr_sc_offs_y_lsb(uint16_t *gyr_sc_offs_y_lsb_value, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the offset value obtained by gyroscope self-calibration on y-axis LSB
 *
 * @param[out] gyr_sc_offs_y_lsb_value : Offset value obtained by gyroscope self-calibration on y-axis LSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyr_sc_offs_y_lsb(uint16_t *gyr_sc_offs_y_lsb_value, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyr_sc_offs_y_lsb bmi423_head_motion_reg_set_gyr_sc_offs_y_lsb
 * \code
 * int8_t bmi423_head_motion_reg_set_gyr_sc_offs_y_lsb(const uint16_t gyr_sc_offs_y_lsb_value, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the offset value obtained by gyroscope self-calibration on y-axis LSB
 *
 * @param[in] gyr_sc_offs_y_lsb_value : Offset value obtained by gyroscope self-calibration on y-axis LSB
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyr_sc_offs_y_lsb(const uint16_t gyr_sc_offs_y_lsb_value, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_sc_offs_z_lsb bmi423_head_motion_reg_get_gyr_sc_offs_z_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_gyr_sc_offs_z_lsb(uint16_t *gyr_sc_offs_z_lsb_value, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the offset value obtained by gyroscope self-calibration on z-axis LSB
 *
 * @param[out] gyr_sc_offs_z_lsb_value : Offset value obtained by gyroscope self-calibration on z-axis LSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyr_sc_offs_z_lsb(uint16_t *gyr_sc_offs_z_lsb_value, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyr_sc_offs_z_lsb bmi423_head_motion_reg_set_gyr_sc_offs_z_lsb
 * \code
 * int8_t bmi423_head_motion_reg_set_gyr_sc_offs_z_lsb(const uint16_t gyr_sc_offs_z_lsb_value, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the offset value obtained by gyroscope self-calibration on z-axis LSB
 *
 * @param[in] gyr_sc_offs_z_lsb_value : Offset value obtained by gyroscope self-calibration on z-axis LSB
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyr_sc_offs_z_lsb(const uint16_t gyr_sc_offs_z_lsb_value, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_sc_offs_x_msb bmi423_head_motion_reg_get_gyr_sc_offs_x_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_gyr_sc_offs_x_msb(uint16_t *gyr_sc_offs_x_msb_value, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the offset value obtained by gyroscope self-calibration on x-axis MSB
 *
 * @param[out] gyr_sc_offs_x_msb_value : Offset value obtained by gyroscope self-calibration on x-axis MSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyr_sc_offs_x_msb(uint16_t *gyr_sc_offs_x_msb_value, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyr_sc_offs_x_msb bmi423_head_motion_reg_set_gyr_sc_offs_x_msb
 * \code
 * int8_t bmi423_head_motion_reg_set_gyr_sc_offs_x_msb(const uint16_t gyr_sc_offs_x_msb_value, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the offset value obtained by gyroscope self-calibration on x-axis MSB
 *
 * @param[in] gyr_sc_offs_x_msb_value : Offset value obtained by gyroscope self-calibration on x-axis MSB
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyr_sc_offs_x_msb(const uint16_t gyr_sc_offs_x_msb_value, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_sc_offs_y_msb bmi423_head_motion_reg_get_gyr_sc_offs_y_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_gyr_sc_offs_y_msb(uint16_t *gyr_sc_offs_y_msb_value, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the offset value obtained by gyroscope self-calibration on y-axis MSB
 *
 * @param[out] gyr_sc_offs_y_msb_value : Offset value obtained by gyroscope self-calibration on y-axis MSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyr_sc_offs_y_msb(uint16_t *gyr_sc_offs_y_msb_value, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyr_sc_offs_y_msb bmi423_head_motion_reg_set_gyr_sc_offs_y_msb
 * \code
 * int8_t bmi423_head_motion_reg_set_gyr_sc_offs_y_msb(const uint16_t gyr_sc_offs_y_msb_value, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the offset value obtained by gyroscope self-calibration on y-axis MSB
 *
 * @param[in] gyr_sc_offs_y_msb_value : Offset value obtained by gyroscope self-calibration on y-axis MSB
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyr_sc_offs_y_msb(const uint16_t gyr_sc_offs_y_msb_value, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_sc_offs_z_msb bmi423_head_motion_reg_get_gyr_sc_offs_z_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_gyr_sc_offs_z_msb(uint16_t *gyr_sc_offs_z_msb_value, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the offset value obtained by gyroscope self-calibration on z-axis MSB
 *
 * @param[out] gyr_sc_offs_z_msb_value : Offset value obtained by gyroscope self-calibration on z-axis MSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyr_sc_offs_z_msb(uint16_t *gyr_sc_offs_z_msb_value, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyr_sc_offs_z_msb bmi423_head_motion_reg_set_gyr_sc_offs_z_msb
 * \code
 * int8_t bmi423_head_motion_reg_set_gyr_sc_offs_z_msb(const uint16_t gyr_sc_offs_z_msb_value, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the offset value obtained by gyroscope self-calibration on z-axis MSB
 *
 * @param[in] gyr_sc_offs_z_msb_value : Offset value obtained by gyroscope self-calibration on z-axis MSB
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyr_sc_offs_z_msb(const uint16_t gyr_sc_offs_z_msb_value, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyro_offset_calib_1 bmi423_head_motion_reg_get_gyro_offset_calib_1
 * \code
 * int8_t bmi423_head_motion_reg_get_gyro_offset_calib_1(struct bmi423_gyro_offset_calib_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyro offset calibrator configuration
 *
 * @param[out] config : Structure instance of bmi423_gyro_offset_calib_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyro_offset_calib_1(struct bmi423_gyro_offset_calib_1 *config,
                                                      struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyro_offset_calib_1 bmi423_head_motion_reg_set_gyro_offset_calib_1
 * \code
 * int8_t bmi423_head_motion_reg_set_gyro_offset_calib_1(const struct bmi423_gyro_offset_calib_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyro offset calibrator configuration
 *
 * @param[in] config : Structure instance of bmi423_gyro_offset_calib_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyro_offset_calib_1(const struct bmi423_gyro_offset_calib_1 *config,
                                                      struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyro_offset_calib_2 bmi423_head_motion_reg_get_gyro_offset_calib_2
 * \code
 * int8_t bmi423_head_motion_reg_get_gyro_offset_calib_2(uint16_t *gyro_bias_update_max, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyro offset calibrator configuration
 *
 * @param[out] gyro_bias_update_max : Maximum step size for update of gyroscope bias
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyro_offset_calib_2(uint16_t *gyro_bias_update_max, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyro_offset_calib_2 bmi423_head_motion_reg_set_gyro_offset_calib_2
 * \code
 * int8_t bmi423_head_motion_reg_set_gyro_offset_calib_2(const uint16_t gyro_bias_update_max, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyro offset calibrator configuration
 *
 * @param[in] gyro_bias_update_max : Maximum step size for update of gyroscope bias
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyro_offset_calib_2(const uint16_t gyro_bias_update_max, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyro_offset_calib_3 bmi423_head_motion_reg_get_gyro_offset_calib_3
 * \code
 * int8_t bmi423_head_motion_reg_get_gyro_offset_calib_3(uint16_t *std_thres_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyro offset calibrator configuration
 *
 * @param[out] std_thres_1 : Standard deviation threshold 1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyro_offset_calib_3(uint16_t *std_thres_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyro_offset_calib_3 bmi423_head_motion_reg_set_gyro_offset_calib_3
 * \code
 * int8_t bmi423_head_motion_reg_set_gyro_offset_calib_3(const uint16_t std_thres_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyro offset calibrator configuration
 *
 * @param[in] std_thres_1 : Standard deviation threshold 1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyro_offset_calib_3(const uint16_t std_thres_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyro_offset_calib_4 bmi423_head_motion_reg_get_gyro_offset_calib_4
 * \code
 * int8_t bmi423_head_motion_reg_get_gyro_offset_calib_4(uint16_t *std_thres_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyro offset calibrator configuration
 *
 * @param[out] std_thres_2 : Standard deviation threshold 2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyro_offset_calib_4(uint16_t *std_thres_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyro_offset_calib_4 bmi423_head_motion_reg_set_gyro_offset_calib_4
 * \code
 * int8_t bmi423_head_motion_reg_set_gyro_offset_calib_4(const uint16_t std_thres_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyro offset calibrator configuration
 *
 * @param[in] std_thres_2 : Standard deviation threshold 2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyro_offset_calib_4(const uint16_t std_thres_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyro_offset_calib_5 bmi423_head_motion_reg_get_gyro_offset_calib_5
 * \code
 * int8_t bmi423_head_motion_reg_get_gyro_offset_calib_5(uint16_t *std_thres_3, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyro offset calibrator configuration
 *
 * @param[out] std_thres_3 : Standard deviation threshold 3
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyro_offset_calib_5(uint16_t *std_thres_3, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyro_offset_calib_5 bmi423_head_motion_reg_set_gyro_offset_calib_5
 * \code
 * int8_t bmi423_head_motion_reg_set_gyro_offset_calib_5(const uint16_t std_thres_3, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyro offset calibrator configuration
 *
 * @param[in] std_thres_3 : Standard deviation threshold 3
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyro_offset_calib_5(const uint16_t std_thres_3, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyro_offset_calib_6 bmi423_head_motion_reg_get_gyro_offset_calib_6
 * \code
 * int8_t bmi423_head_motion_reg_get_gyro_offset_calib_6(uint16_t *decay_filt_coeff_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyro offset calibrator configuration
 *
 * @param[out] decay_filt_coeff_1 : Coefficient for exponential smoothening filter
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyro_offset_calib_6(uint16_t *decay_filt_coeff_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyro_offset_calib_6 bmi423_head_motion_reg_set_gyro_offset_calib_6
 * \code
 * int8_t bmi423_head_motion_reg_set_gyro_offset_calib_6(const uint16_t decay_filt_coeff_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyro offset calibrator configuration
 *
 * @param[in] decay_filt_coeff_1 : Coefficient for exponential smoothening filter
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyro_offset_calib_6(const uint16_t decay_filt_coeff_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyro_offset_calib_7 bmi423_head_motion_reg_get_gyro_offset_calib_7
 * \code
 * int8_t bmi423_head_motion_reg_get_gyro_offset_calib_7(uint16_t *decay_filt_coeff_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyro offset calibrator configuration
 *
 * @param[out] decay_filt_coeff_2 : Smoothening coefficient for filtering
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyro_offset_calib_7(uint16_t *decay_filt_coeff_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyro_offset_calib_7 bmi423_head_motion_reg_set_gyro_offset_calib_7
 * \code
 * int8_t bmi423_head_motion_reg_set_gyro_offset_calib_7(const uint16_t decay_filt_coeff_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyro offset calibrator configuration
 *
 * @param[in] decay_filt_coeff_2 : Smoothening coefficient for filtering
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyro_offset_calib_7(const uint16_t decay_filt_coeff_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyro_offset_calib_8 bmi423_head_motion_reg_get_gyro_offset_calib_8
 * \code
 * int8_t bmi423_head_motion_reg_get_gyro_offset_calib_8(uint16_t *decay_filt_coeff_3, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyro offset calibrator configuration
 *
 * @param[out] decay_filt_coeff_3 : Smoothening coefficient for filtering
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyro_offset_calib_8(uint16_t *decay_filt_coeff_3, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyro_offset_calib_8 bmi423_head_motion_reg_set_gyro_offset_calib_8
 * \code
 * int8_t bmi423_head_motion_reg_set_gyro_offset_calib_8(const uint16_t decay_filt_coeff_3, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyro offset calibrator configuration
 *
 * @param[in] decay_filt_coeff_3 : Smoothening coefficient for filtering
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyro_offset_calib_8(const uint16_t decay_filt_coeff_3, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyro_offset_calib_9 bmi423_head_motion_reg_get_gyro_offset_calib_9
 * \code
 * int8_t bmi423_head_motion_reg_get_gyro_offset_calib_9(uint16_t *decay_filt_coeff_4, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyro offset calibrator configuration
 *
 * @param[out] decay_filt_coeff_4 : Smoothening coefficient for filtering
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_gyro_offset_calib_9(uint16_t *decay_filt_coeff_4, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_set_gyro_offset_calib_9 bmi423_head_motion_reg_set_gyro_offset_calib_9
 * \code
 * int8_t bmi423_head_motion_reg_set_gyro_offset_calib_9(const uint16_t decay_filt_coeff_4, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyro offset calibrator configuration
 *
 * @param[in] decay_filt_coeff_4 : Smoothening coefficient for filtering
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_set_gyro_offset_calib_9(const uint16_t decay_filt_coeff_4, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_out_x_lsb bmi423_head_motion_reg_get_hmc_out_x_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_out_x_lsb(uint16_t *quat_x_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the HMC Output Quaternion Vector X - LSB
 *
 * @param[out] quat_x_15_0 : HMC Output Quaternion Vector X - LSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_out_x_lsb(uint16_t *quat_x_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_out_x_msb bmi423_head_motion_reg_get_hmc_out_x_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_out_x_msb(uint16_t *quat_x_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the HMC Output Quaternion Vector X - MSB
 *
 * @param[out] quat_x_31_16 : HMC Output Quaternion Vector X - MSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_out_x_msb(uint16_t *quat_x_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_out_y_lsb bmi423_head_motion_reg_get_hmc_out_y_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_out_y_lsb(uint16_t *quat_y_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the HMC Output Quaternion Vector Y - LSB
 *
 * @param[out] quat_y_15_0 : HMC Output Quaternion Vector Y - LSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_out_y_lsb(uint16_t *quat_y_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_out_y_msb bmi423_head_motion_reg_get_hmc_out_y_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_out_y_msb(uint16_t *quat_y_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the HMC Output Quaternion Vector Y - MSB
 *
 * @param[out] quat_y_31_16 : HMC Output Quaternion Vector Y - MSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_out_y_msb(uint16_t *quat_y_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_out_z_lsb bmi423_head_motion_reg_get_hmc_out_z_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_out_z_lsb(uint16_t *quat_z_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the HMC Output Quaternion Vector Z - LSB
 *
 * @param[out] quat_z_15_0 : HMC Output Quaternion Vector Z - LSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_out_z_lsb(uint16_t *quat_z_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_out_z_msb bmi423_head_motion_reg_get_hmc_out_z_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_out_z_msb(uint16_t *quat_z_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the HMC Output Quaternion Vector Z - MSB
 *
 * @param[out] quat_z_31_16 : HMC Output Quaternion Vector Z - MSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_out_z_msb(uint16_t *quat_z_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_out_w_lsb bmi423_head_motion_reg_get_hmc_out_w_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_out_w_lsb(uint16_t *quat_w_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the HMC Output Quaternion Scalar W - LSB
 *
 * @param[out] quat_w_15_0 : HMC Output Quaternion Scalar W - LSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_out_w_lsb(uint16_t *quat_w_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hmc_out_w_msb bmi423_head_motion_reg_get_hmc_out_w_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_hmc_out_w_msb(uint16_t *quat_w_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the HMC Output Quaternion Scalar W - MSB
 *
 * @param[out] quat_w_31_16 : HMC Output Quaternion Scalar W - MSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_hmc_out_w_msb(uint16_t *quat_w_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_ho_out_x_lsb bmi423_head_motion_reg_get_ho_out_x_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_ho_out_x_lsb(uint16_t *quat_x_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Orientation Quaternion Vector X - LSB
 *
 * @param[out] quat_x_15_0 : Head Orientation Quaternion Vector X - LSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_ho_out_x_lsb(uint16_t *quat_x_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_ho_out_x_msb bmi423_head_motion_reg_get_ho_out_x_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_ho_out_x_msb(uint16_t *quat_x_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Orientation Quaternion Vector X - MSB
 *
 * @param[out] quat_x_31_16 : Head Orientation Quaternion Vector X - MSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_ho_out_x_msb(uint16_t *quat_x_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_ho_out_y_lsb bmi423_head_motion_reg_get_ho_out_y_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_ho_out_y_lsb(uint16_t *quat_y_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Orientation Quaternion Vector Y - LSB
 *
 * @param[out] quat_y_15_0 : Head Orientation Quaternion Vector Y - LSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_ho_out_y_lsb(uint16_t *quat_y_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_ho_out_y_msb bmi423_head_motion_reg_get_ho_out_y_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_ho_out_y_msb(uint16_t *quat_y_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Orientation Quaternion Vector Y - MSB
 *
 * @param[out] quat_y_31_16 : Head Orientation Quaternion Vector Y - MSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_ho_out_y_msb(uint16_t *quat_y_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_ho_out_z_lsb bmi423_head_motion_reg_get_ho_out_z_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_ho_out_z_lsb(uint16_t *quat_z_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Orientation Quaternion Vector Z - LSB
 *
 * @param[out] quat_z_15_0 : Head Orientation Quaternion Vector Z - LSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_ho_out_z_lsb(uint16_t *quat_z_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_ho_out_z_msb bmi423_head_motion_reg_get_ho_out_z_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_ho_out_z_msb(uint16_t *quat_z_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Orientation Quaternion Vector Z - MSB
 *
 * @param[out] quat_z_31_16 : Head Orientation Quaternion Vector Z - MSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_ho_out_z_msb(uint16_t *quat_z_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_ho_out_w_lsb bmi423_head_motion_reg_get_ho_out_w_lsb
 * \code
 * int8_t bmi423_head_motion_reg_get_ho_out_w_lsb(uint16_t *quat_w_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Orientation Quaternion Scalar W - LSB
 *
 * @param[out] quat_w_15_0 : Head Orientation Quaternion Scalar W - LSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_ho_out_w_lsb(uint16_t *quat_w_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_ho_out_w_msb bmi423_head_motion_reg_get_ho_out_w_msb
 * \code
 * int8_t bmi423_head_motion_reg_get_ho_out_w_msb(uint16_t *quat_w_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the head Orientation Quaternion Scalar W - MSB
 *
 * @param[out] quat_w_31_16 : Head Orientation Quaternion Scalar W - MSB
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_head_motion_reg_get_ho_out_w_msb(uint16_t *quat_w_31_16, struct bmi423_dev *dev);

#ifdef __cplusplus
}
#endif /* End of CPP guard */

#endif /*_BMI423_HEAD_MOTION_REG_H */