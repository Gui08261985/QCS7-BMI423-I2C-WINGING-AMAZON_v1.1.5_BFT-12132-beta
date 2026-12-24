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

#include <string.h>
#include <pmalloc/pmalloc.h>
#include <debug_log/debug_log.h>

#include "sedentary_reminder_interface.h"
#include <bosch_common_utils.h>
#include <bmi423_driver.h>
#include <bmi423_config.h>
#include <sensor_hub.h>

#include "sedentary_reminder_wrapper.h"
#include "bmi423_api/bmi423_defs.h"

typedef struct sedentary_reminder_data {
    sedentary_reminder_intf_inst_t   instance;
    bosch_sample_averager_t          accel_resampler;
    bosch_sample_averager_t          gyro_resampler;
    sedentary_reminder_intf_config_t default_config;
    sedentary_reminder_intf_output_t prev_output;
    sensor_id_t                      sensor_id;
    float                            accel_scale; /* raw -> g */
    float                            gyro_scale;   /* raw -> dps */
    uint8_t                          logging_every;
    uint8_t                          logging_count;
    bosch_timestamp_t                time;
} sedentary_reminder_data_t;

static sedentary_reminder_data_t g_sedentary_reminder_data; /* singleton */

#define LOGGING_EVERY_TIME (100)

static float q24_to_float(int32_t value)
{
    return (float)value / (1 << 24);
}

int8_t sedentary_reminder_init(sensor_id_t bmi423_sensor_id)
{
    uint8_t *mem = NULL;
    int8_t rslt = SEDENTARY_REMINDER_INTF_OK;
    uint32_t accel_range = 0;
    uint32_t gyro_dps = 0;
    BMI423_ALGO_LOG_INFO("Start Sedentary Reminder Initialization");

    mem = (uint8_t *)zpmalloc(sedentary_reminder_intf_get_instance_size());
    if (mem == NULL)
    {
        return SEDENTARY_REMINDER_INTF_E_NULL_PTR;
    }

    if (g_sedentary_reminder_data.instance.mem != NULL)
    {
        pfree(g_sedentary_reminder_data.instance.mem);
    }
    memset(&g_sedentary_reminder_data, 0, sizeof(g_sedentary_reminder_data));

    g_sedentary_reminder_data.logging_every = LOGGING_EVERY_TIME;

    set_sensor_id(bmi423_sensor_id);

    g_sedentary_reminder_data.sensor_id = bmi423_sensor_id;
    g_sedentary_reminder_data.instance.mem = mem;

    sedentary_reminder_intf_version_t version;
    rslt = sedentary_reminder_intf_get_version(&version);
    RETURN_ON_FAIL(rslt);

    BMI423_ALGO_LOG_INFO("Sedentary Reminder Algorithm Version: %d.%d.%d", version.major, version.minor, version.major_bugfix);

    rslt = sedentary_reminder_intf_init(&g_sedentary_reminder_data.instance);
    RETURN_ON_FAIL(rslt);
    BMI423_ALGO_LOG_INFO("[SEDENTARY REMINDER] [STEP 1] interface initialized");

    /* read defaults first, never pass a zeroed config */
    rslt = sedentary_reminder_intf_get_config_struct(
                &g_sedentary_reminder_data.instance, &g_sedentary_reminder_data.default_config);
    RETURN_ON_FAIL(rslt);

    g_sedentary_reminder_data.default_config.sedentary_timeout_ms = SEDENTARY_REMINDER_TIMEOUT_MS;
    g_sedentary_reminder_data.default_config.posture_debounce_ms  = SEDENTARY_REMINDER_POSTURE_DEBOUNCE_MS;

    rslt = sedentary_reminder_intf_set_config_struct(
                &g_sedentary_reminder_data.instance, &g_sedentary_reminder_data.default_config);
    RETURN_ON_FAIL(rslt);
    BMI423_ALGO_LOG_INFO("[SEDENTARY REMINDER] [STEP 2] Algorithm Configuration Success");

    rslt = sedentary_reminder_intf_set_connection(&g_sedentary_reminder_data.instance, bmi423_comm_write, bmi423_comm_read);
    RETURN_ON_FAIL(rslt);
    BMI423_ALGO_LOG_INFO("[SEDENTARY REMINDER] [STEP 3] Connection Set Successfully");

    accel_range = BMI423_ACC_RANGE;

    gyro_dps = BMI423_GYRO_RANGE;

    g_sedentary_reminder_data.accel_scale = (float)(accel_range * 2.0f) / (1 << BMI423_SIGNIFICANT_BITS_ACC);
    g_sedentary_reminder_data.gyro_scale = (float)(gyro_dps * 2.0f) / (1 << BMI423_SIGNIFICANT_BITS_GYRO);

    BMI423_ALGO_LOG_INFO("[SEDENTARY REMINDER] [STEP 4] Accel Range: %d, Gyro Range: %d Sample Rate: %d",
                         (int)accel_range, (int)gyro_dps, (int)BMI423_SAMPLE_RATE);
    BMI423_ALGO_LOG_INFO("[SEDENTARY REMINDER] Initialization Complete");

    return rslt;
}

