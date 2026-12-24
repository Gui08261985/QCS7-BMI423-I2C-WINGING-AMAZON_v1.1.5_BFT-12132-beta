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
* @file       bmi423_dma_reg.h
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
*
*/

#ifndef _BMI423_DMA_REG_H
#define _BMI423_DMA_REG_H

/*! CPP guard */
#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#include "bmi423_dma_common.h"

/******************************************************************************/
/***************** Structures for handling register content *******************/
/******************************************************************************/
/*! @brief Structure holding operating sample rates of generic interrupt features */
struct bmi423_feature_odr_1
{
    /*! Operating sample rate of Any-Motion feature */
    uint8_t rate_anymo;

    /*! Operating sample rate of No-Motion feature */
    uint8_t rate_nomo;

    /*! Operating sample rate of Low-G feature */
    uint8_t rate_lowg;

    /*! Operating sample rate of High-G feature */
    uint8_t rate_highg;

};

/*! @brief Structure holding execution sample rate of step counter, significant motion */
struct bmi423_feature_odr_2
{
    /*! Operating sample rate of step counter */
    uint8_t sc_sample_rate;

    /*! Operating sample rate of significant motion */
    uint8_t sigmo_sample_rate;

    /*! Operating sample rate of wrist wear wakeup */
    uint8_t www_sample_rate;

    /*! Operating sample rate of wrist gesture detector */
    uint8_t wgd_sample_rate;

};

/*! @brief Structure holding configuration of acceleration slope threshold,
 * axis enabling and evaluation condition between axis */
struct bmi423_gen_int_anymo_1
{
    /*! Minimum/maximum slope of acceleration signal
     * for interrupt detection based on selected motion criterion. */
    uint16_t slope_thres_anymo;

    /*! Logical evaluation condition between enabled
     * axis status */
    uint8_t comb_sel_anymo;

    /*! Enabling of axis for any-motion
     * detection */
    uint8_t axis_sel_anymo;

};

/*! @brief Structure holding configuration for hysteresis of acceleration
 * slope, motion criterion selection and reference update mode selection. */
struct bmi423_gen_int_anymo_2
{
    /*! Hysteresis for the slope of the acceleration
     * signal */
    uint16_t hysteresis_anymo;

    /*! Selection of motion criterion */
    uint8_t criterion_sel_anymo;

    /*! Mode of the acceleration reference update. */
    uint8_t acc_ref_up_anymo;

};

/*! @brief Structure holding configuration of timing related parameters for
 * detection of any-motion events by generic interrupt */
struct bmi423_gen_int_anymo_3
{
    /*! Minimum duration for which the selected
     * criterion is true for interrupt detection. */
    uint16_t duration_anymo;

    /*! Wait time for clearing the event after
     * condition evaluates false */
    uint8_t wait_time_anymo;

};

/*! @brief Structure holding configuration of acceleration slope threshold,
 * axis enabling and evaluation condition between axis */
struct bmi423_gen_int_nomo_1
{
    /*! Minimum/maximum slope of acceleration signal
     * for interrupt detection based on selected motion criterion. */
    uint16_t slope_thres_nomo;

    /*! Logical evaluation condition between enabled
     * axis status */
    uint8_t comb_sel_nomo;

    /*! Enabling of axis for no-motion
     * detection */
    uint8_t axis_sel_nomo;

};

/*! @brief Structure holding configuration for hysteresis of acceleration
 * slope, motion criterion selection and reference update mode selection. */
struct bmi423_gen_int_nomo_2
{
    /*! Hysteresis for the slope of the acceleration
     * signal */
    uint16_t hysteresis_nomo;

    /*! Selection of motion criterion */
    uint8_t criterion_sel_nomo;

    /*! Mode of the acceleration reference update. */
    uint8_t acc_ref_up_nomo;

};

/*! @brief Structure holding configuration of timing related parameters for
 * detection of no-motion events by generic interrupt */
struct bmi423_gen_int_nomo_3
{
    /*! Minimum duration for which the selected
     * criterion is true for interrupt detection. */
    uint16_t duration_nomo;

    /*! Wait time for clearing the event after
     * condition evaluates false */
    uint8_t wait_time_nomo;

};

/*! @brief Structure holding configuration of acceleration slope threshold,
 * axis enabling and evaluation condition between axis */
struct bmi423_gen_int_lowg_1
{
    /*! Minimum/maximum slope of acceleration signal
     * for interrupt detection based on selected motion criterion. */
    uint16_t slope_thres_lowg;

    /*! Logical evaluation condition between enabled
     * axis status */
    uint8_t comb_sel_lowg;

    /*! Enabling of axis for low-g
     * detection */
    uint8_t axis_sel_lowg;

};

/*! @brief Structure holding configuration for hysteresis of acceleration
 * slope, motion criterion selection and reference update mode selection. */
struct bmi423_gen_int_lowg_2
{
    /*! Hysteresis for the slope of the acceleration
     * signal */
    uint16_t hysteresis_lowg;

    /*! Selection of motion criterion */
    uint8_t criterion_sel_lowg;

    /*! Mode of the acceleration reference update. */
    uint8_t acc_ref_up_lowg;

};

/*! @brief Structure holding configuration of timing related parameters for
 * detection of low-g events by generic interrupt */
struct bmi423_gen_int_lowg_3
{
    /*! Minimum duration for which the selected
     * criterion is true for interrupt detection. */
    uint16_t duration_lowg;

    /*! Wait time for clearing the event after
     * condition evaluates false */
    uint8_t wait_time_lowg;

};

/*! @brief Structure holding configuration of acceleration slope threshold,
 * axis enabling and evaluation condition between axis */
struct bmi423_gen_int_highg_1
{
    /*! Minimum/maximum slope of acceleration signal
     * for interrupt detection based on selected motion criterion. */
    uint16_t slope_thres_highg;

    /*! Logical evaluation condition between enabled
     * axis status */
    uint8_t comb_sel_highg;

    /*! Enabling of axis for high-g
     * detection */
    uint8_t axis_sel_highg;

};

/*! @brief Structure holding configuration for hysteresis of acceleration
 * slope, motion criterion selection and reference update mode selection. */
struct bmi423_gen_int_highg_2
{
    /*! Hysteresis for the slope of the acceleration
     * signal */
    uint16_t hysteresis_highg;

    /*! Selection of motion criterion */
    uint8_t criterion_sel_highg;

    /*! Mode of the acceleration reference update. */
    uint8_t acc_ref_up_highg;

};

/*! @brief Structure holding configuration of timing related parameters for
 * detection of high-g events by generic interrupt */
struct bmi423_gen_int_highg_3
{
    /*! Minimum duration for which the selected
     * criterion is true for interrupt detection. */
    uint16_t duration_highg;

    /*! Wait time for clearing the event after
     * condition evaluates false */
    uint8_t wait_time_highg;

};

/*! @brief Structure holding selection of the tap detection axis, gesture
 * reporting approach, detection mode */
struct bmi423_tap_detector_1
{
    /*! Dominant sensing axis of accelerometer
     * along which tap gesture is performed */
    uint8_t axis_sel;

    /*! Perform gesture confirmation with wait time
     * set by max_gesture_dur */
    uint8_t wait_for_timeout;

    /*! Maximum number of threshold crossing expected
     * around a tap */
    uint8_t max_peaks_for_tap;

    /*! Mode for detection of tap gesture. Default
     * value = Normal. In stable position of device, to improve
     * detection accuracy, sensitive mode can be used. Under noisy
     * scenarios, the false detection can be suppressed with Robust mode */
    uint8_t mode;

};

/*! @brief Structure holding tap detector setting */
struct bmi423_tap_detector_2
{
    /*! Minimum threshold for peak resulting from the
     * tap */
    uint16_t tap_peak_thres;

    /*! Maximum duration from first tap within the
     * second and/or third tap is expected to happen */
    uint8_t max_gesture_dur;

};

/*! @brief Structure holding tap detector setting */
struct bmi423_tap_detector_3
{
    /*! Maximum duration between positive and negative
     * peaks to tap */
    uint8_t max_dur_between_peaks;

    /*! Maximum duration for which tap impact is
     * observed */
    uint8_t tap_shock_settling_dur;

    /*! Mimimum duration between two
     * consecutive tap impact */
    uint8_t min_quiet_dur_between_taps;

    /*! Minimum quiet duration between two gestures */
    uint8_t quiet_time_after_gesture;

};

/*! @brief Structure holding configuration for step counter
 * watermark interrupt, restart of step counting and filter customization */
struct bmi423_step_counter_1
{
    /*! Selection of step counter level for watermark interrupt. An interrupt will be
     * triggered every time there is step count increment by watermark level from last event.
     * If 0, the interrupt is disabled. */
    uint16_t sc_wm_level;

    /*! Reset the step count. Auto cleared after reset. */
    uint8_t reset_counter;

    /*! Selection of customized filter coefficient for step detection and counting */
    uint8_t is_custom_filter;

};

/*! @brief Structure holding configuration of step buffer size, filter
 * cascading
 * and step counter increment factor */
struct bmi423_step_counter_8
{
    /*! Minimum number of consecutive steps to be
     * detected for updating step count */
    uint8_t step_buffer_size;

    /*! Enable or disable cascading of
     * filters */
    uint8_t filter_cascade_enabled;

    /*! Scale factor for the step count to
     * handle overcounting to undercounting */
    uint16_t step_counter_increment;

    /*! Enable or disable detection of half step */
    uint8_t en_half_step;

};

/*! @brief Structure holding configuration of minimum duration between
 * two consecutive steps while walking and running */
struct bmi423_step_counter_9
{
    /*! Minimum duration between
     * two consecutive steps while walking */
    uint8_t peak_duration_min_walking;

    /*! Minimum duration between
     * two consecutive steps while running */
    uint8_t peak_duration_min_running;

};

/*! @brief Structure holding configuration for activity detection */
struct bmi423_step_counter_10
{
    /*! Ratio of acceleration magnitude variance
     * during running to walking */
    uint8_t activity_detection_factor;

    /*! Acceleration magnitude variance threshold
     * for activity classification */
    uint16_t activity_detection_thres;

};

/*! @brief Structure holding configuration for time sparsity
 * of step occurance */
struct bmi423_step_counter_11
{
    /*! Maximum duration between two
     * consecutive step occurance */
    uint8_t step_duration_max;

    /*! Maximum duration since last step
     * where next step shall be detected to add missed step, if any */
    uint8_t step_duration_window;

};

/*! @brief Structure holding configuration for post-processing of
 * detected step for step count */
