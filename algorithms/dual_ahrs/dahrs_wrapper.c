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
#include <stdio.h>
#include <inttypes.h>
#include <pmalloc/pmalloc.h>
#include <math.h>
#include <debug_log/debug_log.h>

#include "dahrs_interface.h"
#include <bosch_common_utils.h>
#include <bmi423_driver.h>
#include <bmi423_config.h>
#include <sensor_hub.h>

#include "dahrs_wrapper.h"

typedef struct dahrs_data{
    dahrs_intf_inst_t    dahrs_instance;
    sensor_id_t          sensor_id;
    dahrs_intf_config_t  dahrs_config;
    uint8_t              logging_every;
    uint8_t              logging_count;
    bosch_timestamp_t    ts_info;
    bool                 software_unlocked;
    uint64_t             session_id;
    dual_ahrs_send_fn    send_fn;
    void                 *send_context;
} dahrs_data_t;

static dahrs_data_t g_dahrs_data; /* singleton */

#define LOGGING_EVERY_TIME (100)

dual_ahrs_version_t dual_ahrs_wrapper_get_version(void)
{
    dual_ahrs_version_t version = { 0 };
    const char *text = dahrs_intf_get_version();
    char extra;

    version.valid = text != NULL &&
        sscanf(text, "%" SCNu32 ".%" SCNu32 ".%" SCNu32 "%c",
               &version.major, &version.minor, &version.patch, &extra) == 3;
    if (!version.valid)
        return (dual_ahrs_version_t){ 0 };
    return version;
}

static float q24_to_float(int32_t value)
{
    return (float)value / (1 << 24);
}



int8_t dual_ahrs_wrapper_init(sensor_id_t bmi423_sensor_id,
							  bool is_primary,
							  const struct bmi423_hmc_output *peer_mount,
							  dual_ahrs_send_fn send_fn,
							  void *send_context)
{

    dual_ahrs_version_t version;
    struct bmi423_hmc_output own_mount;
    int rslt = DAHRS_INTF_OK;

    if (peer_mount == NULL || send_fn == NULL) {
        BMI423_ALGO_LOG_ERROR("Invalid arguments to dual_ahrs_wrapper_init");
        return DAHRS_INTF_E_ARGUMENT;
    }

#ifdef DAHRS_STANDALONE_SIM
    BMI423_ALGO_LOG_INFO("Start dual-ahrs Initialization STAND-ALONE MODE!!!");
#else

    BMI423_ALGO_LOG_INFO("Start dual-ahrs Initialization");
#endif

    memset(&g_dahrs_data.dahrs_instance, 0, sizeof(g_dahrs_data.dahrs_instance));
    memset(&g_dahrs_data.dahrs_config, 0, sizeof(g_dahrs_data.dahrs_config));
    memset(&g_dahrs_data.ts_info, 0, sizeof(g_dahrs_data.ts_info));

    set_sensor_id(bmi423_sensor_id);

    g_dahrs_data.sensor_id = bmi423_sensor_id;
    g_dahrs_data.logging_every = LOGGING_EVERY_TIME;
    g_dahrs_data.send_fn = send_fn;
    g_dahrs_data.send_context = send_context;



    version = dual_ahrs_wrapper_get_version();
    if (!version.valid) {
        BMI423_ALGO_LOG_ERROR("Failed to get dual-ahrs version");
    } else {
        BMI423_ALGO_LOG_INFO("Dual-AHRS version: %u.%u.%u",
                             version.major, version.minor, version.patch);
    }

    g_dahrs_data.session_id++;
    dahrs_intf_default_config(&g_dahrs_data.dahrs_config);

    sensor_bmi423_get_hmc_params(bmi423_sensor_id, &own_mount);

    BMI423_ALGO_LOG_INFO("DAHRS INITALIZATION PARAMS SUMMARY");
    BMI423_ALGO_LOG_INFO("DAHRS: own mount hmc: %d %d %d %d", own_mount.hmc_output_w, own_mount.hmc_output_x, own_mount.hmc_output_y, own_mount.hmc_output_z);
    BMI423_ALGO_LOG_INFO("DAHRS: peer mount hmc: %d %d %d %d", peer_mount->hmc_output_w, peer_mount->hmc_output_x, peer_mount->hmc_output_y, peer_mount->hmc_output_z);
    BMI423_ALGO_LOG_INFO("DAHRS: is primary: %d session_id: %d", is_primary, (uint32_t)(g_dahrs_data.session_id));

    /* own mount */
    g_dahrs_data.dahrs_config.head_to_sensor[0][0] = q24_to_float(own_mount.hmc_output_w);
    g_dahrs_data.dahrs_config.head_to_sensor[0][1] = q24_to_float(own_mount.hmc_output_x);
    g_dahrs_data.dahrs_config.head_to_sensor[0][2] = q24_to_float(own_mount.hmc_output_y);
    g_dahrs_data.dahrs_config.head_to_sensor[0][3] = q24_to_float(own_mount.hmc_output_z);

    /* peer mount */
    g_dahrs_data.dahrs_config.head_to_sensor[1][0] = q24_to_float(peer_mount->hmc_output_w);
    g_dahrs_data.dahrs_config.head_to_sensor[1][1] = q24_to_float(peer_mount->hmc_output_x);
    g_dahrs_data.dahrs_config.head_to_sensor[1][2] = q24_to_float(peer_mount->hmc_output_y);
    g_dahrs_data.dahrs_config.head_to_sensor[1][3] = q24_to_float(peer_mount->hmc_output_z);

    g_dahrs_data.dahrs_config.is_primary = is_primary;
    g_dahrs_data.dahrs_config.session_id = g_dahrs_data.session_id;

#ifdef DAHRS_STANDALONE_SIM
    g_dahrs_data.dahrs_config.is_standalone = 1;
#endif
    rslt = dahrs_intf_init(&g_dahrs_data.dahrs_instance, &g_dahrs_data.dahrs_config);

    RETURN_ON_FAIL(rslt);

    if (!g_dahrs_data.software_unlocked) {
        rslt = dahrs_intf_set_connection(&g_dahrs_data.dahrs_instance, bmi423_comm_write, bmi423_comm_read);

        RETURN_ON_FAIL(rslt);

        g_dahrs_data.software_unlocked = TRUE;
    }

    BMI423_ALGO_LOG_INFO("Dual-AHRS initialization successful");

    return rslt;
}

