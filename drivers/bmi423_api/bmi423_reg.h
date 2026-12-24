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
* @file       bmi423_reg.h
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
*
*/

#ifndef _BMI423_REG_H
#define _BMI423_REG_H

/*! CPP guard */
#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#include "bmi423_common.h"

/******************************************************************************/
/***************** Structures for handling register content *******************/
/******************************************************************************/
/*! @brief Structure holding reports sensor error conditions */
struct bmi423_err_reg
{
    /*! Fatal Error, chip is not in operational state (Boot-failure). This flag will be reset only by power-on-reset or
     * softreset. */
    uint8_t fatal_err;

    /*! Gyroscope not operational due to error conditions. This flag will be cleared if gyro is configured to DISABLE by
     * the user. */
    uint8_t gyr_err;

    /*! The command NVM_PROG failed. Bit is reset with next NVM_PROG command. */
    uint8_t nvm_prog_err;

    /*! Unsupported accelerometer configuration set by user. This flag will be reset when configuration has been
     * corrected. */
    uint8_t acc_conf_err;

    /*! Unsupported gyroscope configuration set by user. This flag will be reset when configuration has been corrected.
     * */
    uint8_t gyr_conf_err;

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
    uint8_t i3c_te0_err;

    /*! CCC Code; Parity Check, using T-Bit; This flag is clear-on-read */
    uint8_t i3c_te1_err;

    /*! Write Data; Parity Check, using T-Bit; This flag is clear-on-read */
    uint8_t i3c_te2_err;

    /*! Assigned Address during Dynamic Address Arbitration; Parity Check, using T-Bit; This flag is clear-on-read */
    uint8_t i3c_te3_err;

    /*! 7'h7E/R missing after Sr during Dynamic Address Arbitration;
     * Detect 7'h7E/R missing after Sr during Dynamic Address Arbitration
     * This flag is clear-on-read */
    uint8_t i3c_te4_err;

    /*! Transaction after detecting CCC; Detect illegally formatted CCC;This flag is clear-on-read */
    uint8_t i3c_te5_err;

};

/*! @brief Structure holding sensor status flags */
struct bmi423_status
{
    /*! CMD decoder status. */
    uint8_t cmd_rdy;

    /*! Data ready for Gyroscope. It gets reset, when STATUS register is read out */
    uint8_t drdy_gyr;

    /*! Data ready for Accelerometer. It gets reset, when STATUS register is read out */
    uint8_t drdy_acc;

    /*! Flag is set only after POR. It gets reset, when STATUS register is read out */
    uint8_t por_detected;

};

/*! @brief Structure holding INT1 Status Register.
 * This register is clear-on-read or clear-on-write configurable. */
struct bmi423_int_status_int1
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

    /*! Wrist wear wakeup and wrist gesture detection interrupt status */
    uint8_t www_wgd_int1;

    /*! Activity change interrupt status */
    uint8_t activity_change_int1;

    /*! Voice activity detection interrupt status */
    uint8_t vad_int1;

    /*! Command execution status */
    uint8_t cmd_exe_int1;

};

/*! @brief Structure holding INT2 Status Register.
 * This register is clear-on-read or clear-on-write configurable. */
struct bmi423_int_status_int2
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

    /*! Wrist wear wakeup and wrist gesture detection interrupt status */
    uint8_t www_wgd_int2;

    /*! Activity change interrupt status */
    uint8_t activity_change_int2;

    /*! Voice activity detection interrupt status */
    uint8_t vad_int2;

    /*! Command execution status */
    uint8_t cmd_exe_int2;

};

/*! @brief Structure holding I3C IBI Status Register.
 * This register is clear-on-read or clear-on-write configurable. */
struct bmi423_int_status_ibi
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

    /*! Wrist wear wakeup and wrist gesture detection interrupt status */
    uint8_t www_wgd_ibi;

    /*! Activity change interrupt status */
    uint8_t activity_change_ibi;

    /*! Voice activity detection interrupt status */
    uint8_t vad_ibi;

    /*! Command execution status */
    uint8_t cmd_exe_ibi;

};

/*! @brief Structure holding feature status information register 0 */
struct bmi423_feature_status_0
{
    /*! Status of step detection */
    uint8_t status_step_detect;

    /*! Status of step counter watermark event */
    uint8_t status_sc_watermark;

    /*! Status of significant motion event */
    uint8_t status_sig_motion;

    /*! Status of any-motion event */
    uint8_t status_any_motion;

    /*! Status of no-motion event */
    uint8_t status_no_motion;

    /*! Status of low-g event */
    uint8_t status_low_g;

    /*! Status of high-g event */
    uint8_t status_high_g;

    /*! Status of single tap */
    uint8_t status_single_tap;

    /*! Status of double tap */
    uint8_t status_double_tap;

    /*! Status of triple tap */
    uint8_t status_triple_tap;

};

/*! @brief Structure holding feature status information register 1 */
struct bmi423_feature_status_1
{
    /*! Status of Wrist wear wakeup or drop gesture */
    uint8_t status_ww_wakeup_drop;

    /*! Detected wrist gesture */
    uint8_t wrist_gesture;

    /*! Detected activity from activity recognizer */
    uint8_t detected_activity;

};

/*! @brief Structure holding feature engine I/O register 0 */
struct bmi423_feature_io_0
{
    /*! Current operating state of the feature engine.
     * When feature engine is abruptly disabled via FEAT_ENG_GLOB_CTRL, previous operating state will be retained. */
    uint8_t feat_eng_state;

    /*! Feature / functionality being executed or last executed by the feature engine with command trigger. */
    uint8_t cmd_response_feature;

    /*! Status indicator on command handling.
     * When a command is received and accepted for processing, the status shall be set to BUSY
     * Status shall be set to READY on completion of the command processing (Outcome can be success / failure) */
    uint8_t cmd_handler;

    /*! Upon completion of the command processing, host shall be notified about the outcome of the command processing.
     * Feature processing can complete SUCCESS or FAILURE with ERROR. */
    uint8_t cmd_response;

    /*! When a command is triggered by host, host shall be notified about the status of command acceptance. Command is
     * ignored when a previously received command processing is still on-going. */
    uint8_t cmd_status;

    /*! Accelerometer ODR compatibility status with features */
    uint8_t wrng_acc_odr;

    /*! Accelerometer range compatibility status with features */
    uint8_t wrng_acc_range;

};

/*! @brief Structure holding feature engine I/O register 1 (requires feature_io_sync to be written to 0b1 before written
 * value can be read-back). */
struct bmi423_feature_io_1
{
    /*! Feature / functionality to be executed by the feature engine with command trigger. */
    uint8_t cmd_feature_select;

    /*! Feature selection for transition switch from alt config to user config */
    uint8_t cond_alt2usr_switch;

    /*! Feature selection for transition switch from user config to alt config */
    uint8_t cond_usr2alt_switch;

    /*! Disable feature engine and FIFO after switch to mode with Low Power Wake Up exit condition */
    uint8_t dis_feat_eng_fifo_on_switch;

};

/*! @brief Structure holding feature configuration register (requires feature_io_sync to be written to 0b1 before written
 * value can be read-back). */
struct bmi423_feature_io_2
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
    uint8_t en_ww_wakeup;

    /*! Enable / disable the wrist gesture detector */
    uint8_t en_wg_detector;

    /*! Enable / disable the activity recognizer */
    uint8_t en_activity_recognizer;

    /*! Enable / disable voice activity detector */
    uint8_t en_vad;

};

/*! @brief Structure holding configuration for filters of accelerometer and gyroscrope datapath. Respective accelerometer
 * or gyroscope settings of this register will be applied (if alternate configuration is not active) after write access
 * to ACC_CONF or GYR_CONF. */
struct bmi423_filter_conf
{
    /*! IIR filter order select */
    uint8_t acc_filter_type;

    /*! Enables saturation flag capture for accel */
    uint8_t acc_sat_flag_en;

    /*! IIR filter order select */
    uint8_t gyr_filter_type;

    /*! Enables saturation flag capture for gyroscope */
    uint8_t gyr_sat_flag_en;

};

/*! @brief Structure holding accelerometer configuration register (OTP backed)
 * Sets the output data rate, bandwidth, range and power mode of the accelerometer */
struct bmi423_acc_conf
{
    /*! Sample rate (ODR) in Hz */
    uint8_t acc_odr;

    /*! Full scale resolution */
    uint8_t acc_range;

    /*! Configure the -3dB cut-off frequency for the accelerometer */
    uint8_t acc_bw;

    /*! Numbers of samples to be averaged */
    uint8_t acc_avg_num;

    /*! Operation modes for the accelerometer */
    uint8_t acc_mode;

};

/*! @brief Structure holding gyroscope configuration register (OTP backed)
 * Sets the output data rate, bandwidth, range and the power mode of the Gyroscope in the sensor */
struct bmi423_gyr_conf
{
    /*! Sample rate (ODR) in Hz */
    uint8_t gyr_odr;

    /*! Full scale resolution */
    uint8_t gyr_range;

    /*! Configure the -3dB cut-off frequency for the gyroscope */
    uint8_t gyr_bw;

    /*! Numbers of samples to be averaged */
    uint8_t gyr_avg_num;

    /*! Operation modes for the gyroscope */
    uint8_t gyr_mode;

};

/*! @brief Structure holding alternative configuration for filters of accelerometer and gyroscope datapath. Respective
 * accelerometer or gyroscope settings of this register will be applied (if alternative configuration is active) after
 * write access to ALT_ACC_CONF or ALT_GYR_CONF. */
struct bmi423_alt_filter_conf
{
    /*! IIR filter order select */
    uint8_t alt_acc_filter_type;

