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
#ifndef BMI423_CONFIG_H
#define BMI423_CONFIG_H

#define BMI423_DEBUG_HEAD_GESTURE 0
#define BMI423_SHOW_DATA_LOG 1
#define BMI423_ENABLE_HEAD_ORIENTATION 1
#define BMI423_SUPPORT_ALGORITHM 1
#define BMI423_DUMP_REGISTER 1
#define BMI423_ENABLE_STEP_COUNTER 1
#define BMI423_ENABLE_TAP 1

#define BMI423_ENABLE_FIFO 0

#define BMI423_USING_UNIFY_FRAME_LENGTH 1

/* heartbeat watchdog params */
#define BMI423_ENABLE_HEARTBEAT 0
#define BMI423_HEARTBEAT_FACTOR (10U)


/* no motion params */
#define BMI423_NO_MOTION_SAMPLE_RATE BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO_HZ200
#define BMI423_NO_MOTION_DURATION 0xa
#define BMI423_NO_MOTION_WAIT_TIME 0x3

/* any motion params */
#define BMI423_ANY_MOTION_SAMPLE_RATE BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO_HZ200
#define BMI423_ANY_MOTION_DURATION 0xa
#define BMI423_ANY_MOTION_WAIT_TIME 0x3

/* step counter params */
#define BMI423_STEP_COUNTER_SAMPLE_RATE BMI423_FEATURE_ODR_FEATURE_ODR_2_SC_SAMPLE_RATE_HZ50

/* head orientation params */
/* Option: 50Hz 100Hz 200Hz */
/* Note: Accel and Gyro sensors will also be fixed to the same sample rate */
#if BMI423_ENABLE_FIFO
#define BMI423_SAMPLE_RATE                  (400)
#else
#define BMI423_SAMPLE_RATE                  (100)
#endif
#define BMI423_HEAD_ORIENTATION_SAMPLE_RATE (100)
#define BMI423_EXPECTED_FIFO_FRAMES         (4)
//#define BMI423_REPORT_RATE                  (1.0f / 28 * (1.0f / BMI423_SAMPLE_RATE))
#define BMI423_FIFO_REDUNDANT_FRAMES        (0)
/* semi-automate calibration remapping */
#define BMI423_SEMI_CALIBRATION_VECTOR_X_0 (0x0)
#define BMI423_SEMI_CALIBRATION_VECTOR_X_1 (0x0)
#define BMI423_SEMI_CALIBRATION_VECTOR_X_2 (0x01000000)

/* manual calibration vector */
#define BMI423_MANUAL_CALIBRATION_VECTOR_X (-138297)
#define BMI423_MANUAL_CALIBRATION_VECTOR_Y (-39647)
#define BMI423_MANUAL_CALIBRATION_VECTOR_Z (11612844)
#define BMI423_MANUAL_CALIBRATION_VECTOR_W (12107690)

/* head gesture params */
#define HEAD_GESTURE_TIME_DURATION_OF_ONE_GESTURE (0.35f)
#define HEAD_GESTURE_TIME_DURATION_OF_ONE_GESTURE_TILT (0.3f)
#define HEAD_GESTURE_THRES_PRIMARY_MOTION_ANGULAR_RATE (70.0f)

/* advanced no motion params */
#define ADVANCED_NO_MOTION_ACC_SMOOTH_COEFF (0.05f)
#define ADVANCED_NO_MOTION_P_SMOOTH_COEFF (0.15f)
#define ADVANCED_NO_MOTION_STATIONARY_DUR (8)
#define ADVANCED_NO_MOTION_STATIONARY_THRES (-50.0f)

#endif /* BMI423_CONFIG_H */