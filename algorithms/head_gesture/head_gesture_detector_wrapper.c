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
#include <stdlib.h>
#include <pmalloc/pmalloc.h>
#include <math.h>
#include <debug_log/debug_log.h>

#include "head_gesture_detector_interface.h"
#include <bosch_common_utils.h>
#include <bmi423_driver.h>
#include <bmi423_config.h>
#include <sensor_hub.h>

#include "head_gesture_detector_wrapper.h"
#include "bmi423_api/bmi423_defs.h"

typedef struct head_gesture_data{
    headGesture_inst_t   hg_instance;
    sensor_id_t          sensor_id;
    headGesture_config_t hg_config;
    float                gyr_scale;
    float                offset_scale;
    uint32_t             interval;
    uint8_t              logging_every;
    uint8_t              logging_count;
    uint8_t              head_gesture;
    bosch_timestamp_t    ts_info;
    bosch_sample_averager_t resampler;
} head_gesture_data_t;

static head_gesture_data_t g_head_gesture_data; /* singleton */
#define LOGGING_EVERY_TIME    (100)
#define HEAD_GESTURE_SAMPLE_RATE (100)
#define PI (3.14159f)
#if 0
static float q10_to_float(uint32_t value)
{
    return ((float)value) / 1024.0f;
}
#endif

static float q24_to_float(int32_t value)
{
    return (float)value / (1 << 24);
}

int8_t head_gesture_init(sensor_id_t bmi423_sensor_id)
{
    uint8_t *mem = NULL;
    mem = (uint8_t *)zpmalloc(head_gesture_detector_get_instance_size());
    int8_t rslt = HEADGESTURE_OK;
    uint32_t power_mode = 0;
    headGesture_sample_rates_t sensor_sample_rate;
    //uint32_t fixed_value_scale = 0;
    if (mem == NULL)
    {
        return HEADGESTURE_E_NULL_PTR;
    }

    if (g_head_gesture_data.hg_instance.mem != NULL)
    {
        pfree(g_head_gesture_data.hg_instance.mem);
    }
    memset(&g_head_gesture_data, 0, sizeof(g_head_gesture_data));

    g_head_gesture_data.logging_every = LOGGING_EVERY_TIME;

    set_sensor_id(bmi423_sensor_id);

    g_head_gesture_data.hg_instance.mem = mem;
    g_head_gesture_data.sensor_id = bmi423_sensor_id;
    headGesture_version_t hg_version = {0};
    rslt = head_gesture_detector_get_version(&hg_version);

    RETURN_ON_FAIL(rslt);

    BMI423_ALGO_LOG_INFO("Head Gesture Detector Algorithm Version: %d.%d.%d", hg_version.major, hg_version.minor, hg_version.major_bugfix);

    rslt = head_gesture_detector_init(&g_head_gesture_data.hg_instance);

    RETURN_ON_FAIL(rslt);

    BMI423_ALGO_LOG_INFO("HEAD GESTURE DETECTOR INIT [STEP 1]: Init instance success");

    rslt = sensor_get_status(bmi423_sensor_id, (sensor_status_key_t)SENSOR_BMI423_ACCEL_POWER_MODE, &power_mode);

    RETURN_ON_FALSE(rslt);

    rslt = sensor_configure(bmi423_sensor_id, SENSOR_CONFIG_POWER_MODE, SENSOR_POWER_SAVE);

    RETURN_ON_FAIL(rslt);
    
    rslt = head_gesture_detector_set_connection(bmi423_comm_write, bmi423_comm_read, &g_head_gesture_data.hg_instance);

    RETURN_ON_FAIL(rslt);

    rslt = sensor_configure(bmi423_sensor_id, SENSOR_CONFIG_POWER_MODE, power_mode);

    BMI423_ALGO_LOG_INFO("HEAD GESTURE DETECTOR INIT [STEP 2]: Connection success");

    g_head_gesture_data.interval = HEAD_GESTURE_SAMPLE_RATE;

    rslt = head_gesture_get_params(&g_head_gesture_data.hg_config);

    RETURN_ON_FAIL(rslt);

    /* recommended configuration for head gesture detector */
    g_head_gesture_data.hg_config.time_duration_of_one_gesture = HEAD_GESTURE_TIME_DURATION_OF_ONE_GESTURE;
    g_head_gesture_data.hg_config.time_duration_of_one_gesture_tilt = HEAD_GESTURE_TIME_DURATION_OF_ONE_GESTURE_TILT;
    g_head_gesture_data.hg_config.thres_primary_motion_angular_rate = HEAD_GESTURE_THRES_PRIMARY_MOTION_ANGULAR_RATE;

    rslt = head_gesture_detector_set_config_struct(&g_head_gesture_data.hg_instance, &g_head_gesture_data.hg_config);
    RETURN_ON_FAIL(rslt);

    BMI423_ALGO_LOG_INFO("HEAD GESTURE DETECTOR INIT [STEP 3]: Set configuration success");

    sensor_sample_rate.gyro = (float)(g_head_gesture_data.interval);
    rslt = head_gesture_detector_set_input_sample_rates(&g_head_gesture_data.hg_instance, &sensor_sample_rate);

    RETURN_ON_FAIL(rslt);

    BMI423_ALGO_LOG_INFO("HEAD GESTURE DETECTOR INIT [STEP 4]: Set sample rate %d success", (int)(sensor_sample_rate.gyro));

    BMI423_ALGO_LOG_INFO("HEAD GESTURE DETECTOR INIT [SUCCESS]!");

#if 0
    rslt = sensor_get_configuration(bmi423_sensor_id, SENSOR_CONFIG_GYRO_SCALE, &fixed_value_scale);

    RETURN_ON_FALSE(rslt);

    g_head_gesture_data.gyr_scale = q10_to_float(fixed_value_scale) / 1000.0f;
#endif

    /* avoid accuracy lose */
    g_head_gesture_data.gyr_scale = BMI423_GYRO_RANGE * 2.0f / (1 << BMI423_SIGNIFICANT_BITS_GYRO) * PI / 180.0f; /* convert to rad/s */
    g_head_gesture_data.offset_scale = BMI423_GYRO_CALIBRATOR_OFFSET_RANGE * 2.0f /
                (1 << BMI423_GYRO_CALIBRATOR_OFFSET_SIGNIFICANT_BITS) * PI / 180.0f; /* convert to rad/s */
    return HEADGESTURE_OK;
}