    /*! IIR filter order select */
    uint8_t alt_gyr_filter_type;

};

/*! @brief Structure holding alternative configuration for output data rate, bandwidth, range and power state of the
 * accelerometer */
struct bmi423_alt_acc_conf
{
    /*! Sample rate (ODR) in Hz */
    uint8_t alt_acc_odr;

    /*! Full scale resolution */
    uint8_t alt_acc_range;

    /*! Configure the -3dB cut-off frequency for the accelerometer */
    uint8_t alt_acc_bw;

    /*! Numbers of samples to be averaged */
    uint8_t alt_acc_avg_num;

    /*! Operation modes for the accelerometer */
    uint8_t alt_acc_mode;

};

/*! @brief Structure holding alternative configuration for output data rate, bandwidth, range and power state of the
 * gyroscope */
struct bmi423_alt_gyr_conf
{
    /*! Sample rate (ODR) in Hz */
    uint8_t alt_gyr_odr;

    /*! Full scale resolution */
    uint8_t alt_gyr_range;

    /*! Configure the -3dB cut-off frequency for the gyroscope */
    uint8_t alt_gyr_bw;

    /*! Numbers of samples to be averaged */
    uint8_t alt_gyr_avg_num;

    /*! Operation modes for the gyroscope */
    uint8_t alt_gyr_mode;

};

/*! @brief Structure holding alternative configuration for the device */
struct bmi423_alt_conf
{
    /*! Enables switching possibility to an alternate configuration for the accelerometer. */
    uint8_t alt_acc_en;

    /*! Enables switching possiblility to alternate configuration for gyroscope. */
    uint8_t alt_gyr_en;

    /*! If enabled, any write to ACC_CONF or GYR_CONF will instanly switch back to associated user configuration */
    uint8_t alt_rst_conf_write_en;

};

/*! @brief Structure holding status of alternate configuration
 * Reports the active configuration for the accelerometer and gyroscope */
struct bmi423_alt_status
{
    /*! Accel is using ALT_ACC_CONF if set; ACC_CONF otherwise */
    uint8_t alt_acc_active;

    /*! Gyro is using ALT_GYR_CONF if set; GYR_CONF otherwise */
    uint8_t alt_gyr_active;

};

/*! @brief Structure holding selftest status / results */
struct bmi423_selftest_status
{
    /*! Accel self-test status */
    uint8_t acc_st_status;

    /*! Gyro self-test status of sense channels */
    uint8_t gyr_st_status;

};

/*! @brief Structure holding configuration of the FIFO data buffer behaviour */
struct bmi423_fifo_conf
{
    /*! Configure whether to overwrite oldest samples when the FIFO data buffer is full */
    uint8_t fifo_stop_on_full;

    /*! Main switch to control whether the FIFO is enabled or not. */
    uint8_t fifo_en;

    /*! Include 3D acceleration samples from the accelerometer in the FIFO data buffer frames. */
    uint8_t fifo_acc_en;

    /*! Include 3D angular rate samples from the gyroscope in the FIFO data buffer frames. */
    uint8_t fifo_gyr_en;

    /*! Include temperature sensor data in the FIFO data buffer frames. */
    uint8_t fifo_temp_en;

    /*! FIFO sensor time configuration */
    uint8_t fifo_sensor_time;

};

/*! @brief Structure holding configures the electrical behavior of the interrupt pins */
struct bmi423_io_int_ctrl
{
    /*! Configure level of INT1 pin */
    uint8_t int1_lvl;

    /*! Configure behavior of INT1 pin */
    uint8_t int1_od;

    /*! Output enable for INT1 pin */
    uint8_t int1_output_en;

    /*! Configure level of INT2 pin */
    uint8_t int2_lvl;

    /*! Configure behavior of INT2 pin */
    uint8_t int2_od;

    /*! Output enable for INT2 pin */
    uint8_t int2_output_en;

};

/*! @brief Structure holding configuration register for INT1 and INT2. */
struct bmi423_int_conf
{
    /*! Configure interrupt output mode for pin INT1 */
    uint8_t int1_mode;

    /*! Configure interrupt output mode for pin INT2 */
    uint8_t int2_mode;

};

/*! @brief Structure holding interrupt Mapping Register. */
struct bmi423_int_map_hw
{
    /*! Accelerometer data ready interrupt mapping */
    uint8_t acc_drdy_int_map;

    /*! Gyroscope data ready interrupt mapping */
    uint8_t gyr_drdy_int_map;

    /*! Temperature data ready interrupt mapping */
    uint8_t temp_drdy_int_map;

    /*! FIFO watermark interrupt mapping */
    uint8_t fifo_wm_int_map;

    /*! FIFO full interrupt mapping */
    uint8_t fifo_full_int_map;

    /*! Low power wake up interrupt mapping */
    uint8_t lp_wup_int_map;

};

/*! @brief Structure holding interrupt Mapping Register for outputs provided by the feature engine (’feat_eng’). */
struct bmi423_int_map_feat_eng
{
    /*! Multiplexed interrupt mapping for step detector, step counter watermark and significant motion */
    uint8_t sd_scwm_sigmo_map;

    /*! Generic interrupt mapping */
    uint8_t gen_int_map;

    /*! Tap interrupt mapping */
    uint8_t tap_int_map;

    /*! Wrist wear wakeup and/or wrist gesture detector interrupt mapping */
    uint8_t www_wgd_int_map;

    /*! Activity change interrupt mapping */
    uint8_t act_change_map;

    /*! Voice activity detection interrupt mapping */
    uint8_t vad_map;

    /*! Command execution interrupt mapping */
    uint8_t cmd_exe_map;

};

/*! @brief Structure holding low Power Wake Up Enable Register */
struct bmi423_lpwup_en
{
    /*! Enable LPWUP on X axis */
    uint8_t lpwup_x_en;

    /*! Enable LPWUP on Y axis */
    uint8_t lpwup_y_en;

    /*! Enable LPWUP on Z axis */
    uint8_t lpwup_z_en;

    /*! Enable LPWUP end detection (on all axes) */
    uint8_t lpwup_end_en;

};

/*! @brief Structure holding low Power Wake Up Configuration Register */
struct bmi423_lpwup_cfg
{
    /*! LPWUP Threshold. TH = lpwup_ths * 1.95 mg + 0.97 mg */
    uint16_t lpwup_ths;

    /*! Sample count (duration) before LPWUP is triggered or its end detected. */
    uint8_t lpwup_dur;

};

/*! @brief Structure holding low Power Wake Up Status Register */
struct bmi423_lpwup_status
{
    /*! LPWUP detected on X axis */
    uint8_t lpwup_x;

    /*! LPWUP detected on Y axis */
    uint8_t lpwup_y;

    /*! LPWUP detected on Z axis */
    uint8_t lpwup_z;

    /*! LPWUP end detected all axes */
    uint8_t lpwup_end;

};

/*! @brief Structure holding global feature engine ('feat_eng') control register */
struct bmi423_feat_eng_glob_ctrl
{
    /*! feature engine mode. Select the modes of operation. */
    uint8_t feat_eng_mode;

    /*! Controls whether the feature engine gets enabled upon a LP-WAKEUP event or not. */
    uint8_t wake_on_trig;

};

/*! @brief Structure holding control data exchange with the feature engine. */
struct bmi423_feature_data_ctrl
{
    /*! Start word address for a feature data transaction. This address must be set together with the feature data
     * command. The first feature data read or write is performed on this word address. The address will increment for
     * each subsequent read or write access by 1. Addresses are using word format (16-bit). */
    uint16_t data_addr;

    /*! Command to initialize or terminate a feature data transaction. This control field only shows an effect when
     * feature_data_ready reads '1'. */
    uint8_t data_cmd;

};

/*! @brief Structure holding feature engine ('feat_eng') Status Register. */
struct bmi423_feat_eng_status
{
    /*! feature engine is enabled but in HALT state, waiting for interrupts. */
    uint8_t feat_eng_halt;

    /*! feature engine has been enabled and the memory is powered. */
    uint8_t feat_eng_rdy;

    /*! Feature data is ready to use. If this bit is 0, feature data access will not work. */
    uint8_t feature_data_ready;

    /*! Feature data operation and data transactions are ongoing. */
    uint8_t feature_data_active;

    /*! Feature data out of bounds error. Cleared on next transaction. */
    uint8_t data_oob_err;

};

/*! @brief Structure holding configuration register for the electrical characteristics of the pads */
struct bmi423_io_pad_strength
{
    /*! Drive strength control for the output pads of the serial interface: 0:=weakest; 7:=strongest */
    uint8_t drv_str;

    /*! Enable or disable the drive strength for SDX when interfacing via I2C.
     * 0b1: enables the default increased drive strength
     * 0b0: does not increase the drive strength */
    uint8_t i2c_boost;

    /*! Serial interface protocol force register. */
    uint8_t if_proto_force;

};

/*! @brief Structure holding reports sensor error conditions */
struct bmi423_leg_err_reg
{
    /*! Fatal Error, chip is not in operational state (Boot-failure). This flag will be reset only by power-on-reset or
     * softreset. */
    uint8_t leg_fatal_err;

    /*! Gyroscope not operational due to error conditions. This flag will be cleared if gyro is configured to DISABLE by
     * the user. */
    uint8_t leg_gyr_err;

    /*! The command NVM_PROG failed. Bit is reset with next NVM_PROG command. */
    uint8_t leg_nvm_prog_err;

    /*! Unsupported accelerometer configuration set by user. This flag will be reset when configuration has been
     * corrected. */
    uint8_t leg_acc_conf_err;

