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

#include "paice_interface.h"
#include <bosch_common_utils.h>
#include <bmi423_driver.h>
#include <bmi423_config.h>
#include <sensor_hub.h>

#include "activity_recognition_wrapper.h"
#include "bmi423_api/bmi423_defs.h"

typedef struct activity_rec_data {
    paice_intf_inst_t         paice_instance;
    sensor_id_t               sensor_id;
    paice_intf_sample_rates_t sample_rate;
    paice_intf_config_t       default_config;
    uint8_t                   logging_every;
    uint8_t                   logging_count;
    uint32_t                  accel_range;
 } activity_rec_data_t;

static activity_rec_data_t g_activity_rec_data; /* singleton */

#define LOGGING_EVERY_TIME    (100)

int8_t activity_recognition_init(sensor_id_t bmi423_sensor_id)
{
    uint8_t *mem = NULL;
    int8_t rslt = PAICE_INTF_OK;
    int8_t lock_rslt;
    paice_intf_3d_vector_t accel_input;

    uint8_t activity_id = PAICE_INTF_ACTIVITY_INVALID;
    uint8_t activity_updated = 0;

    BMI423_ALGO_LOG_INFO("Start Activity Recognition Initialization");

    mem = (uint8_t *)zpmalloc(paice_intf_get_instance_size());
    if (mem == NULL)
    {
        return PAICE_INTF_E_NULL_PTR;
    }

    if (g_activity_rec_data.paice_instance.mem != NULL)
    {
        pfree(g_activity_rec_data.paice_instance.mem);
    }
    memset(&g_activity_rec_data, 0, sizeof(g_activity_rec_data));

    g_activity_rec_data.logging_every = LOGGING_EVERY_TIME;

    set_sensor_id(bmi423_sensor_id);

    g_activity_rec_data.paice_instance.mem = mem;
    g_activity_rec_data.sensor_id = bmi423_sensor_id;
    paice_intf_version_t version;
    rslt = paice_intf_get_version(&version);
    RETURN_ON_FAIL(rslt);

    BMI423_ALGO_LOG_INFO("Activity Recognition Algorithm Version: %d.%d.%d", version.major, version.minor, version.major_bugfix);

    rslt = paice_intf_init(&g_activity_rec_data.paice_instance);
    RETURN_ON_FAIL(rslt);
    
    rslt = sensor_get_configuration(bmi423_sensor_id, SENSOR_CONFIG_BMI423_ACCEL_G, &g_activity_rec_data.accel_range);
    RETURN_ON_FALSE(rslt);

    g_activity_rec_data.sample_rate.accel = BMI423_SAMPLE_RATE;
    rslt = paice_intf_set_input_sample_rates(&g_activity_rec_data.paice_instance, &g_activity_rec_data.sample_rate);
    RETURN_ON_FAIL(rslt);

    accel_input.x = 0.0f;
    accel_input.y = 0.0f;
    accel_input.z = 1.0f;

    lock_rslt = paice_intf_do_step(&g_activity_rec_data.paice_instance, &accel_input, &activity_id, &activity_updated);
    BMI423_ALGO_LOG_INFO("[LOCK TEST 1] do_step before handshake: %d (expected %d)",
           lock_rslt,
           PAICE_INTF_E_INSUFFICIENT_LICENSE);

    lock_rslt = paice_intf_set_connection(&g_activity_rec_data.paice_instance, bmi423_comm_write, bmi423_comm_read);
    BMI423_ALGO_LOG_INFO("[LOCK TEST 2] set_connection (sensor handshake): %d (expected %d)",
           lock_rslt,
           PAICE_INTF_OK);
    
    RETURN_ON_FAIL(lock_rslt);
    
    rslt = paice_intf_get_config_struct(&g_activity_rec_data.paice_instance, &g_activity_rec_data.default_config);

    RETURN_ON_FAIL(rslt);

    rslt = paice_intf_set_config_struct(&g_activity_rec_data.paice_instance, &g_activity_rec_data.default_config);
    RETURN_ON_FAIL(rslt);

    BMI423_ALGO_LOG_INFO("ACTIVITY RECOGNITION INIT [SUCCESS]!");
    return rslt;
}

int8_t activity_recognition_set_params(paice_intf_config_t *config)
{
    if (config == NULL) {
        BMI423_ALGO_LOG_WARN("NULL pointer! using default configuration");
        config = &g_activity_rec_data.default_config;
    }

    int8_t rslt = paice_intf_set_config_struct(&g_activity_rec_data.paice_instance, config);

    return rslt;
}

int8_t activity_recognition_get_params(paice_intf_config_t *config)
{
    if (config == NULL) {
        return PAICE_INTF_E_NULL_PTR;
    }

    int8_t rslt = paice_intf_get_config_struct(&g_activity_rec_data.paice_instance, config);

    RETURN_ON_FAIL(rslt);

    BMI423_ALGO_LOG_INFO("Activity Recognition params: segment_size=%u segment_count=%u post_processing=%u",
        config->segment_size,
        config->segment_count,
        config->en_post_processing);
        
    BMI423_ALGO_LOG_INFO("Activity Recognition params: buffer_size=%u min_seg_moderate_conf=%u gdi=%u..%u",
           config->buffer_size,
           config->min_seg_moderate_conf,
           config->min_gdi_threshold,
           config->max_gdi_threshold);

    return rslt;
}

int8_t activity_recognition_process(const fifo_item_t *fifo_data, uint8_t *activity_id, uint8_t *activity_update)
{
    float scale = (float)(g_activity_rec_data.accel_range * 2.0f) / (1 << BMI423_SIGNIFICANT_BITS_ACC);
    int8_t rslt = PAICE_INTF_OK;
    paice_intf_3d_vector_t accel_data;
    accel_data.x = fifo_data->ts_xyz3_quaternion_temp_int32.x[1] * scale;
    accel_data.y = fifo_data->ts_xyz3_quaternion_temp_int32.y[1] * scale;
    accel_data.z = fifo_data->ts_xyz3_quaternion_temp_int32.z[1] * scale;
    rslt = paice_intf_do_step(&g_activity_rec_data.paice_instance, &accel_data, activity_id, activity_update);

    RETURN_ON_FAIL(rslt);

    /*
     * Activity ID:
     * PAICE_INTF_ACTIVITY_OTHERS    0
     * PAICE_INTF_ACTIVITY_STILL     1
     * PAICE_INTF_ACTIVITY_WALK      2
     * PAICE_INTF_ACTIVITY_RUN       3
     * PAICE_INTF_ACTIVITY_BICYCLE   4
     * PAICE_INTF_ACTIVITY_INVEHICLE 5
     * PAICE_INTF_ACTIVITY_INVALID   0xff
    */

    if (*activity_update) {
        BMI423_ALGO_LOG_INFO("Activity updated: activity_id=%u", *activity_id);
    }

    if (g_activity_rec_data.logging_count % g_activity_rec_data.logging_every == 0)
    {
        BMI423_ALGO_LOG_INFO("DRIVER OUTPUT Activity: activity_id %d update %d", *activity_id, *activity_update);
        g_activity_rec_data.logging_count = 0;
    }
    g_activity_rec_data.logging_count++;

    return rslt;
}

