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

#include "neck_monitor_interface.h"
#include <bosch_common_utils.h>
#include <bmi423_driver.h>
#include <bmi423_config.h>
#include <sensor_hub.h>

#include "neck_monitor_wrapper.h"
#include "bmi423_api/bmi423_defs.h"

typedef struct neck_monitor_data {
    neck_monitor_intf_inst_t     neck_monitor_instance;
    sensor_id_t                  sensor_id;
    bosch_sample_averager_t      resampler;
    float                        accel_sample_rate;
    neck_monitor_intf_config_t   default_config;
    uint8_t                      logging_every;
    uint8_t                      logging_count;
    uint32_t                     accel_range;
    float                        prev_pitch;
 } neck_monitor_data_t;

static neck_monitor_data_t g_neck_monitor_data; /* singleton */

#define LOGGING_EVERY_TIME    (100)

 int8_t neck_monitor_init(sensor_id_t bmi423_sensor_id)
 {
    uint8_t *mem = NULL;
    int8_t rslt = NECKMONITOR_OK;
    BMI423_ALGO_LOG_INFO("Start Neck Monitor Initialization");

    mem = (uint8_t *)zpmalloc(NECKMONITOR_INSTANCE_SIZE);
    if (mem == NULL)
    {
        return NECKMONITOR_E_NULL_PTR;
    }

    if (g_neck_monitor_data.neck_monitor_instance.mem != NULL)
    {
        pfree(g_neck_monitor_data.neck_monitor_instance.mem);
    }
    memset(&g_neck_monitor_data, 0, sizeof(g_neck_monitor_data));

    g_neck_monitor_data.logging_every = LOGGING_EVERY_TIME;

    set_sensor_id(bmi423_sensor_id);

    g_neck_monitor_data.neck_monitor_instance.mem = mem;
    g_neck_monitor_data.sensor_id = bmi423_sensor_id;

    neck_monitor_intf_version_t version;
    rslt = neck_monitor_interface_get_version(&version);
    RETURN_ON_FAIL(rslt);

    BMI423_ALGO_LOG_INFO("Neck Monitor Algorithm Version: %d.%d.%d", version.major, version.minor, version.bugfix);

    rslt = neck_monitor_interface_init(&g_neck_monitor_data.neck_monitor_instance);
    RETURN_ON_FAIL(rslt);

    BMI423_ALGO_LOG_INFO("[NECK MONITOR] [STEP 1] interface initialized");

    rslt = neck_monitor_interface_get_config_struct(
                &g_neck_monitor_data.neck_monitor_instance, &g_neck_monitor_data.default_config);
    RETURN_ON_FAIL(rslt);

    /* recommended params */
    g_neck_monitor_data.default_config.filter_coeff = NECK_MONITOR_FILTER_COEF;
    rslt = neck_monitor_interface_set_config_struct(
                &g_neck_monitor_data.neck_monitor_instance, &g_neck_monitor_data.default_config);
    RETURN_ON_FAIL(rslt);

    BMI423_ALGO_LOG_INFO("[NECK MONITOR] [STEP 2] Algorithm Configuration Success");

    rslt = neck_monitor_interface_set_connection(&g_neck_monitor_data.neck_monitor_instance, bmi423_comm_write, bmi423_comm_read);
    RETURN_ON_FAIL(rslt);
    BMI423_ALGO_LOG_INFO("[NECK MONITOR] [STEP 3] Connection Set Successfully");

    rslt = sensor_get_configuration(bmi423_sensor_id, SENSOR_CONFIG_BMI423_ACCEL_G, &g_neck_monitor_data.accel_range);
    RETURN_ON_FALSE(rslt);

    g_neck_monitor_data.accel_sample_rate = BMI423_SAMPLE_RATE;

    BMI423_ALGO_LOG_INFO("[NECK MONITOR] [STEP 4] Get Sensor Configuration: Accel Range: %d, Accel Sample Rate: %d",
                         g_neck_monitor_data.accel_range, g_neck_monitor_data.accel_sample_rate);
    BMI423_ALGO_LOG_INFO("[NECK MONITOR] Initialization Complete");

    return rslt;
 }

static float q24_to_float(int32_t value)
{
    return (float)value / (1 << 24);
}

int8_t neck_monitor_set_params(neck_monitor_intf_config_t *config)
{
    if (config == NULL) {
        BMI423_ALGO_LOG_WARN("NULL pointer! using default configuration");
        config = &g_neck_monitor_data.default_config;
    }
    return neck_monitor_interface_set_config_struct(
                &g_neck_monitor_data.neck_monitor_instance, config);
}

int8_t neck_monitor_get_params(neck_monitor_intf_config_t *config)
{
    if (config == NULL) {
        return NECKMONITOR_E_NULL_PTR;
    }
    return neck_monitor_interface_get_config_struct(
                &g_neck_monitor_data.neck_monitor_instance, config);
}

int8_t neck_monitor_process(const fifo_item_t *fifo_data, float *pitch)
{
    neck_monitor_intf_input_t input;
    float input_accel_data[3] = {0};
    neck_monitor_intf_output_t output = {0};
    int8_t rslt = NECKMONITOR_OK;
    bool accept = FALSE;
    float scale = (float)(g_neck_monitor_data.accel_range * 2.0f) / (1 << BMI423_SIGNIFICANT_BITS_ACC);
    struct bmi423_hmc_output hmc_data;

    if (fifo_data == NULL || pitch == NULL) {
        return NECKMONITOR_E_NULL_PTR;
    }

    /* unit is g */
    input_accel_data[0] = fifo_data->ts_xyz3_quaternion_temp_int32.x[1] * scale;
    input_accel_data[1] = fifo_data->ts_xyz3_quaternion_temp_int32.y[1] * scale;
    input_accel_data[2] = fifo_data->ts_xyz3_quaternion_temp_int32.z[1] * scale;

    sensor_bmi423_get_hmc_params(g_neck_monitor_data.sensor_id, &hmc_data);

    input.hmc[0] = q24_to_float(hmc_data.hmc_output_x);
    input.hmc[1] = q24_to_float(hmc_data.hmc_output_y);
    input.hmc[2] = q24_to_float(hmc_data.hmc_output_z);
    input.hmc[3] = q24_to_float(hmc_data.hmc_output_w);

    /* target 12.5hz */
    accept = bosch_sample_average(&g_neck_monitor_data.resampler,
                                  BMI423_SAMPLE_RATE,
                                  NECK_MONITOR_SAMPLE_RATE,
                                  input_accel_data,
                                  input.accel);
    if (accept) {
        rslt = neck_monitor_interface_do_step(&g_neck_monitor_data.neck_monitor_instance, &input, &output);
    }
    if (!accept || rslt != NECKMONITOR_OK) {
        *pitch = g_neck_monitor_data.prev_pitch;
    } else {
        g_neck_monitor_data.prev_pitch = output.pitch;
        *pitch = output.pitch;
    }
    if (g_neck_monitor_data.logging_count % g_neck_monitor_data.logging_every == 0)
    {
        BMI423_ALGO_LOG_INFO("DRIVER OUTPUT neck monitor: pitch * 1000 %d ret: %d", (int)(*pitch * 1000), rslt);
        g_neck_monitor_data.logging_count = 0;
    }
    g_neck_monitor_data.logging_count++;
    return rslt;
}