    /*! Unsupported gyroscope configuration set by user. This flag will be reset when configuration has been corrected.
     * */
    uint8_t leg_gyr_conf_err;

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
    uint8_t leg_i3c_te0_err;

    /*! CCC Code; Parity Check, using T-Bit; This flag is clear-on-read */
    uint8_t leg_i3c_te1_err;

    /*! Write Data; Parity Check, using T-Bit; This flag is clear-on-read */
    uint8_t leg_i3c_te2_err;

    /*! Assigned Address during Dynamic Address Arbitration; Parity Check, using T-Bit; This flag is clear-on-read */
    uint8_t leg_i3c_te3_err;

    /*! 7'h7E/R missing after Sr during Dynamic Address Arbitration;
     * Detect 7'h7E/R missing after Sr during Dynamic Address Arbitration
     * This flag is clear-on-read */
    uint8_t leg_i3c_te4_err;

    /*! Transaction after detecting CCC; Detect illegally formatted CCC;This flag is clear-on-read */
    uint8_t leg_i3c_te5_err;

};

/*! @brief Structure holding sensor status flags  for 16bit representation */
struct bmi423_leg_status
{
    /*! CMD decoder status for 16bit representation. */
    uint8_t leg_cmd_rdy;

    /*! Data ready for Gyroscope. It gets reset, when LEG_STATUS register is read out */
    uint8_t leg_drdy_gyr;

    /*! Data ready for Accelerometer. It gets reset, when LEG_STATUS register is read out */
    uint8_t leg_drdy_acc;

    /*! Flag is set only after POR. It gets reset, when LEG_STATUS register is read out */
    uint8_t leg_por_detected;

};

/*! @brief Structure holding saturation flags for each sensor and axis */
struct bmi423_sat_flags
{
    /*! Saturation flag for the accelerometer x axis */
    uint8_t satf_acc_x;

    /*! Saturation flag for the accelerometer y axis */
    uint8_t satf_acc_y;

    /*! Saturation flag for the accelerometer z axis */
    uint8_t satf_acc_z;

    /*! Saturation flag for the gyroscope x axis */
    uint8_t satf_gyr_x;

    /*! Saturation flag for the gyroscope y axis */
    uint8_t satf_gyr_y;

    /*! Saturation flag for the gyroscope z axis */
    uint8_t satf_gyr_z;

};