struct bmi423_step_counter_12
{
    /*! Enable or disable post-processing
     * for duration between steps */
    uint8_t en_step_dur_pp;

    /*! Scale factor for mean step duration
     * for step processing */
    uint8_t step_dur_thres;

    /*! Enable or disable post-processing
     * of step based on mean crossing */
    uint8_t en_mcr_pp;

    /*! Threshold for number of mean
     * crossings between two consecutive steps */
    uint8_t mcr_thres;

};

/*! @brief Structure holding size of the segment for detection of
 * significant motion */
struct bmi423_significant_motion_1
{
    /*! Size of the segment for detection of
     * significant motion of the device */
    uint16_t segment_size;

    /*! Number of segments to analyze for detection of
     * significant motion of the device. When configured as 0, minimum segment count of 1 is assumed. */
    uint8_t segment_count;

};

/*! @brief Structure holding configuration of minimum value of peak to peak
 * acceleration magnitude and mean crossing rate */
struct bmi423_significant_motion_2
{
    /*! Minimum value of the peak to peak acceleration
     * magnitude */
    uint16_t p2p_min;

    /*! Minimum number of mean crossing per second in
     * acceleration magnitude */
    uint8_t mcr_min;

};

/*! @brief Structure holding configuration of maximum value of peak to peak
 * acceleration magnitude and mean crossing rate */
struct bmi423_significant_motion_3
{
    /*! Maximum value of the peak to peak acceleration
     * magnitude */
    uint16_t p2p_max;

    /*! Maximum number of mean crossing per second in
     * acceleration magnitude */
    uint8_t mcr_max;

};

/*! @brief Structure holding maximum tilt angle for focus pose in portrait direction */
struct bmi423_wrist_wear_wakeup_1
{
    /*! Sine of the maximum allowed backward tilt angle in portrait down direction of the device,
     * when it is in focus position (i.e. user is able to comfortably look at the dial of wear device). */
    uint8_t angle_portrait_down;

    /*! Sine of the maximum allowed forward tilt angle in portrait up direction of the device,
     * when it is in focus position (i.e. user is able to comfortably look at the dial of wear device) */
    uint8_t angle_portrait_up;

};

/*! @brief Structure holding maximum tilt angle for focus pose in landscape direction */
struct bmi423_wrist_wear_wakeup_2
{
    /*! Sine of the maximum allowed tilt angle in landscape right direction of the device,
     * when it is in focus position (i.e. user is able to comfortably look at the dial of wear device). */
    uint8_t angle_landscape_right;

    /*! Sine of the maximum allowed tilt angle in landscape left direction of the device,
     * when it is in focus position (i.e. user is able to comfortably look at the dial of wear device). */
    uint8_t angle_landscape_left;

};

/*! @brief Structure holding configuration register for minimum durations in gesture classification */
struct bmi423_wrist_wear_wakeup_5
{
    /*! Minimum duration the arm is expected to be in motion while a performing gesture */
    uint8_t min_dur_in_motion;

    /*! Minimum duration the device has to remain at a position to be considered as static */
    uint8_t min_dur_static;

};

/*! @brief Structure holding configuration for activation of wrist wear drop detection and stretch and pull down usecase
 * */
struct bmi423_wrist_wear_wakeup_6
{
    /*! Enable/disable wrist wear drop detection */
    uint8_t enable_drop;

    /*! Enable/disable detection of stretch ad pull down use case */
    uint8_t enable_arm_stretch_pulldown;

};

/*! @brief Structure holding settings for voice activity detection */
struct bmi423_vad_1
{
    /*! Selection of channel for detection of voice activity */
    uint8_t en_vad_chnl;

    /*! Classification mode for voice activity */
    uint8_t cls_mode;

};

/*! @brief Structure holding configurations for the accelerometer self-test */
struct bmi423_acc_st
{
    /*! Number of samples (at 1600 Hz) to measure for each polarity of BITE excitation. Number of samples =
     * 4*2^samples_to_meas. */
    uint8_t samples_to_meas;

    /*! Number of samples to wait before measuring data during accel self test, Wait-Time in s = (2^samples_to_settle) /
     * 1600Hz. Default value is 3. */
    uint8_t samples_to_settle;

    /*! Enable signal integrity check after accelerometer self-test. */
    uint8_t en_sig_int_valid;

    /*! Threshold for signal integrity check after accelerometer self-test. Range = 0 to 7. Value = (0.0034 + 0.004*x^2)
     * g. */
    uint8_t sig_int_thres;

};

/*! @brief Structure holding accelerometer offset error estimation configurations */
struct bmi423_acc_offs_est_1
{
    /*! Number of 50Hz accelerometer samples that are averaged to estimate the offset.
     * Number of samples = 2^samples_to_measure.
     * Default value of field is 3 which means 8 samples will be averaged. */
    uint8_t samples_to_measure;

    /*! Number of samples to wait before measuring data during accel offset error estimation. Wait-Time in s =
     * (2^samples_to_settle) / 50Hz. Default value is 2. */
    uint8_t samples_to_settle;

    /*! Enable signal integrity check for accelerometer offset error estimation. */
    uint8_t en_sig_int_valid;

    /*! Threshold for signal integrity check after accelerometer offset error estimation.
     * Range = 0 to 7. Value = (0.001 + 0.004*x^2) g */
    uint8_t sig_int_thres;

    /*! Update user offset registers with estimated offset
     * values after feature completion */
    uint8_t apply_corr;

    /*! Accelerometer offset error estimation must only be executed when the device is still and one axis is parallel to
     * the gravitation vector.
     * This axis can be either aligned with gravitational vector or in the opposite direction of the gravitational
     * vector.
     * Device will not warn the user if the device is not static or an axis is not parallel to the gravitational vector. */
    uint8_t axis_1g;

};

/*! @brief Structure holding configuration register 1 for the gyroscope self-test */
struct bmi423_gyr_st_conf_1
{
    /*! Number of gyroscope samples averaged (at ~171Hz) during gyroscope self-test for one polarity =
     * 8*2^samples_to_measure. */
    uint8_t samples_to_measure;

    /*! Number of samples to wait before measuring data during gyroscope self-test. Wait-Time in s =
     * (2^samples_to_settle) / ~171Hz. Default value is 4. */
    uint8_t samples_to_settle;

    /*! Enable signal integrity check for gyroscope self-test. */
    uint8_t en_sig_int_valid;

    /*! Threshold for signal integrity check after gyroscope self-test. Range = 0 to 7. Value = (0.125 + 0.2015*x^2) dps
     * */
    uint8_t sig_int_thres;

};

/*! @brief Structure holding configuration register 2 for the gyroscope self-test */
struct bmi423_gyr_st_conf_2
{
    /*! Enable accelerometer based motion detection during gyroscope self-test. */
    uint8_t en_motion_detect;

    /*! Maximum acceptable acceleration change between two accelerometer samples. Range = 0 to 31. Value = 3mg + 0.6212 *
     * thres ^ 2. */
    uint8_t motion_detect_thres;

};

/*! @brief Structure holding gyroscope offset error estimation configurations */
struct bmi423_gyr_offs_est_1
{
    /*! Number of gyroscope samples (at 1600 Hz) averaged during gyroscope offset error estimation =
     * 64*2^samples_to_measure. */
    uint8_t samples_to_measure;

    /*! Number of samples to wait before measuring data during gyroscope offset error estimation. Wait-Time in s =
     * (2^samples_to_settle) / 1600Hz. Default value is 4. */
    uint8_t samples_to_settle;

    /*! Enable signal integrity check for gyroscope offset error estimation. */
    uint8_t en_sig_int_valid;

    /*! Threshold for signal integrity check after gyroscope offset error estimation. Range = 0 to 7. Value = (0.184 +
     * 0.2*x^2) dps */
    uint8_t sig_int_thres;

    /*! Update user offset registers with estimated offset
     * values after feature completion */
    uint8_t apply_corr;

};

/*! @brief Structure holding gyroscope offset error estimation configurations */
struct bmi423_gyr_offs_est_2
{
    /*! Enable accelerometer based motion detection during gyroscope offset error estimation. */
    uint8_t en_motion_detect;

    /*! Maximum acceptable acceleration change between two accelerometer samples. Range = 0 to 31. Value = 3mg + 0.6212 *
     * thres ^ 2. */
    uint8_t motion_detect_thres;

};

/*! @brief Structure holding self-test (accelerometer and gyroscope) results */
struct bmi423_st_result
{
    /*! Self-test result of accelerometer X-axis */
    uint8_t acc_sens_x_ok;

    /*! Self-test result of accelerometer Y-axis */
    uint8_t acc_sens_y_ok;

    /*! Self-test result of accelerometer Z-axis */
    uint8_t acc_sens_z_ok;

    /*! Self-test result of gyroscope X-axis */
    uint8_t gyr_sens_x_ok;

    /*! Self-test result of gyroscope Y-axis */
    uint8_t gyr_sens_y_ok;

    /*! Self-test result of gyroscope Z-axis */
    uint8_t gyr_sens_z_ok;

    /*! Self-test result of gyroscope drive */
    uint8_t gyr_drive_ok;

    /*! Self-test of accelerometer successful */
    uint8_t acc_st_ok;

    /*! Self-test of gyroscope successful */
    uint8_t gyr_st_ok;

};

/*! @brief Structure holding describes axis map settings */
struct bmi423_axis_map
{
    /*! Map accelerometer and gyroscope axis to desired axis exchange in the form new_axis=old_axis */
    uint8_t axis_ex;

    /*! Invert the x axis of accelerometer and gyroscope */
    uint8_t invert_x;

    /*! Invert the y axis of accelerometer and gyroscope */
    uint8_t invert_y;

    /*! Invert the z axis of accelerometer and gyroscope */
    uint8_t invert_z;

};

