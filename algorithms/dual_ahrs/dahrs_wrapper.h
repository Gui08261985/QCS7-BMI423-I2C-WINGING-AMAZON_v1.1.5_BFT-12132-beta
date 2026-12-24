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

#ifndef DAHRS_WRAPPER_H
#define DAHRS_WRAPPER_H
#include <dahrs_interface.h>
#include <debug_log/debug_log.h>
#include <bmi423_api/bmi423_head_motion_reg.h>
#include "sensor_hub.h"
typedef void (*dual_ahrs_send_fn)(void *context,
								  const uint8_t *message,
								  uint16_t size);
typedef struct {
	uint32_t major;
	uint32_t minor;
	uint32_t patch;
	bool valid;
} dual_ahrs_version_t;

typedef struct {
	uint32_t peer_timeout_us;
	float smoothing_sec;
	float recenter_still_sec;
	float recenter_transition_sec;
	float recenter_tolerance_rad;
	uint16_t fast_rate_hz;
} dual_ahrs_wrapper_tuning_config_t;

dual_ahrs_version_t dual_ahrs_wrapper_get_version(void);

int8_t dual_ahrs_wrapper_init(sensor_id_t sensor_id,
							  bool is_primary,
							  const struct bmi423_hmc_output *peer_mount,
							  dual_ahrs_send_fn send_fn,
							  void *send_context);

int8_t dual_ahrs_wrapper_set_configuration(
	const dual_ahrs_wrapper_tuning_config_t *config);

int8_t dual_ahrs_wrapper_get_configuration(
	dahrs_intf_config_t *config);

int8_t dual_ahrs_wrapper_get_status(dahrs_intf_status_t *status);

int8_t dual_ahrs_wrapper_process(const fifo_item_t *fifo_data,
								 float centered_head[4]);

int8_t dual_ahrs_wrapper_process_peer_message(const uint8_t *message,
											  uint16_t size);

int8_t dual_ahrs_wrapper_recenter(void);

#endif // DAHRS_WRAPPER_H