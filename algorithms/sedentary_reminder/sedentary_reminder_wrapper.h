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
#ifndef SEDENTARY_REMINDER_WRAPPER_H
#define SEDENTARY_REMINDER_WRAPPER_H
#include <sedentary_reminder_interface.h>
#include <debug_log/debug_log.h>
#include "sensor_hub.h"

#define SEDENTARY_REMINDER_SAMPLE_RATE (50.0f)
#define SEDENTARY_REMINDER_TIMEOUT_MS (60000u)
#define SEDENTARY_REMINDER_POSTURE_DEBOUNCE_MS (2000u)

int8_t sedentary_reminder_init(sensor_id_t bmi423_sensor_id);

int8_t sedentary_reminder_set_params(sedentary_reminder_intf_config_t *config);

int8_t sedentary_reminder_get_params(sedentary_reminder_intf_config_t *config);

int8_t sedentary_reminder_process(const fifo_item_t *fifo_data, sedentary_reminder_intf_output_t *output);
#endif /* SEDENTARY_REMINDER_WRAPPER_H */