/******************************************************************************/
/********************** Function prototype declarations ***********************/
/******************************************************************************/

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_general_settings bmi423_reg_get_general_settings
 * \code
 * int8_t bmi423_reg_get_general_settings(uint8_t *opt_sw_pwr_save_en, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration parameters common across all features
 *
 * @param[out] opt_sw_pwr_save_en : Enable optimal power saving option in SW, applicable only in LPM/ULPM
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_general_settings(uint8_t *opt_sw_pwr_save_en, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_general_settings bmi423_reg_get_general_settings
 * \code
 * int8_t bmi423_reg_set_general_settings(const uint8_t opt_sw_pwr_save_en, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration parameters common across all features
 *
 * @param[in] opt_sw_pwr_save_en : Enable optimal power saving option in SW, applicable only in LPM/ULPM
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_general_settings(const uint8_t opt_sw_pwr_save_en, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_odr_1 bmi423_reg_get_feature_odr_1
 * \code
 * int8_t bmi423_reg_get_feature_odr_1(struct bmi423_feature_odr_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the operating sample rates of generic interrupt features
 *
 * @param[out] config : Structure instance of bmi423_feature_odr_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_feature_odr_1(struct bmi423_feature_odr_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_odr_1 bmi423_reg_get_feature_odr_1
 * \code
 * int8_t bmi423_reg_set_feature_odr_1(const struct bmi423_feature_odr_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the operating sample rates of generic interrupt features
 *
 * @param[in] config : Structure instance of bmi423_feature_odr_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_feature_odr_1(const struct bmi423_feature_odr_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_odr_2 bmi423_reg_get_feature_odr_2
 * \code
 * int8_t bmi423_reg_get_feature_odr_2(struct bmi423_feature_odr_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the execution sample rate of step counter, significant motion
 *
 * @param[out] config : Structure instance of bmi423_feature_odr_2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_feature_odr_2(struct bmi423_feature_odr_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_odr_2 bmi423_reg_get_feature_odr_2
 * \code
 * int8_t bmi423_reg_set_feature_odr_2(const struct bmi423_feature_odr_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the execution sample rate of step counter, significant motion
 *
 * @param[in] config : Structure instance of bmi423_feature_odr_2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_feature_odr_2(const struct bmi423_feature_odr_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_1 bmi423_reg_get_gen_int_anymo_1
 * \code
 * int8_t bmi423_reg_get_gen_int_anymo_1(struct bmi423_gen_int_anymo_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 *
 * @param[out] config : Structure instance of bmi423_gen_int_anymo_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_anymo_1(struct bmi423_gen_int_anymo_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_1 bmi423_reg_get_gen_int_anymo_1
 * \code
 * int8_t bmi423_reg_set_gen_int_anymo_1(const struct bmi423_gen_int_anymo_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 *
 * @param[in] config : Structure instance of bmi423_gen_int_anymo_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_anymo_1(const struct bmi423_gen_int_anymo_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_2 bmi423_reg_get_gen_int_anymo_2
 * \code
 * int8_t bmi423_reg_get_gen_int_anymo_2(struct bmi423_gen_int_anymo_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 *
 * @param[out] config : Structure instance of bmi423_gen_int_anymo_2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_anymo_2(struct bmi423_gen_int_anymo_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_2 bmi423_reg_get_gen_int_anymo_2
 * \code
 * int8_t bmi423_reg_set_gen_int_anymo_2(const struct bmi423_gen_int_anymo_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 *
 * @param[in] config : Structure instance of bmi423_gen_int_anymo_2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_anymo_2(const struct bmi423_gen_int_anymo_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_3 bmi423_reg_get_gen_int_anymo_3
 * \code
 * int8_t bmi423_reg_get_gen_int_anymo_3(struct bmi423_gen_int_anymo_3 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of timing related parameters for
 *          detection of any-motion events by generic interrupt
 *
 * @param[out] config : Structure instance of bmi423_gen_int_anymo_3
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_anymo_3(struct bmi423_gen_int_anymo_3 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_3 bmi423_reg_get_gen_int_anymo_3
 * \code
 * int8_t bmi423_reg_set_gen_int_anymo_3(const struct bmi423_gen_int_anymo_3 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of timing related parameters for
 *          detection of any-motion events by generic interrupt
 *
 * @param[in] config : Structure instance of bmi423_gen_int_anymo_3
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_anymo_3(const struct bmi423_gen_int_anymo_3 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_4 bmi423_reg_get_gen_int_anymo_4
 * \code
 * int8_t bmi423_reg_get_gen_int_anymo_4(uint16_t *quiet_time_anymo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for quiet time between interrupts
 *
 * @param[out] quiet_time_anymo : Quiet time after an interrupt where no
 *          additional interrupts are detected
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_anymo_4(uint16_t *quiet_time_anymo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_4 bmi423_reg_get_gen_int_anymo_4
 * \code
 * int8_t bmi423_reg_set_gen_int_anymo_4(const uint16_t quiet_time_anymo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for quiet time between interrupts
 *
 * @param[in] quiet_time_anymo : Quiet time after an interrupt where no
 *          additional interrupts are detected
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_anymo_4(const uint16_t quiet_time_anymo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_5 bmi423_reg_get_gen_int_anymo_5
 * \code
 * int8_t bmi423_reg_get_gen_int_anymo_5(uint16_t *ref_acc_x_anymo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the manually set acceleration signal reference for
 *          x-axis
 *
 * @param[out] ref_acc_x_anymo : Reference acceleration signal for x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_anymo_5(uint16_t *ref_acc_x_anymo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_5 bmi423_reg_get_gen_int_anymo_5
 * \code
 * int8_t bmi423_reg_set_gen_int_anymo_5(const uint16_t ref_acc_x_anymo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the manually set acceleration signal reference for
 *          x-axis
 *
 * @param[in] ref_acc_x_anymo : Reference acceleration signal for x-axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_anymo_5(const uint16_t ref_acc_x_anymo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_6 bmi423_reg_get_gen_int_anymo_6
 * \code
 * int8_t bmi423_reg_get_gen_int_anymo_6(uint16_t *ref_acc_y_anymo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the manually set acceleration signal reference for
 *          y-axis
 *
 * @param[out] ref_acc_y_anymo : Reference acceleration signal for y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_anymo_6(uint16_t *ref_acc_y_anymo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_6 bmi423_reg_get_gen_int_anymo_6
 * \code
 * int8_t bmi423_reg_set_gen_int_anymo_6(const uint16_t ref_acc_y_anymo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the manually set acceleration signal reference for
 *          y-axis
 *
 * @param[in] ref_acc_y_anymo : Reference acceleration signal for y-axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_anymo_6(const uint16_t ref_acc_y_anymo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_7 bmi423_reg_get_gen_int_anymo_7
 * \code
 * int8_t bmi423_reg_get_gen_int_anymo_7(uint16_t *ref_acc_z_anymo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the manually set acceleration signal reference for
 *          z-axis
 *
 * @param[out] ref_acc_z_anymo : Reference acceleration signal for z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_anymo_7(uint16_t *ref_acc_z_anymo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_anymo_7 bmi423_reg_get_gen_int_anymo_7
 * \code
 * int8_t bmi423_reg_set_gen_int_anymo_7(const uint16_t ref_acc_z_anymo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the manually set acceleration signal reference for
 *          z-axis
 *
 * @param[in] ref_acc_z_anymo : Reference acceleration signal for z-axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_anymo_7(const uint16_t ref_acc_z_anymo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_1 bmi423_reg_get_gen_int_nomo_1
 * \code
 * int8_t bmi423_reg_get_gen_int_nomo_1(struct bmi423_gen_int_nomo_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 *
 * @param[out] config : Structure instance of bmi423_gen_int_nomo_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_nomo_1(struct bmi423_gen_int_nomo_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_1 bmi423_reg_get_gen_int_nomo_1
 * \code
 * int8_t bmi423_reg_set_gen_int_nomo_1(const struct bmi423_gen_int_nomo_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 *
 * @param[in] config : Structure instance of bmi423_gen_int_nomo_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_nomo_1(const struct bmi423_gen_int_nomo_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_2 bmi423_reg_get_gen_int_nomo_2
 * \code
 * int8_t bmi423_reg_get_gen_int_nomo_2(struct bmi423_gen_int_nomo_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 *
 * @param[out] config : Structure instance of bmi423_gen_int_nomo_2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_nomo_2(struct bmi423_gen_int_nomo_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_2 bmi423_reg_get_gen_int_nomo_2
 * \code
 * int8_t bmi423_reg_set_gen_int_nomo_2(const struct bmi423_gen_int_nomo_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 *
 * @param[in] config : Structure instance of bmi423_gen_int_nomo_2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_nomo_2(const struct bmi423_gen_int_nomo_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_3 bmi423_reg_get_gen_int_nomo_3
 * \code
 * int8_t bmi423_reg_get_gen_int_nomo_3(struct bmi423_gen_int_nomo_3 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of timing related parameters for
 *          detection of no-motion events by generic interrupt
 *
 * @param[out] config : Structure instance of bmi423_gen_int_nomo_3
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_nomo_3(struct bmi423_gen_int_nomo_3 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_3 bmi423_reg_get_gen_int_nomo_3
 * \code
 * int8_t bmi423_reg_set_gen_int_nomo_3(const struct bmi423_gen_int_nomo_3 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of timing related parameters for
 *          detection of no-motion events by generic interrupt
 *
 * @param[in] config : Structure instance of bmi423_gen_int_nomo_3
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_nomo_3(const struct bmi423_gen_int_nomo_3 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_4 bmi423_reg_get_gen_int_nomo_4
 * \code
 * int8_t bmi423_reg_get_gen_int_nomo_4(uint16_t *quiet_time_nomo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for quiet time between interrupts
 *
 * @param[out] quiet_time_nomo : Quiet time after an interrupt where no
 *          additional interrupts are detected
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_nomo_4(uint16_t *quiet_time_nomo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_4 bmi423_reg_get_gen_int_nomo_4
 * \code
 * int8_t bmi423_reg_set_gen_int_nomo_4(const uint16_t quiet_time_nomo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for quiet time between interrupts
 *
 * @param[in] quiet_time_nomo : Quiet time after an interrupt where no
 *          additional interrupts are detected
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_nomo_4(const uint16_t quiet_time_nomo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_5 bmi423_reg_get_gen_int_nomo_5
 * \code
 * int8_t bmi423_reg_get_gen_int_nomo_5(uint16_t *ref_acc_x_nomo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the manually set acceleration signal reference for
 *          x-axis
 *
 * @param[out] ref_acc_x_nomo : Reference acceleration signal for x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_nomo_5(uint16_t *ref_acc_x_nomo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_5 bmi423_reg_get_gen_int_nomo_5
 * \code
 * int8_t bmi423_reg_set_gen_int_nomo_5(const uint16_t ref_acc_x_nomo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the manually set acceleration signal reference for
 *          x-axis
 *
 * @param[in] ref_acc_x_nomo : Reference acceleration signal for x-axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_nomo_5(const uint16_t ref_acc_x_nomo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_6 bmi423_reg_get_gen_int_nomo_6
 * \code
 * int8_t bmi423_reg_get_gen_int_nomo_6(uint16_t *ref_acc_y_nomo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the manually set acceleration signal reference for
 *          y-axis
 *
 * @param[out] ref_acc_y_nomo : Reference acceleration signal for y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_nomo_6(uint16_t *ref_acc_y_nomo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_6 bmi423_reg_get_gen_int_nomo_6
 * \code
 * int8_t bmi423_reg_set_gen_int_nomo_6(const uint16_t ref_acc_y_nomo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the manually set acceleration signal reference for
 *          y-axis
 *
 * @param[in] ref_acc_y_nomo : Reference acceleration signal for y-axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_nomo_6(const uint16_t ref_acc_y_nomo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_7 bmi423_reg_get_gen_int_nomo_7
 * \code
 * int8_t bmi423_reg_get_gen_int_nomo_7(uint16_t *ref_acc_z_nomo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the manually set acceleration signal reference for
 *          z-axis
 *
 * @param[out] ref_acc_z_nomo : Reference acceleration signal for z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_nomo_7(uint16_t *ref_acc_z_nomo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_nomo_7 bmi423_reg_get_gen_int_nomo_7
 * \code
 * int8_t bmi423_reg_set_gen_int_nomo_7(const uint16_t ref_acc_z_nomo, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the manually set acceleration signal reference for
 *          z-axis
 *
 * @param[in] ref_acc_z_nomo : Reference acceleration signal for z-axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_nomo_7(const uint16_t ref_acc_z_nomo, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_1 bmi423_reg_get_gen_int_lowg_1
 * \code
 * int8_t bmi423_reg_get_gen_int_lowg_1(struct bmi423_gen_int_lowg_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 *
 * @param[out] config : Structure instance of bmi423_gen_int_lowg_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_lowg_1(struct bmi423_gen_int_lowg_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_1 bmi423_reg_get_gen_int_lowg_1
 * \code
 * int8_t bmi423_reg_set_gen_int_lowg_1(const struct bmi423_gen_int_lowg_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 *
 * @param[in] config : Structure instance of bmi423_gen_int_lowg_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_lowg_1(const struct bmi423_gen_int_lowg_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_2 bmi423_reg_get_gen_int_lowg_2
 * \code
 * int8_t bmi423_reg_get_gen_int_lowg_2(struct bmi423_gen_int_lowg_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 *
 * @param[out] config : Structure instance of bmi423_gen_int_lowg_2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_lowg_2(struct bmi423_gen_int_lowg_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_2 bmi423_reg_get_gen_int_lowg_2
 * \code
 * int8_t bmi423_reg_set_gen_int_lowg_2(const struct bmi423_gen_int_lowg_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 *
 * @param[in] config : Structure instance of bmi423_gen_int_lowg_2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_lowg_2(const struct bmi423_gen_int_lowg_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_3 bmi423_reg_get_gen_int_lowg_3
 * \code
 * int8_t bmi423_reg_get_gen_int_lowg_3(struct bmi423_gen_int_lowg_3 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of timing related parameters for
 *          detection of low-g events by generic interrupt
 *
 * @param[out] config : Structure instance of bmi423_gen_int_lowg_3
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_lowg_3(struct bmi423_gen_int_lowg_3 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_3 bmi423_reg_get_gen_int_lowg_3
 * \code
 * int8_t bmi423_reg_set_gen_int_lowg_3(const struct bmi423_gen_int_lowg_3 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of timing related parameters for
 *          detection of low-g events by generic interrupt
 *
 * @param[in] config : Structure instance of bmi423_gen_int_lowg_3
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_lowg_3(const struct bmi423_gen_int_lowg_3 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_4 bmi423_reg_get_gen_int_lowg_4
 * \code
 * int8_t bmi423_reg_get_gen_int_lowg_4(uint16_t *quiet_time_lowg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for quiet time between interrupts
 *
 * @param[out] quiet_time_lowg : Quiet time after an interrupt where no
 *          additional interrupts are detected
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_lowg_4(uint16_t *quiet_time_lowg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_4 bmi423_reg_get_gen_int_lowg_4
 * \code
 * int8_t bmi423_reg_set_gen_int_lowg_4(const uint16_t quiet_time_lowg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for quiet time between interrupts
 *
 * @param[in] quiet_time_lowg : Quiet time after an interrupt where no
 *          additional interrupts are detected
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_lowg_4(const uint16_t quiet_time_lowg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_5 bmi423_reg_get_gen_int_lowg_5
 * \code
 * int8_t bmi423_reg_get_gen_int_lowg_5(uint16_t *ref_acc_x_lowg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the manually set acceleration signal reference for
 *          x-axis
 *
 * @param[out] ref_acc_x_lowg : Reference acceleration signal for x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_lowg_5(uint16_t *ref_acc_x_lowg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_5 bmi423_reg_get_gen_int_lowg_5
 * \code
 * int8_t bmi423_reg_set_gen_int_lowg_5(const uint16_t ref_acc_x_lowg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the manually set acceleration signal reference for
 *          x-axis
 *
 * @param[in] ref_acc_x_lowg : Reference acceleration signal for x-axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_lowg_5(const uint16_t ref_acc_x_lowg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_6 bmi423_reg_get_gen_int_lowg_6
 * \code
 * int8_t bmi423_reg_get_gen_int_lowg_6(uint16_t *ref_acc_y_lowg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the manually set acceleration signal reference for
 *          y-axis
 *
 * @param[out] ref_acc_y_lowg : Reference acceleration signal for y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_lowg_6(uint16_t *ref_acc_y_lowg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_6 bmi423_reg_get_gen_int_lowg_6
 * \code
 * int8_t bmi423_reg_set_gen_int_lowg_6(const uint16_t ref_acc_y_lowg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the manually set acceleration signal reference for
 *          y-axis
 *
 * @param[in] ref_acc_y_lowg : Reference acceleration signal for y-axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_lowg_6(const uint16_t ref_acc_y_lowg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_7 bmi423_reg_get_gen_int_lowg_7
 * \code
 * int8_t bmi423_reg_get_gen_int_lowg_7(uint16_t *ref_acc_z_lowg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the manually set acceleration signal reference for
 *          z-axis
 *
 * @param[out] ref_acc_z_lowg : Reference acceleration signal for z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_lowg_7(uint16_t *ref_acc_z_lowg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_lowg_7 bmi423_reg_get_gen_int_lowg_7
 * \code
 * int8_t bmi423_reg_set_gen_int_lowg_7(const uint16_t ref_acc_z_lowg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the manually set acceleration signal reference for
 *          z-axis
 *
 * @param[in] ref_acc_z_lowg : Reference acceleration signal for z-axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_lowg_7(const uint16_t ref_acc_z_lowg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_1 bmi423_reg_get_gen_int_highg_1
 * \code
 * int8_t bmi423_reg_get_gen_int_highg_1(struct bmi423_gen_int_highg_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 *
 * @param[out] config : Structure instance of bmi423_gen_int_highg_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_highg_1(struct bmi423_gen_int_highg_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_1 bmi423_reg_get_gen_int_highg_1
 * \code
 * int8_t bmi423_reg_set_gen_int_highg_1(const struct bmi423_gen_int_highg_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 *
 * @param[in] config : Structure instance of bmi423_gen_int_highg_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_highg_1(const struct bmi423_gen_int_highg_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_2 bmi423_reg_get_gen_int_highg_2
 * \code
 * int8_t bmi423_reg_get_gen_int_highg_2(struct bmi423_gen_int_highg_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 *
 * @param[out] config : Structure instance of bmi423_gen_int_highg_2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_highg_2(struct bmi423_gen_int_highg_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_2 bmi423_reg_get_gen_int_highg_2
 * \code
 * int8_t bmi423_reg_set_gen_int_highg_2(const struct bmi423_gen_int_highg_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 *
 * @param[in] config : Structure instance of bmi423_gen_int_highg_2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_highg_2(const struct bmi423_gen_int_highg_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_3 bmi423_reg_get_gen_int_highg_3
 * \code
 * int8_t bmi423_reg_get_gen_int_highg_3(struct bmi423_gen_int_highg_3 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of timing related parameters for
 *          detection of high-g events by generic interrupt
 *
 * @param[out] config : Structure instance of bmi423_gen_int_highg_3
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_highg_3(struct bmi423_gen_int_highg_3 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_3 bmi423_reg_get_gen_int_highg_3
 * \code
 * int8_t bmi423_reg_set_gen_int_highg_3(const struct bmi423_gen_int_highg_3 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of timing related parameters for
 *          detection of high-g events by generic interrupt
 *
 * @param[in] config : Structure instance of bmi423_gen_int_highg_3
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_highg_3(const struct bmi423_gen_int_highg_3 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_4 bmi423_reg_get_gen_int_highg_4
 * \code
 * int8_t bmi423_reg_get_gen_int_highg_4(uint16_t *quiet_time_highg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for quiet time between interrupts
 *
 * @param[out] quiet_time_highg : Quiet time after an interrupt where no
 *          additional interrupts are detected
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_highg_4(uint16_t *quiet_time_highg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_4 bmi423_reg_get_gen_int_highg_4
 * \code
 * int8_t bmi423_reg_set_gen_int_highg_4(const uint16_t quiet_time_highg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for quiet time between interrupts
 *
 * @param[in] quiet_time_highg : Quiet time after an interrupt where no
 *          additional interrupts are detected
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_highg_4(const uint16_t quiet_time_highg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_5 bmi423_reg_get_gen_int_highg_5
 * \code
 * int8_t bmi423_reg_get_gen_int_highg_5(uint16_t *ref_acc_x_highg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the manually set acceleration signal reference for
 *          x-axis
 *
 * @param[out] ref_acc_x_highg : Reference acceleration signal for x-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_highg_5(uint16_t *ref_acc_x_highg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_5 bmi423_reg_get_gen_int_highg_5
 * \code
 * int8_t bmi423_reg_set_gen_int_highg_5(const uint16_t ref_acc_x_highg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the manually set acceleration signal reference for
 *          x-axis
 *
 * @param[in] ref_acc_x_highg : Reference acceleration signal for x-axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_highg_5(const uint16_t ref_acc_x_highg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_6 bmi423_reg_get_gen_int_highg_6
 * \code
 * int8_t bmi423_reg_get_gen_int_highg_6(uint16_t *ref_acc_y_highg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the manually set acceleration signal reference for
 *          y-axis
 *
 * @param[out] ref_acc_y_highg : Reference acceleration signal for y-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_highg_6(uint16_t *ref_acc_y_highg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_6 bmi423_reg_get_gen_int_highg_6
 * \code
 * int8_t bmi423_reg_set_gen_int_highg_6(const uint16_t ref_acc_y_highg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the manually set acceleration signal reference for
 *          y-axis
 *
 * @param[in] ref_acc_y_highg : Reference acceleration signal for y-axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_highg_6(const uint16_t ref_acc_y_highg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_7 bmi423_reg_get_gen_int_highg_7
 * \code
 * int8_t bmi423_reg_get_gen_int_highg_7(uint16_t *ref_acc_z_highg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the manually set acceleration signal reference for
 *          z-axis
 *
 * @param[out] ref_acc_z_highg : Reference acceleration signal for z-axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gen_int_highg_7(uint16_t *ref_acc_z_highg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gen_int_highg_7 bmi423_reg_get_gen_int_highg_7
 * \code
 * int8_t bmi423_reg_set_gen_int_highg_7(const uint16_t ref_acc_z_highg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the manually set acceleration signal reference for
 *          z-axis
 *
 * @param[in] ref_acc_z_highg : Reference acceleration signal for z-axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gen_int_highg_7(const uint16_t ref_acc_z_highg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_tap_detector_1 bmi423_reg_get_tap_detector_1
 * \code
 * int8_t bmi423_reg_get_tap_detector_1(struct bmi423_tap_detector_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the selection of the tap detection axis, gesture
 *          reporting approach, detection mode
 *
 * @param[out] config : Structure instance of bmi423_tap_detector_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_tap_detector_1(struct bmi423_tap_detector_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_tap_detector_1 bmi423_reg_get_tap_detector_1
 * \code
 * int8_t bmi423_reg_set_tap_detector_1(const struct bmi423_tap_detector_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the selection of the tap detection axis, gesture
 *          reporting approach, detection mode
 *
 * @param[in] config : Structure instance of bmi423_tap_detector_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_tap_detector_1(const struct bmi423_tap_detector_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_tap_detector_2 bmi423_reg_get_tap_detector_2
 * \code
 * int8_t bmi423_reg_get_tap_detector_2(struct bmi423_tap_detector_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the tap detector setting
 *
 * @param[out] config : Structure instance of bmi423_tap_detector_2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_tap_detector_2(struct bmi423_tap_detector_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_tap_detector_2 bmi423_reg_get_tap_detector_2
 * \code
 * int8_t bmi423_reg_set_tap_detector_2(const struct bmi423_tap_detector_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the tap detector setting
 *
 * @param[in] config : Structure instance of bmi423_tap_detector_2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_tap_detector_2(const struct bmi423_tap_detector_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_tap_detector_3 bmi423_reg_get_tap_detector_3
 * \code
 * int8_t bmi423_reg_get_tap_detector_3(struct bmi423_tap_detector_3 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the tap detector setting
 *
 * @param[out] config : Structure instance of bmi423_tap_detector_3
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_tap_detector_3(struct bmi423_tap_detector_3 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_tap_detector_3 bmi423_reg_get_tap_detector_3
 * \code
 * int8_t bmi423_reg_set_tap_detector_3(const struct bmi423_tap_detector_3 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the tap detector setting
 *
 * @param[in] config : Structure instance of bmi423_tap_detector_3
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_tap_detector_3(const struct bmi423_tap_detector_3 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_1 bmi423_reg_get_step_counter_1
 * \code
 * int8_t bmi423_reg_get_step_counter_1(struct bmi423_step_counter_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for step counter
 *          watermark interrupt, restart of step counting and filter customization
 *
 * @param[out] config : Structure instance of bmi423_step_counter_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_1(struct bmi423_step_counter_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_1 bmi423_reg_get_step_counter_1
 * \code
 * int8_t bmi423_reg_set_step_counter_1(const struct bmi423_step_counter_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for step counter
 *          watermark interrupt, restart of step counting and filter customization
 *
 * @param[in] config : Structure instance of bmi423_step_counter_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_1(const struct bmi423_step_counter_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_2 bmi423_reg_get_step_counter_2
 * \code
 * int8_t bmi423_reg_get_step_counter_2(uint16_t *envelope_up_thres, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the threshold for upper peak
 *          of acceleration magnitude for step detection
 *
 * @param[out] envelope_up_thres : Threshold for upper peak
 *          of acceleration magnitude for step detection
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_2(uint16_t *envelope_up_thres, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_2 bmi423_reg_get_step_counter_2
 * \code
 * int8_t bmi423_reg_set_step_counter_2(const uint16_t envelope_up_thres, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the threshold for upper peak
 *          of acceleration magnitude for step detection
 *
 * @param[in] envelope_up_thres : Threshold for upper peak
 *          of acceleration magnitude for step detection
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_2(const uint16_t envelope_up_thres, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_3 bmi423_reg_get_step_counter_3
 * \code
 * int8_t bmi423_reg_get_step_counter_3(uint16_t *envelope_up_decay_coeff, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the adaptive upper peak threshold decay
 *          coefficient
 *
 * @param[out] envelope_up_decay_coeff : Adaptive upper peak threshold decay
 *          coefficient
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_3(uint16_t *envelope_up_decay_coeff, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_3 bmi423_reg_get_step_counter_3
 * \code
 * int8_t bmi423_reg_set_step_counter_3(const uint16_t envelope_up_decay_coeff, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the adaptive upper peak threshold decay
 *          coefficient
 *
 * @param[in] envelope_up_decay_coeff : Adaptive upper peak threshold decay
 *          coefficient
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_3(const uint16_t envelope_up_decay_coeff, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_4 bmi423_reg_get_step_counter_4
 * \code
 * int8_t bmi423_reg_get_step_counter_4(uint16_t *envelope_down_thres, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the threshold for lower peak
 *          of acceleration magnitude for step detection
 *
 * @param[out] envelope_down_thres : Threshold for lower peak
 *          of acceleration magnitude for step detection
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_4(uint16_t *envelope_down_thres, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_4 bmi423_reg_get_step_counter_4
 * \code
 * int8_t bmi423_reg_set_step_counter_4(const uint16_t envelope_down_thres, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the threshold for lower peak
 *          of acceleration magnitude for step detection
 *
 * @param[in] envelope_down_thres : Threshold for lower peak
 *          of acceleration magnitude for step detection
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_4(const uint16_t envelope_down_thres, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_5 bmi423_reg_get_step_counter_5
 * \code
 * int8_t bmi423_reg_get_step_counter_5(uint16_t *envelope_down_decay_coeff, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the adaptive lower peak threshold decay
 *          coefficient
 *
 * @param[out] envelope_down_decay_coeff : Adaptive lower peak threshold decay
 *          coefficient
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_5(uint16_t *envelope_down_decay_coeff, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_5 bmi423_reg_get_step_counter_5
 * \code
 * int8_t bmi423_reg_set_step_counter_5(const uint16_t envelope_down_decay_coeff, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the adaptive lower peak threshold decay
 *          coefficient
 *
 * @param[in] envelope_down_decay_coeff : Adaptive lower peak threshold decay
 *          coefficient
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_5(const uint16_t envelope_down_decay_coeff, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_6 bmi423_reg_get_step_counter_6
 * \code
 * int8_t bmi423_reg_get_step_counter_6(uint16_t *acc_mean_decay_coeff, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the exponential smoothing filter coefficient for
 *          computing
 *          mean of acceleration magnitude
 *
 * @param[out] acc_mean_decay_coeff : Exponential smoothing filter coefficient for
 *          computing
 *          mean of acceleration magnitude
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_6(uint16_t *acc_mean_decay_coeff, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_6 bmi423_reg_get_step_counter_6
 * \code
 * int8_t bmi423_reg_set_step_counter_6(const uint16_t acc_mean_decay_coeff, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the exponential smoothing filter coefficient for
 *          computing
 *          mean of acceleration magnitude
 *
 * @param[in] acc_mean_decay_coeff : Exponential smoothing filter coefficient for
 *          computing
 *          mean of acceleration magnitude
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_6(const uint16_t acc_mean_decay_coeff, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_7 bmi423_reg_get_step_counter_7
 * \code
 * int8_t bmi423_reg_get_step_counter_7(uint16_t *step_dur_mean_decay_coeff, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the exponential smoothing filter coefficient for
 *          computing mean duration between steps
 *
 * @param[out] step_dur_mean_decay_coeff : Exponential smoothing filter coefficient for
 *          computing mean duration between steps
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_7(uint16_t *step_dur_mean_decay_coeff, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_7 bmi423_reg_get_step_counter_7
 * \code
 * int8_t bmi423_reg_set_step_counter_7(const uint16_t step_dur_mean_decay_coeff, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the exponential smoothing filter coefficient for
 *          computing mean duration between steps
 *
 * @param[in] step_dur_mean_decay_coeff : Exponential smoothing filter coefficient for
 *          computing mean duration between steps
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_7(const uint16_t step_dur_mean_decay_coeff, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_8 bmi423_reg_get_step_counter_8
 * \code
 * int8_t bmi423_reg_get_step_counter_8(struct bmi423_step_counter_8 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of step buffer size, filter
 *          cascading
 *          and step counter increment factor
 *
 * @param[out] config : Structure instance of bmi423_step_counter_8
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_8(struct bmi423_step_counter_8 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_8 bmi423_reg_get_step_counter_8
 * \code
 * int8_t bmi423_reg_set_step_counter_8(const struct bmi423_step_counter_8 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of step buffer size, filter
 *          cascading
 *          and step counter increment factor
 *
 * @param[in] config : Structure instance of bmi423_step_counter_8
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_8(const struct bmi423_step_counter_8 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_9 bmi423_reg_get_step_counter_9
 * \code
 * int8_t bmi423_reg_get_step_counter_9(struct bmi423_step_counter_9 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of minimum duration between
 *          two consecutive steps while walking and running
 *
 * @param[out] config : Structure instance of bmi423_step_counter_9
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_9(struct bmi423_step_counter_9 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_9 bmi423_reg_get_step_counter_9
 * \code
 * int8_t bmi423_reg_set_step_counter_9(const struct bmi423_step_counter_9 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of minimum duration between
 *          two consecutive steps while walking and running
 *
 * @param[in] config : Structure instance of bmi423_step_counter_9
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_9(const struct bmi423_step_counter_9 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_10 bmi423_reg_get_step_counter_10
 * \code
 * int8_t bmi423_reg_get_step_counter_10(struct bmi423_step_counter_10 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for activity detection
 *
 * @param[out] config : Structure instance of bmi423_step_counter_10
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_10(struct bmi423_step_counter_10 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_10 bmi423_reg_get_step_counter_10
 * \code
 * int8_t bmi423_reg_set_step_counter_10(const struct bmi423_step_counter_10 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for activity detection
 *
 * @param[in] config : Structure instance of bmi423_step_counter_10
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_10(const struct bmi423_step_counter_10 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_11 bmi423_reg_get_step_counter_11
 * \code
 * int8_t bmi423_reg_get_step_counter_11(struct bmi423_step_counter_11 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for time sparsity
 *          of step occurance
 *
 * @param[out] config : Structure instance of bmi423_step_counter_11
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_11(struct bmi423_step_counter_11 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_11 bmi423_reg_get_step_counter_11
 * \code
 * int8_t bmi423_reg_set_step_counter_11(const struct bmi423_step_counter_11 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for time sparsity
 *          of step occurance
 *
 * @param[in] config : Structure instance of bmi423_step_counter_11
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_11(const struct bmi423_step_counter_11 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_12 bmi423_reg_get_step_counter_12
 * \code
 * int8_t bmi423_reg_get_step_counter_12(struct bmi423_step_counter_12 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for post-processing of
 *          detected step for step count
 *
 * @param[out] config : Structure instance of bmi423_step_counter_12
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_12(struct bmi423_step_counter_12 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_12 bmi423_reg_get_step_counter_12
 * \code
 * int8_t bmi423_reg_set_step_counter_12(const struct bmi423_step_counter_12 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for post-processing of
 *          detected step for step count
 *
 * @param[in] config : Structure instance of bmi423_step_counter_12
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_12(const struct bmi423_step_counter_12 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_13 bmi423_reg_get_step_counter_13
 * \code
 * int8_t bmi423_reg_get_step_counter_13(uint16_t *config_param_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the config parameter register
 *
 * @param[out] config_param_1 : config parameter 1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_13(uint16_t *config_param_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_13 bmi423_reg_get_step_counter_13
 * \code
 * int8_t bmi423_reg_set_step_counter_13(const uint16_t config_param_1, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the config parameter register
 *
 * @param[in] config_param_1 : config parameter 1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_13(const uint16_t config_param_1, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_14 bmi423_reg_get_step_counter_14
 * \code
 * int8_t bmi423_reg_get_step_counter_14(uint16_t *config_param_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the config parameter register
 *
 * @param[out] config_param_2 : config parameter 2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_14(uint16_t *config_param_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_14 bmi423_reg_get_step_counter_14
 * \code
 * int8_t bmi423_reg_set_step_counter_14(const uint16_t config_param_2, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the config parameter register
 *
 * @param[in] config_param_2 : config parameter 2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_14(const uint16_t config_param_2, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_15 bmi423_reg_get_step_counter_15
 * \code
 * int8_t bmi423_reg_get_step_counter_15(uint16_t *config_param_3, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the config parameter register
 *
 * @param[out] config_param_3 : config parameter 3
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_15(uint16_t *config_param_3, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_15 bmi423_reg_get_step_counter_15
 * \code
 * int8_t bmi423_reg_set_step_counter_15(const uint16_t config_param_3, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the config parameter register
 *
 * @param[in] config_param_3 : config parameter 3
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_15(const uint16_t config_param_3, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_16 bmi423_reg_get_step_counter_16
 * \code
 * int8_t bmi423_reg_get_step_counter_16(uint16_t *config_param_4, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the config parameter register
 *
 * @param[out] config_param_4 : config parameter 4
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_16(uint16_t *config_param_4, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_16 bmi423_reg_get_step_counter_16
 * \code
 * int8_t bmi423_reg_set_step_counter_16(const uint16_t config_param_4, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the config parameter register
 *
 * @param[in] config_param_4 : config parameter 4
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_16(const uint16_t config_param_4, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_17 bmi423_reg_get_step_counter_17
 * \code
 * int8_t bmi423_reg_get_step_counter_17(uint16_t *config_param_5, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the config parameter register
 *
 * @param[out] config_param_5 : config parameter 5
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_17(uint16_t *config_param_5, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_17 bmi423_reg_get_step_counter_17
 * \code
 * int8_t bmi423_reg_set_step_counter_17(const uint16_t config_param_5, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the config parameter register
 *
 * @param[in] config_param_5 : config parameter 5
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_17(const uint16_t config_param_5, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_18 bmi423_reg_get_step_counter_18
 * \code
 * int8_t bmi423_reg_get_step_counter_18(uint16_t *config_param_6, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the config parameter register
 *
 * @param[out] config_param_6 : config parameter 5
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_step_counter_18(uint16_t *config_param_6, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_step_counter_18 bmi423_reg_get_step_counter_18
 * \code
 * int8_t bmi423_reg_set_step_counter_18(const uint16_t config_param_6, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the config parameter register
 *
 * @param[in] config_param_6 : config parameter 5
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_step_counter_18(const uint16_t config_param_6, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_significant_motion_1 bmi423_reg_get_significant_motion_1
 * \code
 * int8_t bmi423_reg_get_significant_motion_1(struct bmi423_significant_motion_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the size of the segment for detection of
 *          significant motion
 *
 * @param[out] config : Structure instance of bmi423_significant_motion_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_significant_motion_1(struct bmi423_significant_motion_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_significant_motion_1 bmi423_reg_get_significant_motion_1
 * \code
 * int8_t bmi423_reg_set_significant_motion_1(const struct bmi423_significant_motion_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the size of the segment for detection of
 *          significant motion
 *
 * @param[in] config : Structure instance of bmi423_significant_motion_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_significant_motion_1(const struct bmi423_significant_motion_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_significant_motion_2 bmi423_reg_get_significant_motion_2
 * \code
 * int8_t bmi423_reg_get_significant_motion_2(struct bmi423_significant_motion_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of minimum value of peak to peak
 *          acceleration magnitude and mean crossing rate
 *
 * @param[out] config : Structure instance of bmi423_significant_motion_2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_significant_motion_2(struct bmi423_significant_motion_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_significant_motion_2 bmi423_reg_get_significant_motion_2
 * \code
 * int8_t bmi423_reg_set_significant_motion_2(const struct bmi423_significant_motion_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of minimum value of peak to peak
 *          acceleration magnitude and mean crossing rate
 *
 * @param[in] config : Structure instance of bmi423_significant_motion_2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_significant_motion_2(const struct bmi423_significant_motion_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_significant_motion_3 bmi423_reg_get_significant_motion_3
 * \code
 * int8_t bmi423_reg_get_significant_motion_3(struct bmi423_significant_motion_3 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of maximum value of peak to peak
 *          acceleration magnitude and mean crossing rate
 *
 * @param[out] config : Structure instance of bmi423_significant_motion_3
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_significant_motion_3(struct bmi423_significant_motion_3 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_significant_motion_3 bmi423_reg_get_significant_motion_3
 * \code
 * int8_t bmi423_reg_set_significant_motion_3(const struct bmi423_significant_motion_3 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of maximum value of peak to peak
 *          acceleration magnitude and mean crossing rate
 *
 * @param[in] config : Structure instance of bmi423_significant_motion_3
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_significant_motion_3(const struct bmi423_significant_motion_3 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_1 bmi423_reg_get_wrist_gesture_detector_1
 * \code
 * int8_t bmi423_reg_get_wrist_gesture_detector_1(uint16_t *min_flick_peak_y_threshold, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for Setting 1
 *
 * @param[out] min_flick_peak_y_threshold : Minimum flick peak threshold for Y axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_gesture_detector_1(uint16_t *min_flick_peak_y_threshold, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_1 bmi423_reg_get_wrist_gesture_detector_1
 * \code
 * int8_t bmi423_reg_set_wrist_gesture_detector_1(const uint16_t min_flick_peak_y_threshold, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for Setting 1
 *
 * @param[in] min_flick_peak_y_threshold : Minimum flick peak threshold for Y axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_gesture_detector_1(const uint16_t min_flick_peak_y_threshold, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_2 bmi423_reg_get_wrist_gesture_detector_2
 * \code
 * int8_t bmi423_reg_get_wrist_gesture_detector_2(uint16_t *min_flick_peak_z_threshold, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for Setting 2
 *
 * @param[out] min_flick_peak_z_threshold : Minimum flick peak threshold for Z axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_gesture_detector_2(uint16_t *min_flick_peak_z_threshold, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_2 bmi423_reg_get_wrist_gesture_detector_2
 * \code
 * int8_t bmi423_reg_set_wrist_gesture_detector_2(const uint16_t min_flick_peak_z_threshold, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for Setting 2
 *
 * @param[in] min_flick_peak_z_threshold : Minimum flick peak threshold for Z axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_gesture_detector_2(const uint16_t min_flick_peak_z_threshold, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_3 bmi423_reg_get_wrist_gesture_detector_3
 * \code
 * int8_t bmi423_reg_get_wrist_gesture_detector_3(uint16_t *gravity_bound_x_neg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for Setting 3
 *
 * @param[out] gravity_bound_x_neg : Gravity boundary limit for negative X axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_gesture_detector_3(uint16_t *gravity_bound_x_neg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_3 bmi423_reg_get_wrist_gesture_detector_3
 * \code
 * int8_t bmi423_reg_set_wrist_gesture_detector_3(const uint16_t gravity_bound_x_neg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for Setting 3
 *
 * @param[in] gravity_bound_x_neg : Gravity boundary limit for negative X axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_gesture_detector_3(const uint16_t gravity_bound_x_neg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_4 bmi423_reg_get_wrist_gesture_detector_4
 * \code
 * int8_t bmi423_reg_get_wrist_gesture_detector_4(uint16_t *gravity_bound_x_pos, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for Setting 4
 *
 * @param[out] gravity_bound_x_pos : Gravity boundary limit for positive X axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_gesture_detector_4(uint16_t *gravity_bound_x_pos, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_4 bmi423_reg_get_wrist_gesture_detector_4
 * \code
 * int8_t bmi423_reg_set_wrist_gesture_detector_4(const uint16_t gravity_bound_x_pos, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for Setting 4
 *
 * @param[in] gravity_bound_x_pos : Gravity boundary limit for positive X axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_gesture_detector_4(const uint16_t gravity_bound_x_pos, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_5 bmi423_reg_get_wrist_gesture_detector_5
 * \code
 * int8_t bmi423_reg_get_wrist_gesture_detector_5(uint16_t *gravity_bound_y_neg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for Setting 5
 *
 * @param[out] gravity_bound_y_neg : Gravity boundary limit for negative Y axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_gesture_detector_5(uint16_t *gravity_bound_y_neg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_5 bmi423_reg_get_wrist_gesture_detector_5
 * \code
 * int8_t bmi423_reg_set_wrist_gesture_detector_5(const uint16_t gravity_bound_y_neg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for Setting 5
 *
 * @param[in] gravity_bound_y_neg : Gravity boundary limit for negative Y axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_gesture_detector_5(const uint16_t gravity_bound_y_neg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_6 bmi423_reg_get_wrist_gesture_detector_6
 * \code
 * int8_t bmi423_reg_get_wrist_gesture_detector_6(uint16_t *gravity_bound_z_neg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for Setting 6
 *
 * @param[out] gravity_bound_z_neg : Gravity boundary limit for negative Z axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_gesture_detector_6(uint16_t *gravity_bound_z_neg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_6 bmi423_reg_get_wrist_gesture_detector_6
 * \code
 * int8_t bmi423_reg_set_wrist_gesture_detector_6(const uint16_t gravity_bound_z_neg, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for Setting 6
 *
 * @param[in] gravity_bound_z_neg : Gravity boundary limit for negative Z axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_gesture_detector_6(const uint16_t gravity_bound_z_neg, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_7 bmi423_reg_get_wrist_gesture_detector_7
 * \code
 * int8_t bmi423_reg_get_wrist_gesture_detector_7(uint16_t *max_duration_jiggle_peaks, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for Setting 7
 *
 * @param[out] max_duration_jiggle_peaks : Maximum allowed time between two signal peaks to classify as jiggle gesture.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_gesture_detector_7(uint16_t *max_duration_jiggle_peaks, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_7 bmi423_reg_get_wrist_gesture_detector_7
 * \code
 * int8_t bmi423_reg_set_wrist_gesture_detector_7(const uint16_t max_duration_jiggle_peaks, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for Setting 7
 *
 * @param[in] max_duration_jiggle_peaks : Maximum allowed time between two signal peaks to classify as jiggle gesture.
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_gesture_detector_7(const uint16_t max_duration_jiggle_peaks, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_8 bmi423_reg_get_wrist_gesture_detector_8
 * \code
 * int8_t bmi423_reg_get_wrist_gesture_detector_8(uint8_t *device_wear_position, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for Setting 8
 *
 * @param[out] device_wear_position : Device wearing position
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_gesture_detector_8(uint8_t *device_wear_position, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_gesture_detector_8 bmi423_reg_get_wrist_gesture_detector_8
 * \code
 * int8_t bmi423_reg_set_wrist_gesture_detector_8(const uint8_t device_wear_position, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for Setting 8
 *
 * @param[in] device_wear_position : Device wearing position
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_gesture_detector_8(const uint8_t device_wear_position, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_wear_wakeup_1 bmi423_reg_get_wrist_wear_wakeup_1
 * \code
 * int8_t bmi423_reg_get_wrist_wear_wakeup_1(struct bmi423_wrist_wear_wakeup_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the maximum tilt angle for focus pose in portrait direction
 *
 * @param[out] config : Structure instance of bmi423_wrist_wear_wakeup_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_wear_wakeup_1(struct bmi423_wrist_wear_wakeup_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_wear_wakeup_1 bmi423_reg_get_wrist_wear_wakeup_1
 * \code
 * int8_t bmi423_reg_set_wrist_wear_wakeup_1(const struct bmi423_wrist_wear_wakeup_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the maximum tilt angle for focus pose in portrait direction
 *
 * @param[in] config : Structure instance of bmi423_wrist_wear_wakeup_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_wear_wakeup_1(const struct bmi423_wrist_wear_wakeup_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_wear_wakeup_2 bmi423_reg_get_wrist_wear_wakeup_2
 * \code
 * int8_t bmi423_reg_get_wrist_wear_wakeup_2(struct bmi423_wrist_wear_wakeup_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the maximum tilt angle for focus pose in landscape direction
 *
 * @param[out] config : Structure instance of bmi423_wrist_wear_wakeup_2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_wear_wakeup_2(struct bmi423_wrist_wear_wakeup_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_wear_wakeup_2 bmi423_reg_get_wrist_wear_wakeup_2
 * \code
 * int8_t bmi423_reg_set_wrist_wear_wakeup_2(const struct bmi423_wrist_wear_wakeup_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the maximum tilt angle for focus pose in landscape direction
 *
 * @param[in] config : Structure instance of bmi423_wrist_wear_wakeup_2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_wear_wakeup_2(const struct bmi423_wrist_wear_wakeup_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_wear_wakeup_3 bmi423_reg_get_wrist_wear_wakeup_3
 * \code
 * int8_t bmi423_reg_get_wrist_wear_wakeup_3(uint16_t *min_angle_non_focus_pose, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for minimum change of orientation angle for gesture detection in non-focus pose
 *
 * @param[out] min_angle_non_focus_pose : Cosine of minimum expected angle change of the device when moving from non-focus to focus
 *          position
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_wear_wakeup_3(uint16_t *min_angle_non_focus_pose, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_wear_wakeup_3 bmi423_reg_get_wrist_wear_wakeup_3
 * \code
 * int8_t bmi423_reg_set_wrist_wear_wakeup_3(const uint16_t min_angle_non_focus_pose, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for minimum change of orientation angle for gesture detection in non-focus pose
 *
 * @param[in] min_angle_non_focus_pose : Cosine of minimum expected angle change of the device when moving from non-focus to focus
 *          position
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_wear_wakeup_3(const uint16_t min_angle_non_focus_pose, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_wear_wakeup_4 bmi423_reg_get_wrist_wear_wakeup_4
 * \code
 * int8_t bmi423_reg_get_wrist_wear_wakeup_4(uint16_t *min_angle_focus_pose, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for minimum change of orientation angle for gesture detection in focus pose
 *
 * @param[out] min_angle_focus_pose : Cosine of minimum expected angle change of the device when moving within focus position.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_wear_wakeup_4(uint16_t *min_angle_focus_pose, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_wear_wakeup_4 bmi423_reg_get_wrist_wear_wakeup_4
 * \code
 * int8_t bmi423_reg_set_wrist_wear_wakeup_4(const uint16_t min_angle_focus_pose, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for minimum change of orientation angle for gesture detection in focus pose
 *
 * @param[in] min_angle_focus_pose : Cosine of minimum expected angle change of the device when moving within focus position.
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_wear_wakeup_4(const uint16_t min_angle_focus_pose, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_wear_wakeup_5 bmi423_reg_get_wrist_wear_wakeup_5
 * \code
 * int8_t bmi423_reg_get_wrist_wear_wakeup_5(struct bmi423_wrist_wear_wakeup_5 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration register for minimum durations in gesture classification
 *
 * @param[out] config : Structure instance of bmi423_wrist_wear_wakeup_5
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_wear_wakeup_5(struct bmi423_wrist_wear_wakeup_5 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_wear_wakeup_5 bmi423_reg_get_wrist_wear_wakeup_5
 * \code
 * int8_t bmi423_reg_set_wrist_wear_wakeup_5(const struct bmi423_wrist_wear_wakeup_5 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration register for minimum durations in gesture classification
 *
 * @param[in] config : Structure instance of bmi423_wrist_wear_wakeup_5
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_wear_wakeup_5(const struct bmi423_wrist_wear_wakeup_5 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_wear_wakeup_6 bmi423_reg_get_wrist_wear_wakeup_6
 * \code
 * int8_t bmi423_reg_get_wrist_wear_wakeup_6(struct bmi423_wrist_wear_wakeup_6 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for activation of wrist wear drop detection and stretch and pull down usecase
 *
 * @param[out] config : Structure instance of bmi423_wrist_wear_wakeup_6
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_wrist_wear_wakeup_6(struct bmi423_wrist_wear_wakeup_6 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_wrist_wear_wakeup_6 bmi423_reg_get_wrist_wear_wakeup_6
 * \code
 * int8_t bmi423_reg_set_wrist_wear_wakeup_6(const struct bmi423_wrist_wear_wakeup_6 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for activation of wrist wear drop detection and stretch and pull down usecase
 *
 * @param[in] config : Structure instance of bmi423_wrist_wear_wakeup_6
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_wrist_wear_wakeup_6(const struct bmi423_wrist_wear_wakeup_6 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_vad_1 bmi423_reg_get_vad_1
 * \code
 * int8_t bmi423_reg_get_vad_1(struct bmi423_vad_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the settings for voice activity detection
 *
 * @param[out] config : Structure instance of bmi423_vad_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_vad_1(struct bmi423_vad_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_vad_1 bmi423_reg_get_vad_1
 * \code
 * int8_t bmi423_reg_set_vad_1(const struct bmi423_vad_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the settings for voice activity detection
 *
 * @param[in] config : Structure instance of bmi423_vad_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_vad_1(const struct bmi423_vad_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_st bmi423_reg_get_acc_st
 * \code
 * int8_t bmi423_reg_get_acc_st(struct bmi423_acc_st *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configurations for the accelerometer self-test
 *
 * @param[out] config : Structure instance of bmi423_acc_st
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_st(struct bmi423_acc_st *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_st bmi423_reg_get_acc_st
 * \code
 * int8_t bmi423_reg_set_acc_st(const struct bmi423_acc_st *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configurations for the accelerometer self-test
 *
 * @param[in] config : Structure instance of bmi423_acc_st
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_st(const struct bmi423_acc_st *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_1 bmi423_reg_get_acc_offs_est_1
 * \code
 * int8_t bmi423_reg_get_acc_offs_est_1(struct bmi423_acc_offs_est_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset error estimation configurations
 *
 * @param[out] config : Structure instance of bmi423_acc_offs_est_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_est_1(struct bmi423_acc_offs_est_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_1 bmi423_reg_get_acc_offs_est_1
 * \code
 * int8_t bmi423_reg_set_acc_offs_est_1(const struct bmi423_acc_offs_est_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset error estimation configurations
 *
 * @param[in] config : Structure instance of bmi423_acc_offs_est_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_est_1(const struct bmi423_acc_offs_est_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_st_conf_1 bmi423_reg_get_gyr_st_conf_1
 * \code
 * int8_t bmi423_reg_get_gyr_st_conf_1(struct bmi423_gyr_st_conf_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration register 1 for the gyroscope self-test
 *
 * @param[out] config : Structure instance of bmi423_gyr_st_conf_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_st_conf_1(struct bmi423_gyr_st_conf_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_st_conf_1 bmi423_reg_get_gyr_st_conf_1
 * \code
 * int8_t bmi423_reg_set_gyr_st_conf_1(const struct bmi423_gyr_st_conf_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration register 1 for the gyroscope self-test
 *
 * @param[in] config : Structure instance of bmi423_gyr_st_conf_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_st_conf_1(const struct bmi423_gyr_st_conf_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_st_conf_2 bmi423_reg_get_gyr_st_conf_2
 * \code
 * int8_t bmi423_reg_get_gyr_st_conf_2(struct bmi423_gyr_st_conf_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration register 2 for the gyroscope self-test
 *
 * @param[out] config : Structure instance of bmi423_gyr_st_conf_2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_st_conf_2(struct bmi423_gyr_st_conf_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_st_conf_2 bmi423_reg_get_gyr_st_conf_2
 * \code
 * int8_t bmi423_reg_set_gyr_st_conf_2(const struct bmi423_gyr_st_conf_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration register 2 for the gyroscope self-test
 *
 * @param[in] config : Structure instance of bmi423_gyr_st_conf_2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_st_conf_2(const struct bmi423_gyr_st_conf_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_est_1 bmi423_reg_get_gyr_offs_est_1
 * \code
 * int8_t bmi423_reg_get_gyr_offs_est_1(struct bmi423_gyr_offs_est_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope offset error estimation configurations
 *
 * @param[out] config : Structure instance of bmi423_gyr_offs_est_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_offs_est_1(struct bmi423_gyr_offs_est_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_est_1 bmi423_reg_get_gyr_offs_est_1
 * \code
 * int8_t bmi423_reg_set_gyr_offs_est_1(const struct bmi423_gyr_offs_est_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyroscope offset error estimation configurations
 *
 * @param[in] config : Structure instance of bmi423_gyr_offs_est_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_offs_est_1(const struct bmi423_gyr_offs_est_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_est_2 bmi423_reg_get_gyr_offs_est_2
 * \code
 * int8_t bmi423_reg_get_gyr_offs_est_2(struct bmi423_gyr_offs_est_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope offset error estimation configurations
 *
 * @param[out] config : Structure instance of bmi423_gyr_offs_est_2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_offs_est_2(struct bmi423_gyr_offs_est_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_est_2 bmi423_reg_get_gyr_offs_est_2
 * \code
 * int8_t bmi423_reg_set_gyr_offs_est_2(const struct bmi423_gyr_offs_est_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyroscope offset error estimation configurations
 *
 * @param[in] config : Structure instance of bmi423_gyr_offs_est_2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_offs_est_2(const struct bmi423_gyr_offs_est_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_st_result bmi423_reg_get_st_result
 * \code
 * int8_t bmi423_reg_get_st_result(struct bmi423_st_result *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the self-test (accelerometer and gyroscope) results
 *
 * @param[out] config : Structure instance of bmi423_st_result
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_st_result(struct bmi423_st_result *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_st_result bmi423_reg_get_st_result
 * \code
 * int8_t bmi423_reg_set_st_result(const struct bmi423_st_result *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the self-test (accelerometer and gyroscope) results
 *
 * @param[in] config : Structure instance of bmi423_st_result
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_st_result(const struct bmi423_st_result *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_8g_x bmi423_reg_get_acc_offs_est_8g_x
 * \code
 * int8_t bmi423_reg_get_acc_offs_est_8g_x(uint8_t *offs_est_8g_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset estimation result for 8g range X-Axis
 *
 * @param[out] offs_est_8g_x : Offset error estimated for accelerometer X-axis in 8g range.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_est_8g_x(int8_t *offs_est_8g_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_8g_x bmi423_reg_get_acc_offs_est_8g_x
 * \code
 * int8_t bmi423_reg_set_acc_offs_est_8g_x(const int8_t offs_est_8g_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset estimation result for 8g range X-Axis
 *
 * @param[in] offs_est_8g_x : Offset error estimated for accelerometer X-axis in 8g range.
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_est_8g_x(const int8_t offs_est_8g_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_8g_y bmi423_reg_get_acc_offs_est_8g_y
 * \code
 * int8_t bmi423_reg_get_acc_offs_est_8g_y(int8_t *offs_est_8g_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset estimation result for 8g range Y-Axis
 *
 * @param[out] offs_est_8g_y : Offset error estimated for accelerometer Y-axis in 8g range.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_est_8g_y(int8_t *offs_est_8g_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_8g_y bmi423_reg_get_acc_offs_est_8g_y
 * \code
 * int8_t bmi423_reg_set_acc_offs_est_8g_y(const int8_t offs_est_8g_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset estimation result for 8g range Y-Axis
 *
 * @param[in] offs_est_8g_y : Offset error estimated for accelerometer Y-axis in 8g range.
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_est_8g_y(const int8_t offs_est_8g_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_8g_z bmi423_reg_get_acc_offs_est_8g_z
 * \code
 * int8_t bmi423_reg_get_acc_offs_est_8g_z(int8_t *offs_est_8g_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset estimation result for 8g range Y-Axis
 *
 * @param[out] offs_est_8g_z : Offset error estimated for accelerometer Y-axis in 8g range.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_est_8g_z(int8_t *offs_est_8g_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_8g_z bmi423_reg_get_acc_offs_est_8g_z
 * \code
 * int8_t bmi423_reg_set_acc_offs_est_8g_z(const int8_t offs_est_8g_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset estimation result for 8g range Y-Axis
 *
 * @param[in] offs_est_8g_z : Offset error estimated for accelerometer Y-axis in 8g range.
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_est_8g_z(const int8_t offs_est_8g_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_32g_x bmi423_reg_get_acc_offs_est_32g_x
 * \code
 * int8_t bmi423_reg_get_acc_offs_est_32g_x(int8_t *offs_est_32g_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset estimation result for 32g range X-Axis
 *
 * @param[out] offs_est_32g_x : Offset error estimated for accelerometer X-axis in 32g range.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_est_32g_x(int8_t *offs_est_32g_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_32g_x bmi423_reg_get_acc_offs_est_32g_x
 * \code
 * int8_t bmi423_reg_set_acc_offs_est_32g_x(const int8_t offs_est_32g_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset estimation result for 32g range X-Axis
 *
 * @param[in] offs_est_32g_x : Offset error estimated for accelerometer X-axis in 32g range.
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_est_32g_x(const int8_t offs_est_32g_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_32g_y bmi423_reg_get_acc_offs_est_32g_y
 * \code
 * int8_t bmi423_reg_get_acc_offs_est_32g_y(int8_t *offs_est_32g_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset estimation result for 32g range Y-Axis
 *
 * @param[out] offs_est_32g_y : Offset error estimated for accelerometer Y-axis in 32g range.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_est_32g_y(int8_t *offs_est_32g_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_32g_y bmi423_reg_get_acc_offs_est_32g_y
 * \code
 * int8_t bmi423_reg_set_acc_offs_est_32g_y(const int8_t offs_est_32g_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset estimation result for 32g range Y-Axis
 *
 * @param[in] offs_est_32g_y : Offset error estimated for accelerometer Y-axis in 32g range.
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_est_32g_y(const int8_t offs_est_32g_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_32g_z bmi423_reg_get_acc_offs_est_32g_z
 * \code
 * int8_t bmi423_reg_get_acc_offs_est_32g_z(int8_t *offs_est_32g_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset estimation result for 32g range Y-Axis
 *
 * @param[out] offs_est_32g_z : Offset error estimated for accelerometer Y-axis in 32g range.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_est_32g_z(int8_t *offs_est_32g_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_est_32g_z bmi423_reg_get_acc_offs_est_32g_z
 * \code
 * int8_t bmi423_reg_set_acc_offs_est_32g_z(const int8_t offs_est_32g_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset estimation result for 32g range Y-Axis
 *
 * @param[in] offs_est_32g_z : Offset error estimated for accelerometer Y-axis in 32g range.
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_est_32g_z(const int8_t offs_est_32g_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_est_x bmi423_reg_get_gyr_offs_est_x
 * \code
 * int8_t bmi423_reg_get_gyr_offs_est_x(int8_t *offs_est_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope offset estimation result for X-Axis
 *
 * @param[out] offs_est_x : Offset error estimated for gyroscope X-Axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_offs_est_x(int8_t *offs_est_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_est_x bmi423_reg_get_gyr_offs_est_x
 * \code
 * int8_t bmi423_reg_set_gyr_offs_est_x(const int8_t offs_est_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyroscope offset estimation result for X-Axis
 *
 * @param[in] offs_est_x : Offset error estimated for gyroscope X-Axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_offs_est_x(const int8_t offs_est_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_est_y bmi423_reg_get_gyr_offs_est_y
 * \code
 * int8_t bmi423_reg_get_gyr_offs_est_y(int8_t *offs_est_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope offset estimation result for Y-Axis
 *
 * @param[out] offs_est_y : Offset error estimated for gyroscope Y-Axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_offs_est_y(int8_t *offs_est_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_est_y bmi423_reg_get_gyr_offs_est_y
 * \code
 * int8_t bmi423_reg_set_gyr_offs_est_y(const int8_t offs_est_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyroscope offset estimation result for Y-Axis
 *
 * @param[in] offs_est_y : Offset error estimated for gyroscope Y-Axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_offs_est_y(const int8_t offs_est_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_est_z bmi423_reg_get_gyr_offs_est_z
 * \code
 * int8_t bmi423_reg_get_gyr_offs_est_z(int8_t *offs_est_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope offset estimation result for Z-Axis
 *
 * @param[out] offs_est_z : Offset error estimated for gyroscope Z-Axis
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_offs_est_z(int8_t *offs_est_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_est_z bmi423_reg_get_gyr_offs_est_z
 * \code
 * int8_t bmi423_reg_set_gyr_offs_est_z(const int8_t offs_est_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyroscope offset estimation result for Z-Axis
 *
 * @param[in] offs_est_z : Offset error estimated for gyroscope Z-Axis
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_offs_est_z(const int8_t offs_est_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_axis_map bmi423_reg_get_axis_map
 * \code
 * int8_t bmi423_reg_get_axis_map(struct bmi423_axis_map *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the describes axis map settings
 *
 * @param[out] config : Structure instance of bmi423_axis_map
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_axis_map(struct bmi423_axis_map *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_axis_map bmi423_reg_get_axis_map
 * \code
 * int8_t bmi423_reg_set_axis_map(const struct bmi423_axis_map *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the describes axis map settings
 *
 * @param[in] config : Structure instance of bmi423_axis_map
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_axis_map(const struct bmi423_axis_map *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_two_comp two_comp
 * \code
 * int16_t two_comp(uint16_t value, uint8_t bitwidth);
 * \endcode
 * @details This API calculates the two's complement for a given value and bit width.
 *
 * @param[in] value : The value for which to calculate the two's complement
 * @param[in] bitwidth : The bit width of the value
 *
 * @return Two's complement of the given value
 */
int16_t two_comp(uint16_t value, uint8_t bitwidth);

#ifdef __cplusplus
}
#endif /* End of CPP guard */

#endif /*_BMI423_DMA_REG_H */