int8_t dual_ahrs_wrapper_set_configuration(const dual_ahrs_wrapper_tuning_config_t *config)
{
    int rslt = DAHRS_INTF_OK;
    dahrs_intf_config_t dahrs_config;

    memcpy(&dahrs_config, &g_dahrs_data.dahrs_config, sizeof(dahrs_config));

    if (config == NULL) {
        dahrs_intf_config_t default_config;

        BMI423_ALGO_LOG_WARN("NULL pointer! using default configuration");
        dahrs_intf_default_config(&default_config);
        dahrs_config.peer_timeout_us = default_config.peer_timeout_us;
        dahrs_config.smoothing_sec = default_config.smoothing_sec;
        dahrs_config.recenter_still_sec = default_config.recenter_still_sec;
        dahrs_config.recenter_transition_sec = default_config.recenter_transition_sec;
        dahrs_config.recenter_tolerance_rad = default_config.recenter_tolerance_rad;
        dahrs_config.fast_rate_hz = default_config.fast_rate_hz;
    } else {
        dahrs_config.peer_timeout_us = config->peer_timeout_us;
        dahrs_config.smoothing_sec = config->smoothing_sec;
        dahrs_config.recenter_still_sec = config->recenter_still_sec;
        dahrs_config.recenter_transition_sec = config->recenter_transition_sec;
        dahrs_config.recenter_tolerance_rad = config->recenter_tolerance_rad;
        dahrs_config.fast_rate_hz = config->fast_rate_hz;
    }

    rslt = dahrs_intf_set_config_struct(&g_dahrs_data.dahrs_instance, &dahrs_config);
    if (rslt == DAHRS_INTF_OK) {
        memcpy(&g_dahrs_data.dahrs_config, &dahrs_config, sizeof(dahrs_config));
    }
    return rslt;
}

int8_t dual_ahrs_wrapper_get_configuration(dahrs_intf_config_t *config)
{
    int rslt = DAHRS_INTF_OK;
    if (config == NULL) {
        return -1;
    }

    rslt = dahrs_intf_get_config_struct(&g_dahrs_data.dahrs_instance, config);
    return rslt;
}