int8_t sedentary_reminder_set_params(sedentary_reminder_intf_config_t *config)
{
    if (config == NULL) {
        BMI423_ALGO_LOG_WARN("NULL pointer! using default configuration");
        config = &g_sedentary_reminder_data.default_config;
    }
    return sedentary_reminder_intf_set_config_struct(&g_sedentary_reminder_data.instance, config);
}

int8_t sedentary_reminder_get_params(sedentary_reminder_intf_config_t *config)
{
    if (config == NULL) {
        return SEDENTARY_REMINDER_INTF_E_NULL_PTR;
    }
    return sedentary_reminder_intf_get_config_struct(&g_sedentary_reminder_data.instance, config);
}

int8_t sedentary_reminder_process(const fifo_item_t *fifo_data, sedentary_reminder_intf_output_t *output)
{
    sedentary_reminder_intf_input_t input;
    float accel_g[3];
    float gyro_dps[3];
    sedentary_reminder_intf_output_t result = {0};
    int8_t rslt = SEDENTARY_REMINDER_INTF_OK;
    const sedentary_reminder_data_t *d = &g_sedentary_reminder_data;

    struct bmi423_hmc_output hmc_data;

    if (fifo_data == NULL || output == NULL) {
        return SEDENTARY_REMINDER_INTF_E_NULL_PTR;
    }

    const fifo_item_t *f = fifo_data;

    /* unit is g */
    accel_g[0] = f->ts_xyz3_quaternion_temp_int32.x[1] * d->accel_scale;
    accel_g[1] = f->ts_xyz3_quaternion_temp_int32.y[1] * d->accel_scale;
    accel_g[2] = f->ts_xyz3_quaternion_temp_int32.z[1] * d->accel_scale;

    /* unit is dps */
    gyro_dps[0] = f->ts_xyz3_quaternion_temp_int32.x[0] * d->gyro_scale;
    gyro_dps[1] = f->ts_xyz3_quaternion_temp_int32.y[0] * d->gyro_scale;
    gyro_dps[2] = f->ts_xyz3_quaternion_temp_int32.z[0] * d->gyro_scale;

    sensor_bmi423_get_hmc_params(g_sedentary_reminder_data.sensor_id, &hmc_data);

    input.hmc[0] = q24_to_float(hmc_data.hmc_output_x);
    input.hmc[1] = q24_to_float(hmc_data.hmc_output_y);
    input.hmc[2] = q24_to_float(hmc_data.hmc_output_z);
    input.hmc[3] = q24_to_float(hmc_data.hmc_output_w);

    /* ts is in us */
    input.timestamp_ms = (uint32_t)(bosch_timestamp_update(&g_sedentary_reminder_data.time,
                                      f->ts_xyz3_quaternion_temp_int32.ts) / UINT64_C(1000));

    /* target 50hz; both averagers consume every sample so their windows stay aligned */
    bool accel_ok = bosch_sample_average(&g_sedentary_reminder_data.accel_resampler,
                                         BMI423_SAMPLE_RATE, SEDENTARY_REMINDER_SAMPLE_RATE,
                                         accel_g, input.accel_g);
    bool gyro_ok = bosch_sample_average(&g_sedentary_reminder_data.gyro_resampler,
                                        BMI423_SAMPLE_RATE, SEDENTARY_REMINDER_SAMPLE_RATE,
                                        gyro_dps, input.gyro_dps);

    if (accel_ok && gyro_ok) {
        rslt = sedentary_reminder_intf_do_step(&g_sedentary_reminder_data.instance, &input, &result);
        if (rslt == SEDENTARY_REMINDER_INTF_OK) {
            g_sedentary_reminder_data.prev_output = result;
        }
    }

    /* rejected or skipped sample: report the latched state without a repeated event */
    if (!(accel_ok && gyro_ok) || rslt != SEDENTARY_REMINDER_INTF_OK) {
        result = g_sedentary_reminder_data.prev_output;
        result.sedentary_event = false;
    }
    *output = result;

    if (output->sedentary_event)
    {
        BMI423_ALGO_LOG_INFO("Sedentary EVENT detected %u %d %d %d", (unsigned int)output->still_ms,
                             (int)output->sedentary, (int)output->activity_confirmed, rslt);
    }

    if (g_sedentary_reminder_data.logging_count % g_sedentary_reminder_data.logging_every == 0)
    {
        BMI423_ALGO_LOG_INFO("DRIVER OUTPUT sedentary reminder: still_ms %u sedentary %d activity %d ret: %d",
                             (unsigned int)output->still_ms, (int)output->sedentary,
                             (int)output->activity_confirmed, rslt);
        g_sedentary_reminder_data.logging_count = 0;
    }
    g_sedentary_reminder_data.logging_count++;
    return rslt;
}