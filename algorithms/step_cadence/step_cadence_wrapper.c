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

#include <bosch_common_utils.h>
#include <debug_log/debug_log.h>

#include "step_cadence_wrapper.h"

typedef struct step_cadence_data {
    cadence_intf_inst_t instance;
    cadence_intf_config_t default_config;
    cadence_intf_output_t last_output;
    bosch_timestamp_t time;
    uint8_t logging_every;
    uint8_t logging_count;
} step_cadence_data_t;

static step_cadence_data_t g_step_cadence_data;
static uint32_t g_step_cadence_mem[CADENCE_INTF_INSTANCE_SIZE / sizeof(uint32_t)];

#define LOGGING_EVERY_TIME (100)

int8_t step_cadence_init(sensor_id_t bmi423_sensor_id)
{
    uint8_t *mem;
    cadence_intf_version_t version;
    int8_t rslt;

    if (cadence_intf_get_instance_size() > sizeof(g_step_cadence_mem)) {
        return CADENCE_INTF_E_NULL_PTR;
    }
    mem = (uint8_t *)g_step_cadence_mem;

    memset(g_step_cadence_mem, 0, sizeof(g_step_cadence_mem));
    memset(&g_step_cadence_data, 0, sizeof(g_step_cadence_data));
    g_step_cadence_data.instance.mem = mem;
    g_step_cadence_data.default_config.duration_s = STEP_CADENCE_DEFAULT_DURATION_S;
    g_step_cadence_data.logging_every = LOGGING_EVERY_TIME;

    set_sensor_id(bmi423_sensor_id);

    rslt = cadence_intf_get_version(&version);
    if (rslt != CADENCE_INTF_OK) {
        goto fail;
    }
    BMI423_ALGO_LOG_INFO("Step Cadence Algorithm Version: %u.%u.%u",
                         version.major, version.minor, version.major_bugfix);

    rslt = cadence_intf_init(&g_step_cadence_data.instance);
    if (rslt != CADENCE_INTF_OK) {
        goto fail;
    }

    rslt = cadence_intf_set_config(&g_step_cadence_data.instance,
                                   &g_step_cadence_data.default_config);
    if (rslt != CADENCE_INTF_OK) {
        goto fail;
    }

    rslt = cadence_intf_set_connection(&g_step_cadence_data.instance,
                                       bmi423_comm_write, bmi423_comm_read);
    if (rslt != CADENCE_INTF_OK) {
        goto fail;
    }

    BMI423_ALGO_LOG_INFO("Step Cadence initialization complete");
    return CADENCE_INTF_OK;

fail:
    memset(&g_step_cadence_data, 0, sizeof(g_step_cadence_data));
    return rslt;
}

int8_t step_cadence_set_params(const cadence_intf_config_t *config)
{
    if (g_step_cadence_data.instance.mem == NULL) {
        return CADENCE_INTF_E_NULL_PTR;
    }
    if (config == NULL) {
        config = &g_step_cadence_data.default_config;
    }
    return cadence_intf_set_config(&g_step_cadence_data.instance, config);
}

int8_t step_cadence_get_params(cadence_intf_config_t *config)
{
    if (g_step_cadence_data.instance.mem == NULL || config == NULL) {
        return CADENCE_INTF_E_NULL_PTR;
    }
    return cadence_intf_get_config(&g_step_cadence_data.instance, config);
}

int8_t step_cadence_reset(void)
{
    int8_t rslt;

    if (g_step_cadence_data.instance.mem == NULL) {
        return CADENCE_INTF_E_NULL_PTR;
    }

    rslt = cadence_intf_reset(&g_step_cadence_data.instance);
    if (rslt == CADENCE_INTF_OK) {
        memset(&g_step_cadence_data.last_output, 0, sizeof(g_step_cadence_data.last_output));
    }
    return rslt;
}

int8_t step_cadence_process(const fifo_item_t *fifo_data,
                            cadence_intf_output_t *output,
                            bool *updated)
{
    uint32_t timestamp_ms;
    int8_t rslt;

    if (fifo_data == NULL || output == NULL || updated == NULL ||
        g_step_cadence_data.instance.mem == NULL) {
        return CADENCE_INTF_E_NULL_PTR;
    }

    *updated = false;
    timestamp_ms = (uint32_t)(bosch_timestamp_update(
        &g_step_cadence_data.time,
        fifo_data->ts_xyz3_quaternion_temp_int32.ts) / UINT64_C(1000));

    rslt = cadence_intf_process(&g_step_cadence_data.instance,
                                fifo_data->ts_xyz3_quaternion_temp_int32.step_count,
                                timestamp_ms,
                                &g_step_cadence_data.last_output,
                                updated);
    *output = g_step_cadence_data.last_output;

    if (g_step_cadence_data.logging_count % g_step_cadence_data.logging_every == 0) {
        BMI423_ALGO_LOG_INFO("DRIVER OUTPUT step cadence: step_count %u average %u steps/min window %u steps/min ret: %d",
                             (unsigned int)fifo_data->ts_xyz3_quaternion_temp_int32.step_count,
                             (unsigned int)output->average,
                             (unsigned int)output->window,
                             rslt);
        g_step_cadence_data.logging_count = 0;
    }
    g_step_cadence_data.logging_count++;

    return rslt;
}