int8_t dual_ahrs_wrapper_get_status(dahrs_intf_status_t *status)
{
    int rslt = DAHRS_INTF_OK;
    if (status == NULL) {
        return -1;
    }

    rslt = dahrs_intf_get_status(&g_dahrs_data.dahrs_instance, status);
    return rslt;
}


int8_t dual_ahrs_wrapper_process(const fifo_item_t *fifo_data, float centered_head[4])
{
    int rslt = DAHRS_INTF_OK;
    dahrs_intf_step_input_t input;
    dahrs_intf_step_output_t output;
    dahrs_intf_sample_t sample;
    memset(&input, 0, sizeof(input));
    if (fifo_data == NULL || centered_head == NULL) {
        return -1;
    }

    if (!fifo_data->ts_xyz3_quaternion_temp_int32.ho_valid) {
        BMI423_ALGO_LOG_WARN("Head orientation wall clock not ready!");
        return -1;
    }

    sample.quaternion[0] = q24_to_float(fifo_data->ts_xyz3_quaternion_temp_int32.quant_w);
    sample.quaternion[1] = q24_to_float(fifo_data->ts_xyz3_quaternion_temp_int32.quant_x);
    sample.quaternion[2] = q24_to_float(fifo_data->ts_xyz3_quaternion_temp_int32.quant_y);
    sample.quaternion[3] = q24_to_float(fifo_data->ts_xyz3_quaternion_temp_int32.quant_z);

    sample.timestamp_us = bosch_timestamp_update(&g_dahrs_data.ts_info,
                                      fifo_data->ts_xyz3_quaternion_temp_int32.ho_ts);

    input.sample = &sample;
    input.message = NULL;
    input.message_size = 0;

    rslt = dahrs_intf_do_step(&g_dahrs_data.dahrs_instance, &input, &output);

    if (rslt != DAHRS_INTF_OK && rslt != DAHRS_INTF_NO_POSE) {
        BMI423_ALGO_LOG_ERROR("DAHRS step failed with error code %d", rslt);
        return rslt;
    }

    if (output.message_size != 0) {
        BMI423_ALGO_LOG_INFO("Sending DAHRS message of size %d", output.message_size);
        g_dahrs_data.send_fn(g_dahrs_data.send_context, output.message, output.message_size);
    }

    memcpy(centered_head, output.centered_head, sizeof(output.centered_head));

    if (g_dahrs_data.logging_count % g_dahrs_data.logging_every == 0)
    {
        BMI423_ALGO_LOG_INFO("DRIVER OUTPUT DAHRS centered head * 1e7: %d %d %d %d",
                             (int)(output.centered_head[0] * 1e7f), (int)(output.centered_head[1] * 1e7f),
                             (int)(output.centered_head[2] * 1e7f), (int)(output.centered_head[3] * 1e7f));
        g_dahrs_data.logging_count = 0;
    }
    g_dahrs_data.logging_count++;

    return rslt;
}

int8_t dual_ahrs_wrapper_process_peer_message(const uint8_t *message, uint16_t size)
{
    int rslt = DAHRS_INTF_OK;
    dahrs_intf_step_input_t input;
    dahrs_intf_step_output_t output;
    memset(&input, 0, sizeof(input));
    if (message == NULL || size == 0) {
        return -1;
    }

    input.sample = NULL;
    input.message = message;
    input.message_size = size;

    rslt = dahrs_intf_do_step(&g_dahrs_data.dahrs_instance, &input, &output);
    if (rslt != DAHRS_INTF_OK && rslt != DAHRS_INTF_NO_POSE) {
        BMI423_ALGO_LOG_ERROR("DAHRS step failed with error code %d", rslt);
        return rslt;
    }

    /* centered head now is irrelevant. */

    if (output.message_size != 0) {
        BMI423_ALGO_LOG_INFO("Sending DAHRS message of size %d", output.message_size);
        g_dahrs_data.send_fn(g_dahrs_data.send_context, output.message, output.message_size);
    }
    return DAHRS_INTF_OK;
}

int8_t dual_ahrs_wrapper_recenter(void)
{
    return dahrs_intf_recenter(&g_dahrs_data.dahrs_instance);
}