int8_t head_gesture_set_params(headGesture_config_t *config)
{
    if (config == NULL)
    {
        BMI423_ALGO_LOG_WARN("NULL pointer! using defautt configuration");
        config = &g_head_gesture_data.hg_config;

        config->time_duration_of_one_gesture = HEAD_GESTURE_TIME_DURATION_OF_ONE_GESTURE;
        config->time_duration_of_one_gesture_tilt = HEAD_GESTURE_TIME_DURATION_OF_ONE_GESTURE_TILT;
        config->thres_primary_motion_angular_rate = HEAD_GESTURE_THRES_PRIMARY_MOTION_ANGULAR_RATE;

    }
    int8_t rslt = HEADGESTURE_OK;

    rslt = head_gesture_detector_set_config_struct(&g_head_gesture_data.hg_instance, config);

    RETURN_ON_FAIL(rslt);

    headGesture_sample_rates_t sensor_sample_rate;
    sensor_sample_rate.gyro = (float)(g_head_gesture_data.interval);

    rslt = head_gesture_detector_set_input_sample_rates(&g_head_gesture_data.hg_instance, &sensor_sample_rate);

    RETURN_ON_FAIL(rslt);

    memcpy(&g_head_gesture_data.hg_config, config, sizeof(g_head_gesture_data.hg_config));

    BMI423_ALGO_LOG_VERBOSE("HEAD GESTURE DETECTOR set configuration success, algorithm params %d/1000, %d/1000, %d/1000", config->time_duration_of_one_gesture * 1000, config->time_duration_of_one_gesture_tilt * 1000, config->thres_primary_motion_angular_rate * 1000);

    return HEADGESTURE_OK;
}

int8_t head_gesture_get_params(headGesture_config_t *config)
{
    if (config == NULL)
    {
        return HEADGESTURE_E_NULL_PTR;
    }

    int8_t rslt = HEADGESTURE_OK;

    rslt = head_gesture_detector_get_config_struct(&g_head_gesture_data.hg_instance, config);

    RETURN_ON_FAIL(rslt);

    BMI423_ALGO_LOG_INFO("HEAD GESTURE DETECTOR get configuration success, algorithm params %d/1000, %d/1000, %d/1000", config->time_duration_of_one_gesture * 1000, config->time_duration_of_one_gesture_tilt * 1000, config->thres_primary_motion_angular_rate * 1000);

    return HEADGESTURE_OK;
}

