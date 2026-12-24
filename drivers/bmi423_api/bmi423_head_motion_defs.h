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
* @file       bmi423_head_motion_defs.h
* @date       2026-09-11
* @version    v2.9.0
*
*/

#ifndef _BMI423_HEAD_MOTION_DEFS_H
#define _BMI423_HEAD_MOTION_DEFS_H

/*! CPP guard */
#ifdef __cplusplus
extern "C" {
#endif

/****************************** HEADER FILES **********************************/

#include <stdint.h>
#include <stddef.h>

/********************* MACROS TO DEFINE REGISTER ADDRESS *********************/

/*! INT1 Status Register.
 * This register is clear-on-read or clear-on-write configurable. */
#define BMI423_HEAD_MOTION_REG_USR_INT_STATUS_INT1                                         UINT8_C(0x18)

/*! INT2 Status Register.
 * This register is clear-on-read or clear-on-write configurable. */
#define BMI423_HEAD_MOTION_REG_USR_INT_STATUS_INT2                                         UINT8_C(0x19)

/*! I3C IBI Status Register.
 * This register is clear-on-read or clear-on-write configurable. */
#define BMI423_HEAD_MOTION_REG_USR_INT_STATUS_IBI                                          UINT8_C(0x1A)

/*! Feature status information register 1 */
#define BMI423_HEAD_MOTION_REG_USR_FEATURE_STATUS_1                                        UINT8_C(0x1C)

/*! Feature configuration register (requires feature_io_sync to be written to 0b1 before written value can be
 * read-back). */
#define BMI423_HEAD_MOTION_REG_USR_FEATURE_IO_2                                            UINT8_C(0x21)

/*! Interrupt Mapping Register for outputs provided by the feature engine (’feat_eng’). */
#define BMI423_HEAD_MOTION_REG_USR_INT_MAP_FEAT_ENG                                        UINT8_C(0x36)

/*! Execution sample rate of activity recognizer, multi-tap detector, VAD, IMU fusion */
#define BMI423_HEAD_MOTION_REG_FEATURE_ODR_FEATURE_ODR_3                                   UINT8_C(0x05)

/*! Head Misalignment Calibrator Parameters */
#define BMI423_HEAD_MOTION_REG_HMC_INPUT_CFG_HMC_CALIB_PARAMS                              UINT8_C(0x3B)

/*! Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X0_LSB)and Head Misalignment Correction Quaternion
 * Input(HMC_Vector_X_LSB). */
#define BMI423_HEAD_MOTION_REG_HMC_INPUT_CFG_HMC_IN_X_LSB                                  UINT8_C(0x3C)

/*! Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X0_MSB)and Head Misalignment Correction Quaternion
 * Input(HMC_Vector_X_MSB) */
#define BMI423_HEAD_MOTION_REG_HMC_INPUT_CFG_HMC_IN_X_MSB                                  UINT8_C(0x3D)

/*! Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X1_LSB)and Head Misalignment Correction Quaternion
 * Input(HMC_Vector_Y_LSB) */
#define BMI423_HEAD_MOTION_REG_HMC_INPUT_CFG_HMC_IN_Y_LSB                                  UINT8_C(0x3E)

/*! Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X1_MSB)and Head Misalignment Correction Quaternion
 * Input(HMC_Vector_Y_MSB) */
#define BMI423_HEAD_MOTION_REG_HMC_INPUT_CFG_HMC_IN_Y_MSB                                  UINT8_C(0x3F)

/*! Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X2_LSB)and Head Misalignment Correction Quaternion
 * Input(HMC_Vector_Z_LSB) */
#define BMI423_HEAD_MOTION_REG_HMC_INPUT_CFG_HMC_IN_Z_LSB                                  UINT8_C(0x40)

/*! Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X2_MSB)and Head Misalignment Correction Quaternion
 * Input(HMC_Vector_Z_MSB) */
#define BMI423_HEAD_MOTION_REG_HMC_INPUT_CFG_HMC_IN_Z_MSB                                  UINT8_C(0x41)

/*! Head Misalignment Correction Quaternion Input(HMC_Scalar_W_LSB) */
#define BMI423_HEAD_MOTION_REG_HMC_INPUT_CFG_HMC_IN_W_LSB                                  UINT8_C(0x42)

/*! Head Misalignment Correction Quaternion Input(HMC_Scalar_W_MSB) */
#define BMI423_HEAD_MOTION_REG_HMC_INPUT_CFG_HMC_IN_W_MSB                                  UINT8_C(0x43)

/*! Angular rate threshold for shake detection */
#define BMI423_HEAD_MOTION_REG_HG_INPUT_CFG_SETTING_1                                      UINT8_C(0x45)

/*! Angular rate threshold for nod detection */
#define BMI423_HEAD_MOTION_REG_HG_INPUT_CFG_SETTING_2                                      UINT8_C(0x46)

/*! Angular rate threshold for tilt detection */
#define BMI423_HEAD_MOTION_REG_HG_INPUT_CFG_SETTING_3                                      UINT8_C(0x47)

/*! Minimum duration of motion required for shake detection */
#define BMI423_HEAD_MOTION_REG_HG_INPUT_CFG_SETTING_4                                      UINT8_C(0x48)

/*! Minimum duration of motion required for nod detection */
#define BMI423_HEAD_MOTION_REG_HG_INPUT_CFG_SETTING_5                                      UINT8_C(0x49)

/*! Minimum duration of motion required for tilt detection */
#define BMI423_HEAD_MOTION_REG_HG_INPUT_CFG_SETTING_6                                      UINT8_C(0x4A)

/*! Maximum duration a confirmed head gesture output is held before being automatically cleared back to HG_GESTURE_NONE
 * */
#define BMI423_HEAD_MOTION_REG_HG_INPUT_CFG_SETTING_7                                      UINT8_C(0x44)

/*! Gyro offset calibrator configuration */
#define BMI423_HEAD_MOTION_REG_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_1                       UINT8_C(0x6F)

/*! Gyro offset calibrator configuration */
#define BMI423_HEAD_MOTION_REG_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_2                       UINT8_C(0x70)

/*! Gyro offset calibrator configuration */
#define BMI423_HEAD_MOTION_REG_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_3                       UINT8_C(0x71)

/*! Gyro offset calibrator configuration */
#define BMI423_HEAD_MOTION_REG_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_4                       UINT8_C(0x72)

/*! Gyro offset calibrator configuration */
#define BMI423_HEAD_MOTION_REG_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_5                       UINT8_C(0x73)

/*! Gyro offset calibrator configuration */
#define BMI423_HEAD_MOTION_REG_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_6                       UINT8_C(0x74)

/*! Gyro offset calibrator configuration */
#define BMI423_HEAD_MOTION_REG_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_7                       UINT8_C(0x75)

/*! Gyro offset calibrator configuration */
#define BMI423_HEAD_MOTION_REG_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_8                       UINT8_C(0x76)

/*! Gyro offset calibrator configuration */
#define BMI423_HEAD_MOTION_REG_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_9                       UINT8_C(0x77)

/*! Offset value obtained by gyroscope self-calibration on x-axis MSB */
#define BMI423_HEAD_MOTION_REG_GYR_SC_RESULT_GYR_SC_OFFS_X_MSB                             UINT8_C(0x96)

/*! Offset value obtained by gyroscope self-calibration on y-axis MSB */
#define BMI423_HEAD_MOTION_REG_GYR_SC_RESULT_GYR_SC_OFFS_Y_MSB                             UINT8_C(0x97)

/*! Offset value obtained by gyroscope self-calibration on z-axis MSB */
#define BMI423_HEAD_MOTION_REG_GYR_SC_RESULT_GYR_SC_OFFS_Z_MSB                             UINT8_C(0x98)

/*! Offset value obtained by gyroscope self-calibration on x-axis LSB */
#define BMI423_HEAD_MOTION_REG_GYR_SC_RESULT_GYR_SC_OFFS_X_LSB                             UINT8_C(0x9A)

/*! Offset value obtained by gyroscope self-calibration on y-axis LSB */
#define BMI423_HEAD_MOTION_REG_GYR_SC_RESULT_GYR_SC_OFFS_Y_LSB                             UINT8_C(0x9B)

/*! Offset value obtained by gyroscope self-calibration on z-axis LSB */
#define BMI423_HEAD_MOTION_REG_GYR_SC_RESULT_GYR_SC_OFFS_Z_LSB                             UINT8_C(0x9C)

/*! HMC Output Quaternion Vector X - LSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HMC_OUT_X_LSB                                   UINT8_C(0xA8)

/*! HMC Output Quaternion Vector X - MSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HMC_OUT_X_MSB                                   UINT8_C(0xA9)

/*! HMC Output Quaternion Vector Y - LSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HMC_OUT_Y_LSB                                   UINT8_C(0xAA)

/*! HMC Output Quaternion Vector Y - MSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HMC_OUT_Y_MSB                                   UINT8_C(0xAB)

/*! HMC Output Quaternion Vector Z - LSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HMC_OUT_Z_LSB                                   UINT8_C(0xAC)

/*! HMC Output Quaternion Vector Z - MSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HMC_OUT_Z_MSB                                   UINT8_C(0xAD)

/*! HMC Output Quaternion Scalar W - LSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HMC_OUT_W_LSB                                   UINT8_C(0xAE)

/*! HMC Output Quaternion Scalar W - MSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HMC_OUT_W_MSB                                   UINT8_C(0xAF)

/*! Head Orientation Quaternion Vector X - LSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HO_OUT_X_LSB                                    UINT8_C(0xB0)

/*! Head Orientation Quaternion Vector X - MSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HO_OUT_X_MSB                                    UINT8_C(0xB1)

/*! Head Orientation Quaternion Vector Y - LSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HO_OUT_Y_LSB                                    UINT8_C(0xB2)

/*! Head Orientation Quaternion Vector Y - MSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HO_OUT_Y_MSB                                    UINT8_C(0xB3)

/*! Head Orientation Quaternion Vector Z - LSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HO_OUT_Z_LSB                                    UINT8_C(0xB4)

/*! Head Orientation Quaternion Vector Z - MSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HO_OUT_Z_MSB                                    UINT8_C(0xB5)

/*! Head Orientation Quaternion Scalar W - LSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HO_OUT_W_LSB                                    UINT8_C(0xB6)

/*! Head Orientation Quaternion Scalar W - MSB */
#define BMI423_HEAD_MOTION_REG_HEAD_MOTION_HO_OUT_W_MSB                                    UINT8_C(0xB7)

/******************* MACROS TO DEFINE REGISTER BIT MASKING ********************/

/*! Head orientation interrupt status */
#define BMI423_USR_INT_STATUS_INT1_HEAD_ORIENT_INT1_MSK                                    UINT16_C(0x800)
#define BMI423_USR_INT_STATUS_INT1_HEAD_ORIENT_INT1_POS                                    UINT8_C(0x0B)

/*! Head gesture interrupt status */
#define BMI423_USR_INT_STATUS_INT1_HEAD_GEST_INT1_MSK                                      UINT16_C(0x1000)
#define BMI423_USR_INT_STATUS_INT1_HEAD_GEST_INT1_POS                                      UINT8_C(0x0C)

/*! Gyro offset calibrator interrupt status */
#define BMI423_USR_INT_STATUS_INT1_GYR_OFF_CALIB_INT1_MSK                                  UINT16_C(0x4000)
#define BMI423_USR_INT_STATUS_INT1_GYR_OFF_CALIB_INT1_POS                                  UINT8_C(0x0E)

/*! Head orientation interrupt status */
#define BMI423_USR_INT_STATUS_INT2_HEAD_ORIENT_INT2_MSK                                    UINT16_C(0x800)
#define BMI423_USR_INT_STATUS_INT2_HEAD_ORIENT_INT2_POS                                    UINT8_C(0x0B)

/*! Head gesture interrupt status */
#define BMI423_USR_INT_STATUS_INT2_HEAD_GESTURE_INT2_MSK                                   UINT16_C(0x1000)
#define BMI423_USR_INT_STATUS_INT2_HEAD_GESTURE_INT2_POS                                   UINT8_C(0x0C)

/*! Gyro offset calibrator interrupt status */
#define BMI423_USR_INT_STATUS_INT2_GYR_OFF_CALIB_INT2_MSK                                  UINT16_C(0x4000)
#define BMI423_USR_INT_STATUS_INT2_GYR_OFF_CALIB_INT2_POS                                  UINT8_C(0x0E)

/*! Head orientation interrupt status */
#define BMI423_USR_INT_STATUS_IBI_HEAD_ORIENT_IBI_MSK                                      UINT16_C(0x800)
#define BMI423_USR_INT_STATUS_IBI_HEAD_ORIENT_IBI_POS                                      UINT8_C(0x0B)

/*! Head gesture interrupt status */
#define BMI423_USR_INT_STATUS_IBI_HEAD_GESTURE_IBI_MSK                                     UINT16_C(0x1000)
#define BMI423_USR_INT_STATUS_IBI_HEAD_GESTURE_IBI_POS                                     UINT8_C(0x0C)

/*! Gyro offset calibrator interrupt status */
#define BMI423_USR_INT_STATUS_IBI_GYR_OFF_CALIB_IBI_MSK                                    UINT16_C(0x4000)
#define BMI423_USR_INT_STATUS_IBI_GYR_OFF_CALIB_IBI_POS                                    UINT8_C(0x0E)

/*! Head gesture output */
#define BMI423_USR_FEATURE_STATUS_1_HEAD_GESTURE_MSK                                       UINT8_C(0x70)
#define BMI423_USR_FEATURE_STATUS_1_HEAD_GESTURE_POS                                       UINT8_C(0x04)

/*! Enable / disable the Head orientation */
#define BMI423_USR_FEATURE_IO_2_EN_HEAD_ORIENTATION_MSK                                    UINT16_C(0x400)
#define BMI423_USR_FEATURE_IO_2_EN_HEAD_ORIENTATION_POS                                    UINT8_C(0x0A)

/*! Enable / disable the head gesture detector */
#define BMI423_USR_FEATURE_IO_2_EN_HEAD_GESTURE_MSK                                        UINT16_C(0x800)
#define BMI423_USR_FEATURE_IO_2_EN_HEAD_GESTURE_POS                                        UINT8_C(0x0B)

/*! Enable / disable the Gyro offset calibrator */
#define BMI423_USR_FEATURE_IO_2_EN_GYR_OFF_CALIB_MSK                                       UINT16_C(0x1000)
#define BMI423_USR_FEATURE_IO_2_EN_GYR_OFF_CALIB_POS                                       UINT8_C(0x0C)

/*! Head orientation interrupt mapping */
#define BMI423_USR_INT_MAP_FEAT_ENG_HEAD_ORIENT_INT_MAP_MSK                                UINT8_C(0xC0)
#define BMI423_USR_INT_MAP_FEAT_ENG_HEAD_ORIENT_INT_MAP_POS                                UINT8_C(0x06)

/*! Head gesture interrupt mapping */
#define BMI423_USR_INT_MAP_FEAT_ENG_HEAD_GEST_INT_MAP_MSK                                  UINT16_C(0x300)
#define BMI423_USR_INT_MAP_FEAT_ENG_HEAD_GEST_INT_MAP_POS                                  UINT8_C(0x08)

/*! Gyro offset calibrator interrupt mapping */
#define BMI423_USR_INT_MAP_FEAT_ENG_GYR_OFF_CALIB_INT_MAP_MSK                              UINT16_C(0x3000)
#define BMI423_USR_INT_MAP_FEAT_ENG_GYR_OFF_CALIB_INT_MAP_POS                              UINT8_C(0x0C)

/*! Operating sample rate of head motion */
#define BMI423_FEATURE_ODR_FEATURE_ODR_3_HEAD_MOTION_SAMPLE_RATE_MSK                       UINT16_C(0xF000)
#define BMI423_FEATURE_ODR_FEATURE_ODR_3_HEAD_MOTION_SAMPLE_RATE_POS                       UINT8_C(0x0C)

/*! HMC Calibration Mode */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_MODE_MSK                                     UINT8_C(0x03)
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_MODE_POS                                     UINT8_C(0x00)

/*! Trigger HMC Calibration (as per selected mode in mode parameter) */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_TRIGGER_MSK                            UINT8_C(0x04)
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_TRIGGER_POS                            UINT8_C(0x02)

/*! HMC Calibration Status */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_STATUS_MSK                             UINT8_C(0x18)
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_STATUS_POS                             UINT8_C(0x03)

/*! Enable or disable initial heading correction */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_INITIAL_HEAD_CORR_EN_MSK                     UINT8_C(0x20)
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_INITIAL_HEAD_CORR_EN_POS                     UINT8_C(0x05)

/*! Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X0_LSB)and Head Misalignment Correction Quaternion
 * Input(HMC_Vector_X_LSB) */
#define BMI423_HMC_INPUT_CFG_HMC_IN_X_LSB_QUAT_X_15_0_MSK                                  UINT16_C(0xFFFF)
#define BMI423_HMC_INPUT_CFG_HMC_IN_X_LSB_QUAT_X_15_0_POS                                  UINT8_C(0x00)

/*! Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X0_MSB)and Head Misalignment Correction Quaternion
 * Input(HMC_Vector_X_MSB) */
#define BMI423_HMC_INPUT_CFG_HMC_IN_X_MSB_QUAT_X_31_16_MSK                                 UINT16_C(0xFFFF)
#define BMI423_HMC_INPUT_CFG_HMC_IN_X_MSB_QUAT_X_31_16_POS                                 UINT8_C(0x00)

/*! Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X1_LSB)and Head Misalignment Correction Quaternion
 * Input(HMC_Vector_Y_LSB) */
#define BMI423_HMC_INPUT_CFG_HMC_IN_Y_LSB_QUAT_Y_15_0_MSK                                  UINT16_C(0xFFFF)
#define BMI423_HMC_INPUT_CFG_HMC_IN_Y_LSB_QUAT_Y_15_0_POS                                  UINT8_C(0x00)

/*! Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X1_MSB)and Head Misalignment Correction Quaternion
 * Input(HMC_Vector_Y_MSB) */
#define BMI423_HMC_INPUT_CFG_HMC_IN_Y_MSB_QUAT_Y_31_16_MSK                                 UINT16_C(0xFFFF)
#define BMI423_HMC_INPUT_CFG_HMC_IN_Y_MSB_QUAT_Y_31_16_POS                                 UINT8_C(0x00)

/*! Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X2_LSB)and Head Misalignment Correction Quaternion
 * Input(HMC_Vector_Z_LSB) */
#define BMI423_HMC_INPUT_CFG_HMC_IN_Z_LSB_QUAT_Z_15_0_MSK                                  UINT16_C(0xFFFF)
#define BMI423_HMC_INPUT_CFG_HMC_IN_Z_LSB_QUAT_Z_15_0_POS                                  UINT8_C(0x00)

/*! Head Misalignment Semi-Automatic Calibration Input(Semi_Vector_X2_MSB)and Head Misalignment Correction Quaternion
 * Input(HMC_Vector_Z_MSB) */
#define BMI423_HMC_INPUT_CFG_HMC_IN_Z_MSB_QUAT_Z_31_16_MSK                                 UINT16_C(0xFFFF)
#define BMI423_HMC_INPUT_CFG_HMC_IN_Z_MSB_QUAT_Z_31_16_POS                                 UINT8_C(0x00)

/*! Head Misalignment Correction Quaternion Input(HMC_Scalar_W_LSB) */
#define BMI423_HMC_INPUT_CFG_HMC_IN_W_LSB_QUAT_W_15_0_MSK                                  UINT16_C(0xFFFF)
#define BMI423_HMC_INPUT_CFG_HMC_IN_W_LSB_QUAT_W_15_0_POS                                  UINT8_C(0x00)

/*! Head Misalignment Correction Quaternion Input(HMC_Scalar_W_MSB) */
#define BMI423_HMC_INPUT_CFG_HMC_IN_W_MSB_QUAT_W_31_16_MSK                                 UINT16_C(0xFFFF)
#define BMI423_HMC_INPUT_CFG_HMC_IN_W_MSB_QUAT_W_31_16_POS                                 UINT8_C(0x00)

/*! Angular rate threshold for shake detection */
#define BMI423_HG_INPUT_CFG_SETTING_1_THRES_PRIM_MOT_SHAKE_MSK                             UINT16_C(0xFFFF)
#define BMI423_HG_INPUT_CFG_SETTING_1_THRES_PRIM_MOT_SHAKE_POS                             UINT8_C(0x00)

/*! Angular rate threshold for nod detection */
#define BMI423_HG_INPUT_CFG_SETTING_2_THRES_PRIM_MOT_NOD_MSK                               UINT16_C(0xFFFF)
#define BMI423_HG_INPUT_CFG_SETTING_2_THRES_PRIM_MOT_NOD_POS                               UINT8_C(0x00)

/*! Angular rate threshold for tilt detection */
#define BMI423_HG_INPUT_CFG_SETTING_3_THRES_PRIM_MOT_TILT_MSK                              UINT16_C(0xFFFF)
#define BMI423_HG_INPUT_CFG_SETTING_3_THRES_PRIM_MOT_TILT_POS                              UINT8_C(0x00)

/*! Minimum duration of motion required for shake detection */
#define BMI423_HG_INPUT_CFG_SETTING_4_T_PARAM_SHAKE_MSK                                    UINT16_C(0xFFFF)
#define BMI423_HG_INPUT_CFG_SETTING_4_T_PARAM_SHAKE_POS                                    UINT8_C(0x00)

/*! Minimum duration of motion required for nod detection */
#define BMI423_HG_INPUT_CFG_SETTING_5_T_PARAM_NOD_MSK                                      UINT16_C(0xFFFF)
#define BMI423_HG_INPUT_CFG_SETTING_5_T_PARAM_NOD_POS                                      UINT8_C(0x00)

/*! Minimum duration of motion required for tilt detection */
#define BMI423_HG_INPUT_CFG_SETTING_6_T_PARAM_TILT_MSK                                     UINT16_C(0xFFFF)
#define BMI423_HG_INPUT_CFG_SETTING_6_T_PARAM_TILT_POS                                     UINT8_C(0x00)

/*! Maximum duration a confirmed head gesture output is held before
 *        being automatically cleared back to HG_GESTURE_NONE */
#define BMI423_HG_INPUT_CFG_SETTING_7_T_PARAM_OUTPUT_MSK                                   UINT16_C(0xFFFF)
#define BMI423_HG_INPUT_CFG_SETTING_7_T_PARAM_OUTPUT_POS                                   UINT8_C(0x00)

/*! Restore the offset of gyroscope from the output */
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_1_INIT_OFFSET_MSK                       UINT8_C(0x01)
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_1_INIT_OFFSET_POS                       UINT8_C(0x00)

/*! Decimation factor for mean estimation of angular rate */
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_1_DECIMATION_FACTOR_MSK                 UINT8_C(0x1E)
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_1_DECIMATION_FACTOR_POS                 UINT8_C(0x01)

/*! Minimum step size for update of gyroscope bias */
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_1_GYRO_BIAS_UPDATE_MIN_MSK              UINT16_C(0xFE0)
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_1_GYRO_BIAS_UPDATE_MIN_POS              UINT8_C(0x05)

/*! Maximum step size for update of gyroscope bias */
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_2_GYRO_BIAS_UPDATE_MAX_MSK              UINT16_C(0x3FF)
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_2_GYRO_BIAS_UPDATE_MAX_POS              UINT8_C(0x00)

/*! Standard deviation threshold 1 */
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_3_STD_THRES_1_MSK                       UINT16_C(0xFFFF)
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_3_STD_THRES_1_POS                       UINT8_C(0x00)

/*! Standard deviation threshold 2 */
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_4_STD_THRES_2_MSK                       UINT16_C(0xFFFF)
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_4_STD_THRES_2_POS                       UINT8_C(0x00)

/*! Standard deviation threshold 3 */
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_5_STD_THRES_3_MSK                       UINT16_C(0xFFFF)
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_5_STD_THRES_3_POS                       UINT8_C(0x00)

/*! Coefficient for exponential smoothening filter */
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_6_DECAY_FILT_COEFF_1_MSK                UINT16_C(0xFFFF)
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_6_DECAY_FILT_COEFF_1_POS                UINT8_C(0x00)

/*! Smoothening coefficient for filtering */
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_7_DECAY_FILT_COEFF_2_MSK                UINT16_C(0xFFFF)
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_7_DECAY_FILT_COEFF_2_POS                UINT8_C(0x00)

/*! Smoothening coefficient for filtering */
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_8_DECAY_FILT_COEFF_3_MSK                UINT16_C(0xFFFF)
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_8_DECAY_FILT_COEFF_3_POS                UINT8_C(0x00)

/*! Smoothening coefficient for filtering */
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_9_DECAY_FILT_COEFF_4_MSK                UINT16_C(0xFFFF)
#define BMI423_GYRO_OFFSET_CALIB_GYRO_OFFSET_CALIB_9_DECAY_FILT_COEFF_4_POS                UINT8_C(0x00)

/*! Offset value obtained by gyroscope self-calibration on x-axis LSB */
#define BMI423_GYR_SC_RESULT_GYR_SC_OFFS_X_LSB_GYR_SC_OFFS_X_LSB_VALUE_MSK                 UINT16_C(0xFFFF)
#define BMI423_GYR_SC_RESULT_GYR_SC_OFFS_X_LSB_GYR_SC_OFFS_X_LSB_VALUE_POS                 UINT8_C(0x00)

/*! Offset value obtained by gyroscope self-calibration on y-axis LSB */
#define BMI423_GYR_SC_RESULT_GYR_SC_OFFS_Y_LSB_GYR_SC_OFFS_Y_LSB_VALUE_MSK                 UINT16_C(0xFFFF)
#define BMI423_GYR_SC_RESULT_GYR_SC_OFFS_Y_LSB_GYR_SC_OFFS_Y_LSB_VALUE_POS                 UINT8_C(0x00)

/*! Offset value obtained by gyroscope self-calibration on z-axis LSB */
#define BMI423_GYR_SC_RESULT_GYR_SC_OFFS_Z_LSB_GYR_SC_OFFS_Z_LSB_VALUE_MSK                 UINT16_C(0xFFFF)
#define BMI423_GYR_SC_RESULT_GYR_SC_OFFS_Z_LSB_GYR_SC_OFFS_Z_LSB_VALUE_POS                 UINT8_C(0x00)

/*! Offset value obtained by gyroscope self-calibration on x-axis MSB */
#define BMI423_GYR_SC_RESULT_GYR_SC_OFFS_X_MSB_GYR_SC_OFFS_X_MSB_VALUE_MSK                 UINT16_C(0xFFFF)
#define BMI423_GYR_SC_RESULT_GYR_SC_OFFS_X_MSB_GYR_SC_OFFS_X_MSB_VALUE_POS                 UINT8_C(0x00)

/*! Offset value obtained by gyroscope self-calibration on y-axis MSB */
#define BMI423_GYR_SC_RESULT_GYR_SC_OFFS_Y_MSB_GYR_SC_OFFS_Y_MSB_VALUE_MSK                 UINT16_C(0xFFFF)
#define BMI423_GYR_SC_RESULT_GYR_SC_OFFS_Y_MSB_GYR_SC_OFFS_Y_MSB_VALUE_POS                 UINT8_C(0x00)

/*! Offset value obtained by gyroscope self-calibration on z-axis MSB */
#define BMI423_GYR_SC_RESULT_GYR_SC_OFFS_Z_MSB_GYR_SC_OFFS_Z_MSB_VALUE_MSK                 UINT16_C(0xFFFF)
#define BMI423_GYR_SC_RESULT_GYR_SC_OFFS_Z_MSB_GYR_SC_OFFS_Z_MSB_VALUE_POS                 UINT8_C(0x00)

/*! HMC Output Quaternion Vector X - LSB */
#define BMI423_HEAD_MOTION_HMC_OUT_X_LSB_QUAT_X_15_0_MSK                                   UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HMC_OUT_X_LSB_QUAT_X_15_0_POS                                   UINT8_C(0x00)

/*! HMC Output Quaternion Vector X - MSB */
#define BMI423_HEAD_MOTION_HMC_OUT_X_MSB_QUAT_X_31_16_MSK                                  UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HMC_OUT_X_MSB_QUAT_X_31_16_POS                                  UINT8_C(0x00)

/*! HMC Output Quaternion Vector Y - LSB */
#define BMI423_HEAD_MOTION_HMC_OUT_Y_LSB_QUAT_Y_15_0_MSK                                   UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HMC_OUT_Y_LSB_QUAT_Y_15_0_POS                                   UINT8_C(0x00)

/*! HMC Output Quaternion Vector Y - MSB */
#define BMI423_HEAD_MOTION_HMC_OUT_Y_MSB_QUAT_Y_31_16_MSK                                  UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HMC_OUT_Y_MSB_QUAT_Y_31_16_POS                                  UINT8_C(0x00)

/*! HMC Output Quaternion Vector Z - LSB */
#define BMI423_HEAD_MOTION_HMC_OUT_Z_LSB_QUAT_Z_15_0_MSK                                   UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HMC_OUT_Z_LSB_QUAT_Z_15_0_POS                                   UINT8_C(0x00)

/*! HMC Output Quaternion Vector Z - MSB */
#define BMI423_HEAD_MOTION_HMC_OUT_Z_MSB_QUAT_Z_31_16_MSK                                  UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HMC_OUT_Z_MSB_QUAT_Z_31_16_POS                                  UINT8_C(0x00)

/*! HMC Output Quaternion Scalar W - LSB */
#define BMI423_HEAD_MOTION_HMC_OUT_W_LSB_QUAT_W_15_0_MSK                                   UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HMC_OUT_W_LSB_QUAT_W_15_0_POS                                   UINT8_C(0x00)

/*! HMC Output Quaternion Scalar W - MSB */
#define BMI423_HEAD_MOTION_HMC_OUT_W_MSB_QUAT_W_31_16_MSK                                  UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HMC_OUT_W_MSB_QUAT_W_31_16_POS                                  UINT8_C(0x00)

/*! Head Orientation Quaternion Vector X - LSB */
#define BMI423_HEAD_MOTION_HO_OUT_X_LSB_QUAT_X_15_0_MSK                                    UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HO_OUT_X_LSB_QUAT_X_15_0_POS                                    UINT8_C(0x00)

/*! Head Orientation Quaternion Vector X - MSB */
#define BMI423_HEAD_MOTION_HO_OUT_X_MSB_QUAT_X_31_16_MSK                                   UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HO_OUT_X_MSB_QUAT_X_31_16_POS                                   UINT8_C(0x00)

/*! Head Orientation Quaternion Vector Y - LSB */
#define BMI423_HEAD_MOTION_HO_OUT_Y_LSB_QUAT_Y_15_0_MSK                                    UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HO_OUT_Y_LSB_QUAT_Y_15_0_POS                                    UINT8_C(0x00)

/*! Head Orientation Quaternion Vector Y - MSB */
#define BMI423_HEAD_MOTION_HO_OUT_Y_MSB_QUAT_Y_31_16_MSK                                   UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HO_OUT_Y_MSB_QUAT_Y_31_16_POS                                   UINT8_C(0x00)

/*! Head Orientation Quaternion Vector Z - LSB */
#define BMI423_HEAD_MOTION_HO_OUT_Z_LSB_QUAT_Z_15_0_MSK                                    UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HO_OUT_Z_LSB_QUAT_Z_15_0_POS                                    UINT8_C(0x00)

/*! Head Orientation Quaternion Vector Z - MSB */
#define BMI423_HEAD_MOTION_HO_OUT_Z_MSB_QUAT_Z_31_16_MSK                                   UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HO_OUT_Z_MSB_QUAT_Z_31_16_POS                                   UINT8_C(0x00)

/*! Head Orientation Quaternion Scalar W - LSB */
#define BMI423_HEAD_MOTION_HO_OUT_W_LSB_QUAT_W_15_0_MSK                                    UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HO_OUT_W_LSB_QUAT_W_15_0_POS                                    UINT8_C(0x00)

/*! Head Orientation Quaternion Scalar W - MSB */
#define BMI423_HEAD_MOTION_HO_OUT_W_MSB_QUAT_W_31_16_MSK                                   UINT16_C(0xFFFF)
#define BMI423_HEAD_MOTION_HO_OUT_W_MSB_QUAT_W_31_16_POS                                   UINT8_C(0x00)

/*! Macros to define the supported head_orient_int_map enum values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_FEAT_ENG_HEAD_ORIENT_INT_MAP_UNMAPPED                           UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_HEAD_ORIENT_INT_MAP_INT1                               UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_HEAD_ORIENT_INT_MAP_INT2                               UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_FEAT_ENG_HEAD_ORIENT_INT_MAP_IBI                                UINT8_C(0x03)

/*! Macros to define the supported head_gest_int_map enum values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_FEAT_ENG_HEAD_GEST_INT_MAP_UNMAPPED                             UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_HEAD_GEST_INT_MAP_INT1                                 UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_HEAD_GEST_INT_MAP_INT2                                 UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_FEAT_ENG_HEAD_GEST_INT_MAP_IBI                                  UINT8_C(0x03)

/*!Macros to define the supported gyr_off_calib_fusion_map values */
/*! Interrupt is not mapped to any destination (disabled) */
#define BMI423_USR_INT_MAP_FEAT_ENG_GYR_CAL_MAP_UNMAPPED                                   UINT8_C(0x00)

/*! Interrupt is mapped to INT1 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_GYR_CAL_MAP_INT1                                       UINT8_C(0x01)

/*! Interrupt is mapped to INT2 pin */
#define BMI423_USR_INT_MAP_FEAT_ENG_GYR_CAL_MAP_INT2                                       UINT8_C(0x02)

/*! Interrupt is mapped to I3C in-band interrupts (IBI) */
#define BMI423_USR_INT_MAP_FEAT_ENG_GYR_CAL_MAP_IBI                                        UINT8_C(0x03)

/*! Macros to define the supported head_motion_sample_rate enum values */
/*! ODR = 25Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_3_HEAD_MOTION_SAMPLE_RATE_HZ25                      UINT8_C(0x06)

/*! ODR = 50Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_3_HEAD_MOTION_SAMPLE_RATE_HZ50                      UINT8_C(0x07)

/*! ODR = 100Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_3_HEAD_MOTION_SAMPLE_RATE_HZ100                     UINT8_C(0x08)

/*! ODR = 200Hz */
#define BMI423_FEATURE_ODR_FEATURE_ODR_3_HEAD_MOTION_SAMPLE_RATE_HZ200                     UINT8_C(0x09)

/*! Macros to define the supported mode enum values */
/*! Dynamic Calibration (Two-Step Calibration) */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_MODE_DYNAMIC_CALIBRATION                     UINT8_C(0x00)

/*! Semi-automatic Calibration */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_MODE_SEMI_AUTOMATIC_CALIBRATION              UINT8_C(0x01)

/*! This mode is also called as Configuration Calibration Mode. Feeding Head Misalignment Correction Quaternion as Input.
 * Using this option, HMC correction Quaternion values can be feeded to the algorithm directly through DMA Page */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_MODE_FEED_HMC_CORRECTION_INPUT               UINT8_C(0x02)

/*! Macros to define the supported calib_status enum values */
/*! No Calibration */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_STATUS_CALIB_NOT_DONE                  UINT8_C(0x00)

/*! Calibration Started */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_STATUS_CALIB_STARTED                   UINT8_C(0x01)

/*! Static Calibration Completed */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_STATUS_CALIB_STATIC_COMPLETED          UINT8_C(0x02)

/*! Static and Dynamic Calibration Completed */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_STATUS_CALIB_FULL_COMPLETED            UINT8_C(0x03)

/*! Macros to define the supported initial_head_corr_en enum values */
/*! Disable - initial heading correction */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_INITIAL_HEAD_CORR_EN_INIT_HEAD_CORR_DISABLE  UINT8_C(0x00)

/*! Enable - initial heading correction */
#define BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_INITIAL_HEAD_CORR_EN_INIT_HEAD_CORR_ENABLE   UINT8_C(0x01)

#ifdef __cplusplus
}
#endif /*!End of CPP guard */

#endif /*_BMI423_HEAD_MOTION_DEFS_H */