/******************************************************************************/
/********************** Function prototype declarations ***********************/
/******************************************************************************/

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_chip_id bmi423_reg_get_chip_id
 * \code
 * int8_t bmi423_reg_get_chip_id(uint8_t *chip_id, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the CHIP identification code
 *
 * @param[out] chip_id : The product chip_id.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_chip_id(uint8_t *chip_id, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_err_reg bmi423_reg_get_err_reg
 * \code
 * int8_t bmi423_reg_get_err_reg(struct bmi423_err_reg *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the reports sensor error conditions
 *
 * @param[out] config : Structure instance of bmi423_err_reg
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_err_reg(struct bmi423_err_reg *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_err_reg bmi423_reg_get_err_reg
 * \code
 * int8_t bmi423_reg_clear_err_reg(const struct bmi423_err_reg *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the reports sensor error conditions
 *
 * @param[in] config : Structure instance of bmi423_err_reg
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_clear_err_reg(const struct bmi423_err_reg *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_status bmi423_reg_get_status
 * \code
 * int8_t bmi423_reg_get_status(struct bmi423_status *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the sensor status flags
 *
 * @param[out] config : Structure instance of bmi423_status
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_status(struct bmi423_status *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_status bmi423_reg_get_status
 * \code
 * int8_t bmi423_reg_clear_status(const struct bmi423_status *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the sensor status flags
 *
 * @param[in] config : Structure instance of bmi423_status
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_clear_status(const struct bmi423_status *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_data_x_lsb bmi423_reg_get_acc_data_x_lsb
 * \code
 * int8_t bmi423_reg_get_acc_data_x_lsb(uint16_t *acc_x_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration sample, X axis LSB
 *
 * @param[out] acc_x_15_0 : Accelerometer X axis LSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from
 *          0xFF80_0001 to 0x007F_FFFF.
 *          If no valid data is available, the reset value of MSB and LSB is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_data_x_lsb(uint16_t *acc_x_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_data_x_msb bmi423_reg_get_acc_data_x_msb
 * \code
 * int8_t bmi423_reg_get_acc_data_x_msb(uint16_t *acc_x_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration sample, X axis MSB
 *
 * @param[out] acc_x_31_16 : Accelerometer X axis MSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from
 *          0xFF80_0001 to 0x007F_FFFF.
 *          If no valid data is available, the reset value of MSB and LSB is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_data_x_msb(uint16_t *acc_x_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_data_y_lsb bmi423_reg_get_acc_data_y_lsb
 * \code
 * int8_t bmi423_reg_get_acc_data_y_lsb(uint16_t *acc_y_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration sample, Y axis LSB
 *
 * @param[out] acc_y_15_0 : Accelerometer Y axis LSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from
 *          0xFF80_0001 to 0x007F_FFFF.
 *          If no valid data is available, the reset value of MSB and LSB is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_data_y_lsb(uint16_t *acc_y_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_data_y_msb bmi423_reg_get_acc_data_y_msb
 * \code
 * int8_t bmi423_reg_get_acc_data_y_msb(uint16_t *acc_y_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration sample, Y axis MSB
 *
 * @param[out] acc_y_31_16 : Accelerometer Y axis MSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from
 *          0xFF80_0001 to 0x007F_FFFF.
 *          If no valid data is available, the reset value of MSB and LSB is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_data_y_msb(uint16_t *acc_y_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_data_z_lsb bmi423_reg_get_acc_data_z_lsb
 * \code
 * int8_t bmi423_reg_get_acc_data_z_lsb(uint16_t *acc_z_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration sample, Z axis LSB
 *
 * @param[out] acc_z_15_0 : Accelerometer Z axis LSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from
 *          0xFF80_0001 to 0x007F_FFFF.
 *          If no valid data is available, the reset value of MSB and LSB is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_data_z_lsb(uint16_t *acc_z_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_data_z_msb bmi423_reg_get_acc_data_z_msb
 * \code
 * int8_t bmi423_reg_get_acc_data_z_msb(uint16_t *acc_z_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration sample, Z axis MSB
 *
 * @param[out] acc_z_31_16 : Accelerometer Z axis MSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from
 *          0xFF80_0001 to 0x007F_FFFF.
 *          If no valid data is available, the reset value of MSB and LSB is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_data_z_msb(uint16_t *acc_z_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_data_x_lsb bmi423_reg_get_gyr_data_x_lsb
 * \code
 * int8_t bmi423_reg_get_gyr_data_x_lsb(uint16_t *gyr_x_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope sample, X axis LSB
 *
 * @param[out] gyr_x_15_0 : Gyroscope X axis LSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from
 *          0xFF80_0001 to 0x007F_FFFF.
 *          If no valid data is available, the reset value of MSB and LSB is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_data_x_lsb(uint16_t *gyr_x_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_data_x_msb bmi423_reg_get_gyr_data_x_msb
 * \code
 * int8_t bmi423_reg_get_gyr_data_x_msb(uint16_t *gyr_x_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope sample, X axis MSB
 *
 * @param[out] gyr_x_31_16 : Gyroscope X axis MSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from
 *          0xFF80_0001 to 0x007F_FFFF.
 *          If no valid data is available, the reset value of MSB and LSB is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_data_x_msb(uint16_t *gyr_x_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_data_y_lsb bmi423_reg_get_gyr_data_y_lsb
 * \code
 * int8_t bmi423_reg_get_gyr_data_y_lsb(uint16_t *gyr_y_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope sample, Y axis LSB
 *
 * @param[out] gyr_y_15_0 : Gyrpscope Y axis LSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from
 *          0xFF80_0001 to 0x007F_FFFF.
 *          If no valid data is available, the reset value of MSB and LSB is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_data_y_lsb(uint16_t *gyr_y_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_data_y_msb bmi423_reg_get_gyr_data_y_msb
 * \code
 * int8_t bmi423_reg_get_gyr_data_y_msb(uint16_t *gyr_y_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope sample, Y axis MSB
 *
 * @param[out] gyr_y_31_16 : Gyroscope Y axis MSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from
 *          0xFF80_0001 to 0x007F_FFFF.
 *          If no valid data is available, the reset value of MSB and LSB is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_data_y_msb(uint16_t *gyr_y_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_data_z_lsb bmi423_reg_get_gyr_data_z_lsb
 * \code
 * int8_t bmi423_reg_get_gyr_data_z_lsb(uint16_t *gyr_z_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope sample, Z axis LSB
 *
 * @param[out] gyr_z_15_0 : Gyroscope Z axis LSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from
 *          0xFF80_0001 to 0x007F_FFFF.
 *          If no valid data is available, the reset value of MSB and LSB is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_data_z_lsb(uint16_t *gyr_z_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_data_z_msb bmi423_reg_get_gyr_data_z_msb
 * \code
 * int8_t bmi423_reg_get_gyr_data_z_msb(uint16_t *gyr_z_31_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope sample, Z axis MSB
 *
 * @param[out] gyr_z_31_16 : Gyroscope Z axis MSB. The data is signed 24 Bit with sign extension to 32 Bit, thus ranging from
 *          0xFF80_0001 to 0x007F_FFFF.
 *          If no valid data is available, the reset value of MSB and LSB is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_data_z_msb(uint16_t *gyr_z_31_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_temp_data bmi423_reg_get_temp_data
 * \code
 * int8_t bmi423_reg_get_temp_data(uint16_t *temperature, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the temperature read-out register
 *
 * @param[out] temperature : Temperature sensor sample. T (°C) := temp/256 + 23. If no valid data is available, 0x8000 is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_temp_data(uint16_t *temperature, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_sensortime_data_lsb bmi423_reg_get_sensortime_data_lsb
 * \code
 * int8_t bmi423_reg_get_sensortime_data_lsb(uint16_t *sensortime_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the sensor time, least significant word (15:0)
 *
 * @param[out] sensortime_15_0 : Sensor time data lsb.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_sensortime_data_lsb(uint16_t *sensortime_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_sensortime_data_msb bmi423_reg_get_sensortime_data_msb
 * \code
 * int8_t bmi423_reg_get_sensortime_data_msb(uint8_t *sensortime_23_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the sensor time, most significant word (23:16)
 *
 * @param[out] sensortime_23_16 : Sensor time data msb.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_sensortime_data_msb(uint8_t *sensortime_23_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_int_status_int1 bmi423_reg_get_int_status_int1
 * \code
 * int8_t bmi423_reg_get_int_status_int1(struct bmi423_int_status_int1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the INT1 Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 *
 * @param[out] config : Structure instance of bmi423_int_status_int1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_int_status_int1(struct bmi423_int_status_int1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_int_status_int1 bmi423_reg_get_int_status_int1
 * \code
 * int8_t bmi423_reg_clear_int_status_int1(const struct bmi423_int_status_int1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the INT1 Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 *
 * @param[in] config : Structure instance of bmi423_int_status_int1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_clear_int_status_int1(const struct bmi423_int_status_int1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_int_status_int2 bmi423_reg_get_int_status_int2
 * \code
 * int8_t bmi423_reg_get_int_status_int2(struct bmi423_int_status_int2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the INT2 Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 *
 * @param[out] config : Structure instance of bmi423_int_status_int2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_int_status_int2(struct bmi423_int_status_int2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_int_status_int2 bmi423_reg_get_int_status_int2
 * \code
 * int8_t bmi423_reg_clear_int_status_int2(const struct bmi423_int_status_int2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the INT2 Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 *
 * @param[in] config : Structure instance of bmi423_int_status_int2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_clear_int_status_int2(const struct bmi423_int_status_int2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_int_status_ibi bmi423_reg_get_int_status_ibi
 * \code
 * int8_t bmi423_reg_get_int_status_ibi(struct bmi423_int_status_ibi *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the I3C IBI Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 *
 * @param[out] config : Structure instance of bmi423_int_status_ibi
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_int_status_ibi(struct bmi423_int_status_ibi *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_int_status_ibi bmi423_reg_get_int_status_ibi
 * \code
 * int8_t bmi423_reg_clear_int_status_ibi(const struct bmi423_int_status_ibi *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the I3C IBI Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 *
 * @param[in] config : Structure instance of bmi423_int_status_ibi
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_clear_int_status_ibi(const struct bmi423_int_status_ibi *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_status_0 bmi423_reg_get_feature_status_0
 * \code
 * int8_t bmi423_reg_get_feature_status_0(struct bmi423_feature_status_0 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the feature status information register 0
 *
 * @param[out] config : Structure instance of bmi423_feature_status_0
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_feature_status_0(struct bmi423_feature_status_0 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_status_1 bmi423_reg_get_feature_status_1
 * \code
 * int8_t bmi423_reg_get_feature_status_1(struct bmi423_feature_status_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the feature status information register 1
 *
 * @param[out] config : Structure instance of bmi423_feature_status_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_feature_status_1(struct bmi423_feature_status_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_status_2 bmi423_reg_get_feature_status_2
 * \code
 * int8_t bmi423_reg_get_feature_status_2(uint16_t *step_count_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the feature status information register 2
 *
 * @param[out] step_count_15_0 : Lower 16-bits of the step count value
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_feature_status_2(uint16_t *step_count_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_status_3 bmi423_reg_get_feature_status_3
 * \code
 * int8_t bmi423_reg_get_feature_status_3(uint8_t *step_count_20_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the feature status information register 3
 *
 * @param[out] step_count_20_16 : Step count value bits 17 to 21
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_feature_status_3(uint8_t *step_count_20_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_io_0 bmi423_reg_get_feature_io_0
 * \code
 * int8_t bmi423_reg_get_feature_io_0(struct bmi423_feature_io_0 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the feature engine I/O register 0
 *
 * @param[out] config : Structure instance of bmi423_feature_io_0
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_feature_io_0(struct bmi423_feature_io_0 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_io_1 bmi423_reg_get_feature_io_1
 * \code
 * int8_t bmi423_reg_get_feature_io_1(struct bmi423_feature_io_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the feature engine I/O register 1 (requires feature_io_sync to be written to 0b1 before written value can be read-back).
 *
 * @param[out] config : Structure instance of bmi423_feature_io_1
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_feature_io_1(struct bmi423_feature_io_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_io_1 bmi423_reg_get_feature_io_1
 * \code
 * int8_t bmi423_reg_set_feature_io_1(const struct bmi423_feature_io_1 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the feature engine I/O register 1 (requires feature_io_sync to be written to 0b1 before written value can be read-back).
 *
 * @param[in] config : Structure instance of bmi423_feature_io_1
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_feature_io_1(const struct bmi423_feature_io_1 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_io_2 bmi423_reg_get_feature_io_2
 * \code
 * int8_t bmi423_reg_get_feature_io_2(struct bmi423_feature_io_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the feature configuration register (requires feature_io_sync to be written to 0b1 before written value can be read-back).
 *
 * @param[out] config : Structure instance of bmi423_feature_io_2
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_feature_io_2(struct bmi423_feature_io_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_io_2 bmi423_reg_get_feature_io_2
 * \code
 * int8_t bmi423_reg_set_feature_io_2(const struct bmi423_feature_io_2 *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the feature configuration register (requires feature_io_sync to be written to 0b1 before written value can be read-back).
 *
 * @param[in] config : Structure instance of bmi423_feature_io_2
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_feature_io_2(const struct bmi423_feature_io_2 *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feat_eng_sync bmi423_reg_get_feat_eng_sync
 * \code
 * int8_t bmi423_reg_get_feat_eng_sync(uint8_t *feature_io_sync, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the feature engine I/O sync register
 *
 * @param[out] feature_io_sync : Write 1 to this bit to apply modifications in FEATURE_IO_x registers. Reads as 1 if changes to
 *          FEATURE_IO_x are not yet applied.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_feat_eng_sync(uint8_t *feature_io_sync, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feat_eng_sync bmi423_reg_get_feat_eng_sync
 * \code
 * int8_t bmi423_reg_clear_feat_eng_sync(const uint8_t feature_io_sync, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the feature engine I/O sync register
 *
 * @param[in] feature_io_sync : Write 1 to this bit to apply modifications in FEATURE_IO_x registers. Reads as 1 if changes to
 *          FEATURE_IO_x are not yet applied.
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_clear_feat_eng_sync(const uint8_t feature_io_sync, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_fifo_fill_lvl bmi423_reg_get_fifo_fill_lvl
 * \code
 * int8_t bmi423_reg_get_fifo_fill_lvl(uint16_t *fifo_fill_lvl, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the FIFO fill state in words
 *
 * @param[out] fifo_fill_lvl : Current fill level of FIFO buffer. An empty FIFO corresponds to 0x000. The word counter may be reset
 *          by reading out all frames from the FIFO buffer or when the FIFO is reset through fifo_flush. The word counter is
 *          updated each time a complete frame was read or written.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_fifo_fill_lvl(uint16_t *fifo_fill_lvl, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_fifo_data bmi423_reg_get_fifo_data
 * \code
 * int8_t bmi423_reg_get_fifo_data(uint16_t *fifo_data, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the FIFO data output register
 *
 * @param[out] fifo_data : FIFO read data (16 bits). Data format depends on the setting of register FIFO_CONF. The FIFO data are
 *          organized in frames. The new data flag is preserved. Read burst access must be used, the address will not increment
 *          when the read burst reads at the address of FIFO_DATA. When a frame is only partially read out it is retransmitted
 *          including the header at the next readout. When the FIFO is inactive or read empty, 0x8000 is read out as the empty
 *          indentifier.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_fifo_data(uint16_t *fifo_data, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_filter_conf bmi423_reg_get_filter_conf
 * \code
 * int8_t bmi423_reg_get_filter_conf(struct bmi423_filter_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for filters of accelerometer and gyroscrope datapath. Respective accelerometer or gyroscope settings of
 *          this register will be applied (if alternate configuration is not active) after write access to ACC_CONF or GYR_CONF.
 *
 * @param[out] config : Structure instance of bmi423_filter_conf
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_filter_conf(struct bmi423_filter_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_filter_conf bmi423_reg_get_filter_conf
 * \code
 * int8_t bmi423_reg_set_filter_conf(const struct bmi423_filter_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for filters of accelerometer and gyroscrope datapath. Respective accelerometer or gyroscope settings of
 *          this register will be applied (if alternate configuration is not active) after write access to ACC_CONF or GYR_CONF.
 *
 * @param[in] config : Structure instance of bmi423_filter_conf
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_filter_conf(const struct bmi423_filter_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_conf bmi423_reg_get_acc_conf
 * \code
 * int8_t bmi423_reg_get_acc_conf(struct bmi423_acc_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer configuration register (OTP backed)
 *          Sets the output data rate, bandwidth, range and power mode of the accelerometer
 *
 * @param[out] config : Structure instance of bmi423_acc_conf
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_conf(struct bmi423_acc_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_conf bmi423_reg_get_acc_conf
 * \code
 * int8_t bmi423_reg_set_acc_conf(const struct bmi423_acc_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer configuration register (OTP backed)
 *          Sets the output data rate, bandwidth, range and power mode of the accelerometer
 *
 * @param[in] config : Structure instance of bmi423_acc_conf
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_conf(const struct bmi423_acc_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_conf bmi423_reg_get_gyr_conf
 * \code
 * int8_t bmi423_reg_get_gyr_conf(struct bmi423_gyr_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope configuration register (OTP backed)
 *          Sets the output data rate, bandwidth, range and the power mode of the Gyroscope in the sensor
 *
 * @param[out] config : Structure instance of bmi423_gyr_conf
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_conf(struct bmi423_gyr_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_conf bmi423_reg_get_gyr_conf
 * \code
 * int8_t bmi423_reg_set_gyr_conf(const struct bmi423_gyr_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyroscope configuration register (OTP backed)
 *          Sets the output data rate, bandwidth, range and the power mode of the Gyroscope in the sensor
 *
 * @param[in] config : Structure instance of bmi423_gyr_conf
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_conf(const struct bmi423_gyr_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_alt_filter_conf bmi423_reg_get_alt_filter_conf
 * \code
 * int8_t bmi423_reg_get_alt_filter_conf(struct bmi423_alt_filter_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the alternate configuration for filters of accelerometer and gyroscope datapath. Respective accelerometer or gyroscope
 *          settings of this register will be applied (if alternative configuration is active) after write access to ALT_ACC_CONF
 *          or ALT_GYR_CONF.
 *
 * @param[out] config : Structure instance of bmi423_alt_filter_conf
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_alt_filter_conf(struct bmi423_alt_filter_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_alt_filter_conf bmi423_reg_get_alt_filter_conf
 * \code
 * int8_t bmi423_reg_set_alt_filter_conf(const struct bmi423_alt_filter_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the alternate configuration for filters of accelerometer and gyroscope datapath. Respective accelerometer or gyroscope
 *          settings of this register will be applied (if alternative configuration is active) after write access to ALT_ACC_CONF
 *          or ALT_GYR_CONF.
 *
 * @param[in] config : Structure instance of bmi423_alt_filter_conf
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_alt_filter_conf(const struct bmi423_alt_filter_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_alt_acc_conf bmi423_reg_get_alt_acc_conf
 * \code
 * int8_t bmi423_reg_get_alt_acc_conf(struct bmi423_alt_acc_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the alternative configuration for output data rate, bandwidth, range and power state of the accelerometer
 *
 * @param[out] config : Structure instance of bmi423_alt_acc_conf
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_alt_acc_conf(struct bmi423_alt_acc_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_alt_acc_conf bmi423_reg_get_alt_acc_conf
 * \code
 * int8_t bmi423_reg_set_alt_acc_conf(const struct bmi423_alt_acc_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the alternative configuration for output data rate, bandwidth, range and power state of the accelerometer
 *
 * @param[in] config : Structure instance of bmi423_alt_acc_conf
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_alt_acc_conf(const struct bmi423_alt_acc_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_alt_gyr_conf bmi423_reg_get_alt_gyr_conf
 * \code
 * int8_t bmi423_reg_get_alt_gyr_conf(struct bmi423_alt_gyr_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the alternative configuration for output data rate, bandwidth, range and power state of the gyroscope
 *
 * @param[out] config : Structure instance of bmi423_alt_gyr_conf
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_alt_gyr_conf(struct bmi423_alt_gyr_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_alt_gyr_conf bmi423_reg_get_alt_gyr_conf
 * \code
 * int8_t bmi423_reg_set_alt_gyr_conf(const struct bmi423_alt_gyr_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the alternative configuration for output data rate, bandwidth, range and power state of the gyroscope
 *
 * @param[in] config : Structure instance of bmi423_alt_gyr_conf
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_alt_gyr_conf(const struct bmi423_alt_gyr_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_alt_conf bmi423_reg_get_alt_conf
 * \code
 * int8_t bmi423_reg_get_alt_conf(struct bmi423_alt_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration for alternate configuration (OTP backed)
 *
 * @param[out] config : Structure instance of bmi423_alt_conf
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_alt_conf(struct bmi423_alt_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_alt_conf bmi423_reg_get_alt_conf
 * \code
 * int8_t bmi423_reg_set_alt_conf(const struct bmi423_alt_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration for alternate configuration (OTP backed)
 *
 * @param[in] config : Structure instance of bmi423_alt_conf
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_alt_conf(const struct bmi423_alt_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_alt_status bmi423_reg_get_alt_status
 * \code
 * int8_t bmi423_reg_get_alt_status(struct bmi423_alt_status *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the status of alternate configuration
 *          Reports the active configuration for the accelerometer and gyroscope
 *
 * @param[out] config : Structure instance of bmi423_alt_status
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_alt_status(struct bmi423_alt_status *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_selftest_status bmi423_reg_get_selftest_status
 * \code
 * int8_t bmi423_reg_get_selftest_status(struct bmi423_selftest_status *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the selftest status / results
 *
 * @param[out] config : Structure instance of bmi423_selftest_status
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_selftest_status(struct bmi423_selftest_status *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hif_config bmi423_reg_get_hif_config
 * \code
 * int8_t bmi423_reg_get_hif_config(uint8_t *cor_config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration option for acknowledgement in registers with clearable fields, for example status information
 *
 * @param[out] cor_config :
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_hif_config(uint8_t *cor_config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_hif_config bmi423_reg_get_hif_config
 * \code
 * int8_t bmi423_reg_set_hif_config(const uint8_t cor_config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration option for acknowledgement in registers with clearable fields, for example status information
 *
 * @param[in] cor_config :
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_hif_config(const uint8_t cor_config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_fifo_watermark bmi423_reg_get_fifo_watermark
 * \code
 * int8_t bmi423_reg_get_fifo_watermark(uint16_t *fifo_watermark, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the FIFO watermark level
 *
 * @param[out] fifo_watermark : Trigger an interrupt when FIFO contains fifo_watermark words
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_fifo_watermark(uint16_t *fifo_watermark, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_fifo_watermark bmi423_reg_get_fifo_watermark
 * \code
 * int8_t bmi423_reg_set_fifo_watermark(const uint16_t fifo_watermark, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the FIFO watermark level
 *
 * @param[in] fifo_watermark : Trigger an interrupt when FIFO contains fifo_watermark words
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_fifo_watermark(const uint16_t fifo_watermark, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_fifo_conf bmi423_reg_get_fifo_conf
 * \code
 * int8_t bmi423_reg_get_fifo_conf(struct bmi423_fifo_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration of the FIFO data buffer behaviour
 *
 * @param[out] config : Structure instance of bmi423_fifo_conf
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_fifo_conf(struct bmi423_fifo_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_fifo_conf bmi423_reg_get_fifo_conf
 * \code
 * int8_t bmi423_reg_set_fifo_conf(const struct bmi423_fifo_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration of the FIFO data buffer behaviour
 *
 * @param[in] config : Structure instance of bmi423_fifo_conf
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_fifo_conf(const struct bmi423_fifo_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_fifo_ctrl bmi423_reg_get_fifo_ctrl
 * \code
 * int8_t bmi423_reg_set_fifo_ctrl(const uint8_t fifo_flush, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control of the FIFO data buffer
 *
 * @param[in] fifo_flush : Writing 0b1 clears the FIFO data buffer.
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_fifo_ctrl(const uint8_t fifo_flush, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_io_int_ctrl bmi423_reg_get_io_int_ctrl
 * \code
 * int8_t bmi423_reg_get_io_int_ctrl(struct bmi423_io_int_ctrl *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configures the electrical behavior of the interrupt pins
 *
 * @param[out] config : Structure instance of bmi423_io_int_ctrl
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_io_int_ctrl(struct bmi423_io_int_ctrl *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_io_int_ctrl bmi423_reg_get_io_int_ctrl
 * \code
 * int8_t bmi423_reg_set_io_int_ctrl(const struct bmi423_io_int_ctrl *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configures the electrical behavior of the interrupt pins
 *
 * @param[in] config : Structure instance of bmi423_io_int_ctrl
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_io_int_ctrl(const struct bmi423_io_int_ctrl *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_int_conf bmi423_reg_get_int_conf
 * \code
 * int8_t bmi423_reg_get_int_conf(struct bmi423_int_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration register for INT1 and INT2.
 *
 * @param[out] config : Structure instance of bmi423_int_conf
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_int_conf(struct bmi423_int_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_int_conf bmi423_reg_get_int_conf
 * \code
 * int8_t bmi423_reg_set_int_conf(const struct bmi423_int_conf *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration register for INT1 and INT2.
 *
 * @param[in] config : Structure instance of bmi423_int_conf
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_int_conf(const struct bmi423_int_conf *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_int_map_hw bmi423_reg_get_int_map_hw
 * \code
 * int8_t bmi423_reg_get_int_map_hw(struct bmi423_int_map_hw *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt Mapping Register.
 *
 * @param[out] config : Structure instance of bmi423_int_map_hw
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_int_map_hw(struct bmi423_int_map_hw *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_int_map_hw bmi423_reg_get_int_map_hw
 * \code
 * int8_t bmi423_reg_set_int_map_hw(const struct bmi423_int_map_hw *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt Mapping Register.
 *
 * @param[in] config : Structure instance of bmi423_int_map_hw
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_int_map_hw(const struct bmi423_int_map_hw *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_int_map_feat_eng bmi423_reg_get_int_map_feat_eng
 * \code
 * int8_t bmi423_reg_get_int_map_feat_eng(struct bmi423_int_map_feat_eng *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the interrupt Mapping Register for outputs provided by the feature engine (’feat_eng’).
 *
 * @param[out] config : Structure instance of bmi423_int_map_feat_eng
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_int_map_feat_eng(struct bmi423_int_map_feat_eng *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_int_map_feat_eng bmi423_reg_get_int_map_feat_eng
 * \code
 * int8_t bmi423_reg_set_int_map_feat_eng(const struct bmi423_int_map_feat_eng *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the interrupt Mapping Register for outputs provided by the feature engine (’feat_eng’).
 *
 * @param[in] config : Structure instance of bmi423_int_map_feat_eng
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_int_map_feat_eng(const struct bmi423_int_map_feat_eng *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_lpwup_en bmi423_reg_get_lpwup_en
 * \code
 * int8_t bmi423_reg_get_lpwup_en(struct bmi423_lpwup_en *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the low Power Wake Up Enable Register
 *
 * @param[out] config : Structure instance of bmi423_lpwup_en
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_lpwup_en(struct bmi423_lpwup_en *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_lpwup_en bmi423_reg_get_lpwup_en
 * \code
 * int8_t bmi423_reg_set_lpwup_en(const struct bmi423_lpwup_en *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the low Power Wake Up Enable Register
 *
 * @param[in] config : Structure instance of bmi423_lpwup_en
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_lpwup_en(const struct bmi423_lpwup_en *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_lpwup_cfg bmi423_reg_get_lpwup_cfg
 * \code
 * int8_t bmi423_reg_get_lpwup_cfg(struct bmi423_lpwup_cfg *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the low Power Wake Up Configuration Register
 *
 * @param[out] config : Structure instance of bmi423_lpwup_cfg
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_lpwup_cfg(struct bmi423_lpwup_cfg *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_lpwup_cfg bmi423_reg_get_lpwup_cfg
 * \code
 * int8_t bmi423_reg_set_lpwup_cfg(const struct bmi423_lpwup_cfg *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the low Power Wake Up Configuration Register
 *
 * @param[in] config : Structure instance of bmi423_lpwup_cfg
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_lpwup_cfg(const struct bmi423_lpwup_cfg *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_lpwup_status bmi423_reg_get_lpwup_status
 * \code
 * int8_t bmi423_reg_get_lpwup_status(struct bmi423_lpwup_status *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the low Power Wake Up Status Register
 *
 * @param[out] config : Structure instance of bmi423_lpwup_status
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_lpwup_status(struct bmi423_lpwup_status *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_lpwup_status bmi423_reg_get_lpwup_status
 * \code
 * int8_t bmi423_reg_clear_lpwup_status(const struct bmi423_lpwup_status *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the low Power Wake Up Status Register
 *
 * @param[in] config : Structure instance of bmi423_lpwup_status
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_clear_lpwup_status(const struct bmi423_lpwup_status *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feat_eng_glob_ctrl bmi423_reg_get_feat_eng_glob_ctrl
 * \code
 * int8_t bmi423_reg_get_feat_eng_glob_ctrl(struct bmi423_feat_eng_glob_ctrl *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the global feature engine ('feat_eng') control register
 *
 * @param[out] config : Structure instance of bmi423_feat_eng_glob_ctrl
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_feat_eng_glob_ctrl(struct bmi423_feat_eng_glob_ctrl *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feat_eng_glob_ctrl bmi423_reg_get_feat_eng_glob_ctrl
 * \code
 * int8_t bmi423_reg_set_feat_eng_glob_ctrl(const struct bmi423_feat_eng_glob_ctrl *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the global feature engine ('feat_eng') control register
 *
 * @param[in] config : Structure instance of bmi423_feat_eng_glob_ctrl
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_feat_eng_glob_ctrl(const struct bmi423_feat_eng_glob_ctrl *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feature_data_ctrl bmi423_reg_get_feature_data_ctrl
 * \code
 * int8_t bmi423_reg_set_feature_data_ctrl(const struct bmi423_feature_data_ctrl *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the control data exchange with the feature engine.
 *
 * @param[in] config : Structure instance of bmi423_feature_data_ctrl
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_feature_data_ctrl(const struct bmi423_feature_data_ctrl *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_feat_eng_status bmi423_reg_get_feat_eng_status
 * \code
 * int8_t bmi423_reg_get_feat_eng_status(struct bmi423_feat_eng_status *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the feature engine ('feat_eng') Status Register.
 *
 * @param[out] config : Structure instance of bmi423_feat_eng_status
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_feat_eng_status(struct bmi423_feat_eng_status *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_io_if_conf bmi423_reg_get_io_if_conf
 * \code
 * int8_t bmi423_reg_get_io_if_conf(uint8_t *spi_mode, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration register for the serial interface.
 *
 * @param[out] spi_mode : Enable or disable the 3-wire mode for SPI protocol.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_io_if_conf(uint8_t *spi_mode, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_io_if_conf bmi423_reg_get_io_if_conf
 * \code
 * int8_t bmi423_reg_set_io_if_conf(const uint8_t spi_mode, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration register for the serial interface.
 *
 * @param[in] spi_mode : Enable or disable the 3-wire mode for SPI protocol.
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_io_if_conf(const uint8_t spi_mode, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_io_pad_strength bmi423_reg_get_io_pad_strength
 * \code
 * int8_t bmi423_reg_get_io_pad_strength(struct bmi423_io_pad_strength *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration register for the electrical characteristics of the pads
 *
 * @param[out] config : Structure instance of bmi423_io_pad_strength
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_io_pad_strength(struct bmi423_io_pad_strength *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_io_pad_strength bmi423_reg_get_io_pad_strength
 * \code
 * int8_t bmi423_reg_set_io_pad_strength(const struct bmi423_io_pad_strength *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration register for the electrical characteristics of the pads
 *
 * @param[in] config : Structure instance of bmi423_io_pad_strength
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_io_pad_strength(const struct bmi423_io_pad_strength *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_io_odr_deviation bmi423_reg_get_io_odr_deviation
 * \code
 * int8_t bmi423_reg_get_io_odr_deviation(uint8_t *odr_deviation, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the ODR Deviation Trim Register
 *
 * @param[out] odr_deviation : ODR clock deviation. Part-individual signed value. odr_deviation [%] = LSB * 0.084375 %
 *          (-1.35%..+1.27%)
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_io_odr_deviation(uint8_t *odr_deviation, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_err_reg bmi423_reg_get_leg_err_reg
 * \code
 * int8_t bmi423_reg_get_leg_err_reg(struct bmi423_leg_err_reg *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the reports sensor error conditions
 *
 * @param[out] config : Structure instance of bmi423_leg_err_reg
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_leg_err_reg(struct bmi423_leg_err_reg *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_err_reg bmi423_reg_get_leg_err_reg
 * \code
 * int8_t bmi423_reg_clear_leg_err_reg(const struct bmi423_leg_err_reg *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the reports sensor error conditions
 *
 * @param[in] config : Structure instance of bmi423_leg_err_reg
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_clear_leg_err_reg(const struct bmi423_leg_err_reg *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_status bmi423_reg_get_leg_status
 * \code
 * int8_t bmi423_reg_get_leg_status(struct bmi423_leg_status *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the sensor status flags  for 16bit representation
 *
 * @param[out] config : Structure instance of bmi423_leg_status
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_leg_status(struct bmi423_leg_status *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_status bmi423_reg_get_leg_status
 * \code
 * int8_t bmi423_reg_clear_leg_status(const struct bmi423_leg_status *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the sensor status flags  for 16bit representation
 *
 * @param[in] config : Structure instance of bmi423_leg_status
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_clear_leg_status(const struct bmi423_leg_status *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_acc_data_x bmi423_reg_get_leg_acc_data_x
 * \code
 * int8_t bmi423_reg_get_leg_acc_data_x(uint16_t *leg_acc_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration sample, X axis for 16bit representation
 *
 * @param[out] leg_acc_x : Accelerometer X axis for 16bit representation. The data is signed 16 Bit, thus ranging from 0x8001 to
 *          0x7FFF.
 *          If no valid data is available, the reset value is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_leg_acc_data_x(uint16_t *leg_acc_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_acc_data_y bmi423_reg_get_leg_acc_data_y
 * \code
 * int8_t bmi423_reg_get_leg_acc_data_y(uint16_t *leg_acc_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration sample, Y axis for 16bit representation
 *
 * @param[out] leg_acc_y : Accelerometer Y axis for 16bit representation. The data is signed 16 Bit, thus ranging from 0x8001 to
 *          0x7FFF.
 *          If no valid data is available, the reset value is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_leg_acc_data_y(uint16_t *leg_acc_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_acc_data_z bmi423_reg_get_leg_acc_data_z
 * \code
 * int8_t bmi423_reg_get_leg_acc_data_z(uint16_t *leg_acc_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the acceleration sample, Z axis for 16bit representation
 *
 * @param[out] leg_acc_z : Accelerometer Z axis for 16bit representation. The data is signed 16 Bit, thus ranging from 0x8001 to
 *          0x7FFF.
 *          If no valid data is available, the reset value is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_leg_acc_data_z(uint16_t *leg_acc_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_gyr_data_x bmi423_reg_get_leg_gyr_data_x
 * \code
 * int8_t bmi423_reg_get_leg_gyr_data_x(uint16_t *leg_gyr_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope sample, X axis for 16bit representation
 *
 * @param[out] leg_gyr_x : Gyroscope X axis for 16bit representation. The data is signed 16 Bit, thus ranging from 0x8001 to 0x7FFF.
 *          If no valid data is available, the reset value is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_leg_gyr_data_x(uint16_t *leg_gyr_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_gyr_data_y bmi423_reg_get_leg_gyr_data_y
 * \code
 * int8_t bmi423_reg_get_leg_gyr_data_y(uint16_t *leg_gyr_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope sample, Y axis for 16bit representation
 *
 * @param[out] leg_gyr_y : Gyroscope Y axis for 16bit representation. The data is signed 16 Bit, thus ranging from 0x8001 to 0x7FFF.
 *          If no valid data is available, the reset value is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_leg_gyr_data_y(uint16_t *leg_gyr_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_gyr_data_z bmi423_reg_get_leg_gyr_data_z
 * \code
 * int8_t bmi423_reg_get_leg_gyr_data_z(uint16_t *leg_gyr_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope sample, Z axis for 16bit representation
 *
 * @param[out] leg_gyr_z : Gyroscope Z axis for 16bit representation. The data is signed 16 Bit, thus ranging from 0x8001 to 0x7FFF.
 *          If no valid data is available, the reset value is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_leg_gyr_data_z(uint16_t *leg_gyr_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_temp_data bmi423_reg_get_leg_temp_data
 * \code
 * int8_t bmi423_reg_get_leg_temp_data(uint16_t *leg_temperature, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the temperature read-out register for 16bit representation
 *
 * @param[out] leg_temperature : Temperature sensor sample for 16bit representation. T (°C) := leg_temperature/256 + 23. If no valid
 *          data is available, 0x8000 is read.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_leg_temp_data(uint16_t *leg_temperature, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_sensortime_data_lsb bmi423_reg_get_leg_sensortime_data_lsb
 * \code
 * int8_t bmi423_reg_get_leg_sensortime_data_lsb(uint16_t *leg_sensortime_15_0, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the sensor time, least significant word (15:0) for 16bit representation
 *
 * @param[out] leg_sensortime_15_0 : Sensor time data lsb for 16bit representation.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_leg_sensortime_data_lsb(uint16_t *leg_sensortime_15_0, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_leg_sensortime_data_msb bmi423_reg_get_leg_sensortime_data_msb
 * \code
 * int8_t bmi423_reg_get_leg_sensortime_data_msb(uint8_t *leg_sensortime_23_16, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the sensor time, most significant word (23:16) for 16bit representation
 *
 * @param[out] leg_sensortime_23_16 : Sensor time data msb for 16bit representation.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_leg_sensortime_data_msb(uint8_t *leg_sensortime_23_16, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_sat_flags bmi423_reg_get_sat_flags
 * \code
 * int8_t bmi423_reg_get_sat_flags(struct bmi423_sat_flags *config, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the saturation flags for each sensor and axis
 *
 * @param[out] config : Structure instance of bmi423_sat_flags
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_sat_flags(struct bmi423_sat_flags *config, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_gain_x bmi423_reg_get_gyr_gain_x
 * \code
 * int8_t bmi423_reg_get_gyr_gain_x(int8_t *gyr_gain_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope sensitivity re-scale register - Axis X. Persistent value after NVM programming.
 *
 * @param[out] gyr_gain_x : Field for the temperature independent gyroscope re-scale, axis X: signed two's complement, 1 LSB = 0.097
 *          %
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_gain_x(int8_t *gyr_gain_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_gain_x bmi423_reg_get_gyr_gain_x
 * \code
 * int8_t bmi423_reg_set_gyr_gain_x(const int8_t gyr_gain_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyroscope sensitivity re-scale register - Axis X. Persistent value after NVM programming.
 *
 * @param[in] gyr_gain_x : Field for the temperature independent gyroscope re-scale, axis X: signed two's complement, 1 LSB = 0.097
 *          %
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_gain_x(const int8_t gyr_gain_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_gain_y bmi423_reg_get_gyr_gain_y
 * \code
 * int8_t bmi423_reg_get_gyr_gain_y(int8_t *gyr_gain_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope sensitivity re-scale register - Axis Y. Persistent value after NVM programming.
 *
 * @param[out] gyr_gain_y : Field for the temperature independent gyroscope re-scale, axis Y: signed two's complement, 1 LSB = 0.097
 *          %
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_gain_y(int8_t *gyr_gain_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_gain_y bmi423_reg_get_gyr_gain_y
 * \code
 * int8_t bmi423_reg_set_gyr_gain_y(const int8_t gyr_gain_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyroscope sensitivity re-scale register - Axis Y. Persistent value after NVM programming.
 *
 * @param[in] gyr_gain_y : Field for the temperature independent gyroscope re-scale, axis Y: signed two's complement, 1 LSB = 0.097
 *          %
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_gain_y(const int8_t gyr_gain_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_gain_z bmi423_reg_get_gyr_gain_z
 * \code
 * int8_t bmi423_reg_get_gyr_gain_z(int8_t *gyr_gain_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope sensitivity re-scale register - Axis Z. Persistent value after NVM programming.
 *
 * @param[out] gyr_gain_z : Field for the temperature independent gyroscope re-scale, axis Z: signed two's complement, 1 LSB = 0.097
 *          %
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_gain_z(int8_t *gyr_gain_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_gain_z bmi423_reg_get_gyr_gain_z
 * \code
 * int8_t bmi423_reg_set_gyr_gain_z(const int8_t gyr_gain_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyroscope sensitivity re-scale register - Axis Z. Persistent value after NVM programming.
 *
 * @param[in] gyr_gain_z : Field for the temperature independent gyroscope re-scale, axis Z: signed two's complement, 1 LSB = 0.097
 *          %
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_gain_z(const int8_t gyr_gain_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_gain_x bmi423_reg_get_acc_gain_x
 * \code
 * int8_t bmi423_reg_get_acc_gain_x(int8_t *acc_gain_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer sensitivity re-scale register - Axis X
 *
 * @param[out] acc_gain_x : Field for the temperature independent accelerometer re-scale, axis X: signed two's complement, 1 LSB =
 *          0.097 %
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_gain_x(int8_t *acc_gain_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_gain_x bmi423_reg_get_acc_gain_x
 * \code
 * int8_t bmi423_reg_set_acc_gain_x(const int8_t acc_gain_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer sensitivity re-scale register - Axis X
 *
 * @param[in] acc_gain_x : Field for the temperature independent accelerometer re-scale, axis X: signed two's complement, 1 LSB =
 *          0.097 %
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_gain_x(const int8_t acc_gain_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_gain_y bmi423_reg_get_acc_gain_y
 * \code
 * int8_t bmi423_reg_get_acc_gain_y(int8_t *acc_gain_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer sensitivity re-scale register - Axis Y
 *
 * @param[out] acc_gain_y : Field for the temperature independent accelerometer re-scale, axis Y: signed two's complement, 1 LSB =
 *          0.097 %
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_gain_y(int8_t *acc_gain_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_gain_y bmi423_reg_get_acc_gain_y
 * \code
 * int8_t bmi423_reg_set_acc_gain_y(const int8_t acc_gain_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer sensitivity re-scale register - Axis Y
 *
 * @param[in] acc_gain_y : Field for the temperature independent accelerometer re-scale, axis Y: signed two's complement, 1 LSB =
 *          0.097 %
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_gain_y(const int8_t acc_gain_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_gain_z bmi423_reg_get_acc_gain_z
 * \code
 * int8_t bmi423_reg_get_acc_gain_z(int8_t *acc_gain_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer sensitivity re-scale register - Axis Z
 *
 * @param[out] acc_gain_z : Field for the temperature independent accelerometer re-scale, axis Z: signed two's complement, 1 LSB =
 *          0.097 %
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_gain_z(int8_t *acc_gain_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_gain_z bmi423_reg_get_acc_gain_z
 * \code
 * int8_t bmi423_reg_set_acc_gain_z(const int8_t acc_gain_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer sensitivity re-scale register - Axis Z
 *
 * @param[in] acc_gain_z : Field for the temperature independent accelerometer re-scale, axis Z: signed two's complement, 1 LSB =
 *          0.097 %
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_gain_z(const int8_t acc_gain_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_x bmi423_reg_get_gyr_offs_x
 * \code
 * int8_t bmi423_reg_get_gyr_offs_x(int8_t *gyr_offs_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope offset compensation register - Axis X. Persistent value after NVM programming.
 *
 * @param[out] gyr_offs_x : Field for the gyroscope offset compensation, axis X: signed two's complement, 1 LSB = 122 mdps (value
 *          can only be read or written while gyr_mode is not off).
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_offs_x(int8_t *gyr_offs_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_x bmi423_reg_get_gyr_offs_x
 * \code
 * int8_t bmi423_reg_set_gyr_offs_x(const int8_t gyr_offs_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyroscope offset compensation register - Axis X. Persistent value after NVM programming.
 *
 * @param[in] gyr_offs_x : Field for the gyroscope offset compensation, axis X: signed two's complement, 1 LSB = 122 mdps (value
 *          can only be read or written while gyr_mode is not off).
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_offs_x(const int8_t gyr_offs_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_y bmi423_reg_get_gyr_offs_y
 * \code
 * int8_t bmi423_reg_get_gyr_offs_y(int8_t *gyr_offs_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope offset compensation register - Axis Y. Persistent value after NVM programming.
 *
 * @param[out] gyr_offs_y : Field for the gyroscope offset compensation, axis Y: signed two's complement, 1 LSB = 122 mdps (value
 *          can only be read or written while gyr_mode is not off).
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_offs_y(int8_t *gyr_offs_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_y bmi423_reg_get_gyr_offs_y
 * \code
 * int8_t bmi423_reg_set_gyr_offs_y(const int8_t gyr_offs_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyroscope offset compensation register - Axis Y. Persistent value after NVM programming.
 *
 * @param[in] gyr_offs_y : Field for the gyroscope offset compensation, axis Y: signed two's complement, 1 LSB = 122 mdps (value
 *          can only be read or written while gyr_mode is not off).
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_offs_y(const int8_t gyr_offs_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_z bmi423_reg_get_gyr_offs_z
 * \code
 * int8_t bmi423_reg_get_gyr_offs_z(int8_t *gyr_offs_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the gyroscope offset compensation register - Axis Z. Persistent value after NVM programming.
 *
 * @param[out] gyr_offs_z : Field for the gyroscope offset compensation, axis Z: signed two's complement, 1 LSB = 122 mdps (value
 *          can only be read or written while gyr_mode is not off).
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_gyr_offs_z(int8_t *gyr_offs_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_gyr_offs_z bmi423_reg_get_gyr_offs_z
 * \code
 * int8_t bmi423_reg_set_gyr_offs_z(const int8_t gyr_offs_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the gyroscope offset compensation register - Axis Z. Persistent value after NVM programming.
 *
 * @param[in] gyr_offs_z : Field for the gyroscope offset compensation, axis Z: signed two's complement, 1 LSB = 122 mdps (value
 *          can only be read or written while gyr_mode is not off).
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_gyr_offs_z(const int8_t gyr_offs_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_32g_x bmi423_reg_get_acc_offs_32g_x
 * \code
 * int8_t bmi423_reg_get_acc_offs_32g_x(int8_t *acc_offs_32g_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset compensation register for 32G range - Axis X. Persistent value after NVM programming.
 *
 * @param[out] acc_offs_32g_x : Field for the accelerometer offset compensation for 32G range, axis X: signed two's complement, 1
 *          LSB = 7.81 mg
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_32g_x(int8_t *acc_offs_32g_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_32g_x bmi423_reg_get_acc_offs_32g_x
 * \code
 * int8_t bmi423_reg_set_acc_offs_32g_x(const int8_t acc_offs_32g_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset compensation register for 32G range - Axis X. Persistent value after NVM programming.
 *
 * @param[in] acc_offs_32g_x : Field for the accelerometer offset compensation for 32G range, axis X: signed two's complement, 1
 *          LSB = 7.81 mg
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_32g_x(const int8_t acc_offs_32g_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_32g_y bmi423_reg_get_acc_offs_32g_y
 * \code
 * int8_t bmi423_reg_get_acc_offs_32g_y(int8_t *acc_offs_32g_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset compensation register for 32G range - Axis Y. Persistent value after NVM programming.
 *
 * @param[out] acc_offs_32g_y : Field for the accelerometer offset compensation for 32G range, axis Y: signed two's complement, 1
 *          LSB = 7.81 mg
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_32g_y(int8_t *acc_offs_32g_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_32g_y bmi423_reg_get_acc_offs_32g_y
 * \code
 * int8_t bmi423_reg_set_acc_offs_32g_y(const int8_t acc_offs_32g_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset compensation register for 32G range - Axis Y. Persistent value after NVM programming.
 *
 * @param[in] acc_offs_32g_y : Field for the accelerometer offset compensation for 32G range, axis Y: signed two's complement, 1
 *          LSB = 7.81 mg
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_32g_y(const int8_t acc_offs_32g_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_32g_z bmi423_reg_get_acc_offs_32g_z
 * \code
 * int8_t bmi423_reg_get_acc_offs_32g_z(int8_t *acc_offs_32g_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset compensation register for 32G range - Axis Z. Persistent value after NVM programming.
 *
 * @param[out] acc_offs_32g_z : Field for the accelerometer offset compensation for 32G range, axis Y: signed two's complement, 1
 *          LSB = 7.81 mg
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_32g_z(int8_t *acc_offs_32g_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_32g_z bmi423_reg_get_acc_offs_32g_z
 * \code
 * int8_t bmi423_reg_set_acc_offs_32g_z(const int8_t acc_offs_32g_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset compensation register for 32G range - Axis Z. Persistent value after NVM programming.
 *
 * @param[in] acc_offs_32g_z : Field for the accelerometer offset compensation for 32G range, axis Y: signed two's complement, 1
 *          LSB = 7.81 mg
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_32g_z(const int8_t acc_offs_32g_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_8g_x bmi423_reg_get_acc_offs_8g_x
 * \code
 * int8_t bmi423_reg_get_acc_offs_8g_x(int8_t *acc_offs_8g_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset compensation register for 8G range - Axis X. Persistent value after NVM programming.
 *
 * @param[out] acc_offs_8g_x : Field for the accelerometer offset compensation for 8G range, axis X: signed two's complement, 1 LSB
 *          = 1.95 mg
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_8g_x(int8_t *acc_offs_8g_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_8g_x bmi423_reg_get_acc_offs_8g_x
 * \code
 * int8_t bmi423_reg_set_acc_offs_8g_x(const int8_t acc_offs_8g_x, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset compensation register for 8G range - Axis X. Persistent value after NVM programming.
 *
 * @param[in] acc_offs_8g_x : Field for the accelerometer offset compensation for 8G range, axis X: signed two's complement, 1 LSB
 *          = 1.95 mg
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_8g_x(const int8_t acc_offs_8g_x, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_8g_y bmi423_reg_get_acc_offs_8g_y
 * \code
 * int8_t bmi423_reg_get_acc_offs_8g_y(int8_t *acc_offs_8g_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset compensation register for 8G range - Axis Y. Persistent value after NVM programming.
 *
 * @param[out] acc_offs_8g_y : Field for the accelerometer offset compensation for 8G range, axis Y: signed two's complement, 1 LSB
 *          = 1.95 mg
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_8g_y(int8_t *acc_offs_8g_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_8g_y bmi423_reg_get_acc_offs_8g_y
 * \code
 * int8_t bmi423_reg_set_acc_offs_8g_y(const int8_t acc_offs_8g_y, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset compensation register for 8G range - Axis Y. Persistent value after NVM programming.
 *
 * @param[in] acc_offs_8g_y : Field for the accelerometer offset compensation for 8G range, axis Y: signed two's complement, 1 LSB
 *          = 1.95 mg
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_8g_y(const int8_t acc_offs_8g_y, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_8g_z bmi423_reg_get_acc_offs_8g_z
 * \code
 * int8_t bmi423_reg_get_acc_offs_8g_z(int8_t *acc_offs_8g_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the accelerometer offset compensation register for 8G range - Axis Z. Persistent value after NVM programming.
 *
 * @param[out] acc_offs_8g_z : Field for the accelerometer offset compensation for 8G range, axis Z: signed two's complement, 1 LSB
 *          = 1.95 mg
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_acc_offs_8g_z(int8_t *acc_offs_8g_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_acc_offs_8g_z bmi423_reg_get_acc_offs_8g_z
 * \code
 * int8_t bmi423_reg_set_acc_offs_8g_z(const int8_t acc_offs_8g_z, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the accelerometer offset compensation register for 8G range - Axis Z. Persistent value after NVM programming.
 *
 * @param[in] acc_offs_8g_z : Field for the accelerometer offset compensation for 8G range, axis Z: signed two's complement, 1 LSB
 *          = 1.95 mg
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_acc_offs_8g_z(const int8_t acc_offs_8g_z, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_legacy_conf bmi423_reg_get_legacy_conf
 * \code
 * int8_t bmi423_reg_get_legacy_conf(uint8_t *legacy_range_conf, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the configuration register for output data bit-width
 *
 * @param[out] legacy_range_conf : 16bit representation limits output data width of accelerometer and gyroscope to 16bit (regular:
 *          24bit) and enables otherwise unnecessary ranges. This affects also the FIFO frame format!
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_legacy_conf(uint8_t *legacy_range_conf, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_legacy_conf bmi423_reg_get_legacy_conf
 * \code
 * int8_t bmi423_reg_set_legacy_conf(const uint8_t legacy_range_conf, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the configuration register for output data bit-width
 *
 * @param[in] legacy_range_conf : 16bit representation limits output data width of accelerometer and gyroscope to 16bit (regular:
 *          24bit) and enables otherwise unnecessary ranges. This affects also the FIFO frame format!
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_legacy_conf(const uint8_t legacy_range_conf, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_pwr_conf bmi423_reg_get_pwr_conf
 * \code
 * int8_t bmi423_reg_get_pwr_conf(uint8_t *adv_power_save, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to get the power mode configuration register
 *
 * @param[out] adv_power_save : Advanced power save
 *          If set: allows automatic disabling of all internal clocks if no sensor is enabled.
 * @param[in]  dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_get_pwr_conf(uint8_t *adv_power_save, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_pwr_conf bmi423_reg_get_pwr_conf
 * \code
 * int8_t bmi423_reg_set_pwr_conf(const uint8_t adv_power_save, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the power mode configuration register
 *
 * @param[in] adv_power_save : Advanced power save
 *          If set: allows automatic disabling of all internal clocks if no sensor is enabled.
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_pwr_conf(const uint8_t adv_power_save, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_reg_get_cmd bmi423_reg_get_cmd
 * \code
 * int8_t bmi423_reg_set_cmd(const uint16_t cmd, struct bmi423_dev *dev);
 * \endcode
 * @details This API carries the provision to set the command Register
 *
 * @param[in] cmd : Available commands (Note: Register will always return 0x00 as read result):
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_reg_set_cmd(const uint16_t cmd, struct bmi423_dev *dev);

#ifdef __cplusplus
}
#endif /* End of CPP guard */

#endif /*_BMI423_REG_H */