int8_t head_gesture_process(const fifo_item_t *fifo_data, uint8_t *gesture_id)
{
    uint8_t rslt = HEADGESTURE_OK;
    headGesture_3d_vector_t gyr_data;
    headGesture_quaternion_with_status_t quat_data;
    struct bmi423_hmc_output hmc_data;
    float gyro_sample[3];
    float gyro_average[3];
    if (fifo_data == NULL || gesture_id == NULL)
    {
        return HEADGESTURE_E_NULL_PTR;
    }
    uint64_t timestamp = bosch_timestamp_update(&g_head_gesture_data.ts_info,
                                                fifo_data->ts_xyz3_quaternion_temp_int32.ts);

    gyro_sample[0] = fifo_data->ts_xyz3_quaternion_temp_int32.x[0] * g_head_gesture_data.gyr_scale + 
                fifo_data->ts_xyz3_quaternion_temp_int32.x[2] * g_head_gesture_data.offset_scale;
    gyro_sample[1] = fifo_data->ts_xyz3_quaternion_temp_int32.y[0] * g_head_gesture_data.gyr_scale + 
                fifo_data->ts_xyz3_quaternion_temp_int32.y[2] * g_head_gesture_data.offset_scale;
    gyro_sample[2] = fifo_data->ts_xyz3_quaternion_temp_int32.z[0] * g_head_gesture_data.gyr_scale + 
                fifo_data->ts_xyz3_quaternion_temp_int32.z[2] * g_head_gesture_data.offset_scale;

    if (!bosch_sample_average(&g_head_gesture_data.resampler, BMI423_SAMPLE_RATE,
                              HEAD_GESTURE_SAMPLE_RATE, gyro_sample, gyro_average))
    {
        *gesture_id = g_head_gesture_data.head_gesture;
        return HEADGESTURE_OK;
    }
    gyr_data.x = gyro_average[0];
    gyr_data.y = gyro_average[1];
    gyr_data.z = gyro_average[2];
    
    sensor_bmi423_get_hmc_params(g_head_gesture_data.sensor_id, &hmc_data);

    quat_data.w = q24_to_float(hmc_data.hmc_output_w);
    quat_data.x = q24_to_float(hmc_data.hmc_output_x);
    quat_data.y = q24_to_float(hmc_data.hmc_output_y);
    quat_data.z = q24_to_float(hmc_data.hmc_output_z);
    quat_data.accuracy_status = 3.0f;

    BMI423_ALGO_LOG_VERBOSE("gyr data: %d %d %d ts %u", (int)(gyr_data.x * 1000), (int)(gyr_data.y * 1000), (int)(gyr_data.z * 1000), (uint32_t)timestamp);

    BMI423_ALGO_LOG_VERBOSE("quat data: %d %d %d %d status %d", (int)(quat_data.w * 1000), (int)(quat_data.x * 1000), (int)(quat_data.y * 1000), (int)(quat_data.z * 1000), quat_data.accuracy_status);

    BMI423_ALGO_LOG_VERBOSE("Input algo: gyr %d %d %d ts %u",
                    fifo_data->ts_xyz3_quaternion_temp_int32.x[0],
                    fifo_data->ts_xyz3_quaternion_temp_int32.y[0],
                    fifo_data->ts_xyz3_quaternion_temp_int32.z[0],
                    fifo_data->ts_xyz3_quaternion_temp_int32.ts);
    BMI423_ALGO_LOG_VERBOSE("Input algo: offset %d %d %d ts %u",
                    fifo_data->ts_xyz3_quaternion_temp_int32.x[2],
                    fifo_data->ts_xyz3_quaternion_temp_int32.y[2],
                    fifo_data->ts_xyz3_quaternion_temp_int32.z[2],
                    fifo_data->ts_xyz3_quaternion_temp_int32.ts);
    BMI423_ALGO_LOG_VERBOSE("Input algo: quat %d %d %d %d ts %u",
                    hmc_data.hmc_output_w,
                    hmc_data.hmc_output_x,
                    hmc_data.hmc_output_y,
                    hmc_data.hmc_output_z,
                    fifo_data->ts_xyz3_quaternion_temp_int32.ts);

    rslt = head_gesture_detector_do_step(&g_head_gesture_data.hg_instance, &gyr_data, &quat_data, timestamp, gesture_id);
    RETURN_ON_FAIL(rslt);
#if 1
    if (g_head_gesture_data.logging_count % g_head_gesture_data.logging_every == 0)
    {
        BMI423_LOG_INFO("DRIVER OUTPUT: timestamp %u, gesture %d", (uint32_t)timestamp, *gesture_id);
        g_head_gesture_data.logging_count = 0;
    }
    g_head_gesture_data.logging_count++;
#endif
    if (*gesture_id != 0 && g_head_gesture_data.head_gesture != *gesture_id)
    {
        switch (*gesture_id)
        {
        case 1:
            BMI423_ALGO_LOG_INFO("Head gesture detected! gesture SHAKING, timestamp %u", (uint32_t)timestamp);
            break;
        case 2:
            BMI423_ALGO_LOG_INFO("Head gesture detected! gesture NODDING, timestamp %u", (uint32_t)timestamp);
            break;
        case 3:
            BMI423_ALGO_LOG_INFO("Head gesture detected! gesture TILTING, timestamp %u", (uint32_t)timestamp);
            break;
        default:
            break;
        }
    }
    
    g_head_gesture_data.head_gesture = *gesture_id;

    
    return HEADGESTURE_OK;
}

