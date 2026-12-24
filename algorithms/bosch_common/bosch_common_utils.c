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
#include "bosch_common_utils.h"
#include "bmi423_driver.h"


static sensor_id_t bmi423_sensor_id = 0;

uint64_t bosch_timestamp_update(bosch_timestamp_t *time, uint32_t ts_us)
{
    if (time->started) {
        time->elapsed_us += (uint32_t)(ts_us - time->last_us);
    } else {
        time->started = true;
        time->elapsed_us = ts_us;
    }
    time->last_us = ts_us;
    return time->elapsed_us;
}

void bosch_downsampler_init(bosch_downsampler_t *ds, uint32_t ideal_interval, uint32_t tolerance)
{
    ds->ideal_interval = ideal_interval;
    ds->tolerance = tolerance;
    ds->next_target = 0;
    ds->started = 0;
}

#define BOSCH_SENSOR_TIME_MASK (0x00FFFFFFu) /* sensor time is 24 bits */

bool bosch_downsampler_accept(bosch_downsampler_t *ds, uint32_t sensor_time)
{
    sensor_time &= BOSCH_SENSOR_TIME_MASK;

    if (!ds->started) {
        ds->started = 1;
        ds->next_target = (sensor_time + ds->ideal_interval) & BOSCH_SENSOR_TIME_MASK;
        return true;
    }

    /* 24-bit wrap-safe signed difference: sign-extend bit 23 */
    int32_t diff = (int32_t)((sensor_time - ds->next_target) << 8) >> 8;
    if (diff < -(int32_t)ds->tolerance) {
        return false;
    }
    if (diff > (int32_t)ds->ideal_interval) {
        /* data gap: resynchronize */
        ds->next_target = (sensor_time + ds->ideal_interval) & BOSCH_SENSOR_TIME_MASK;
    } else {
        /* fixed step so jitter does not accumulate */
        ds->next_target = (ds->next_target + ds->ideal_interval) & BOSCH_SENSOR_TIME_MASK;
    }
    return true;
}

bool bosch_sample_average(bosch_sample_averager_t *averager, float current_rate,
                          float expected_rate, const float sample[3], float average[3])
{
    if (averager == NULL || sample == NULL || average == NULL ||
        !(expected_rate > 0.0f) || !(current_rate >= expected_rate)) {
        return false;
    }

    if (averager->current_rate != current_rate || averager->expected_rate != expected_rate) {
        double ratio = (double)current_rate / (double)expected_rate;
        if (!(ratio < (double)UINT32_MAX + 0.5)) {
            return false;
        }
        uint32_t window_size = (uint32_t)(ratio + 0.5);

        averager->sum[0] = 0.0f;
        averager->sum[1] = 0.0f;
        averager->sum[2] = 0.0f;
        averager->count = 0;
        averager->window_size = window_size;
        averager->current_rate = current_rate;
        averager->expected_rate = expected_rate;
    }

    for (uint32_t axis = 0; axis < 3; axis++) {
        averager->sum[axis] += sample[axis];
    }

    averager->count++;
    if (averager->count < averager->window_size) {
        return false;
    }

    for (uint32_t axis = 0; axis < 3; axis++) {
        average[axis] = averager->sum[axis] / (float)averager->count;
        averager->sum[axis] = 0.0f;
    }
    averager->count = 0;
    return true;
}

int8_t bmi423_comm_write(uint8_t reg_addr, uint8_t *reg_data, uint8_t length)
{
    struct algo_transfer_data tx_data;
    sensor_status_t status;
    uint32_t *value = (uint32_t *)&tx_data;
    memset(&tx_data, 0, sizeof(tx_data));
    for (uint8_t i = 0; i < (length / 2 * 2); i += 2) {
        tx_data.buf[0] = reg_data[i];
        tx_data.buf[1] = reg_data[i + 1];
        tx_data.len = 2;
        tx_data.reg_addr = reg_addr + i;
        status = 
            sensor_configure(bmi423_sensor_id, SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_WRITE, *value);
        if (status != SENSOR_STATUS_SUCCESS) {
            BMI423_ALGO_LOG_ERROR("bmi423_comm_write: FAILED");
            return BMI423_TRANSFER_FAIL;
        }
    }
    if (length % 2 != 0) {
        tx_data.buf[0] = reg_data[length - 1];
        tx_data.len = 1;
        tx_data.reg_addr = reg_addr + length - 1;
        status = 
            sensor_configure(bmi423_sensor_id, SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_WRITE, *value);
        if (status != SENSOR_STATUS_SUCCESS) {
            BMI423_ALGO_LOG_ERROR("bmi423_comm_write: FAILED");
            return BMI423_TRANSFER_FAIL;
        }
    }
    return BMI423_TRANSFER_OK;
}

int8_t bmi423_comm_read(uint8_t reg_addr, uint8_t *reg_data, uint8_t length)
{
    struct algo_transfer_data rx_data;
    sensor_status_t status;
    bool ret = FALSE;
    uint32_t *value = (uint32_t *)&rx_data;
    memset(&rx_data, 0, sizeof(rx_data));
    for (uint8_t i = 0; i < (length / 2 * 2); i += 2) {
        rx_data.reg_addr = reg_addr + i;
        rx_data.len = 2;
        status = 
            sensor_configure(bmi423_sensor_id, SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_READ, *value);
        ret = sensor_get_configuration(bmi423_sensor_id,
                SENSOR_CONFIG_BMI423_ALGO_GET_SENSOR_VALUE, (uint32_t *)&rx_data);
        if (status != SENSOR_STATUS_SUCCESS || ret != TRUE) {
            BMI423_ALGO_LOG_ERROR("bmi423_comm_read: FAILED to get sensor value");
            return BMI423_TRANSFER_FAIL;
        }
        reg_data[i] = rx_data.buf[0];
        reg_data[i + 1] = rx_data.buf[1];
    }
    if (length % 2 != 0) {
        rx_data.reg_addr = reg_addr + length - 1;
        rx_data.len = 1;
        status = 
            sensor_configure(bmi423_sensor_id, SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_READ, *value);
        ret = sensor_get_configuration(bmi423_sensor_id,
                    SENSOR_CONFIG_BMI423_ALGO_GET_SENSOR_VALUE, (uint32_t *)&rx_data);
        if (status != SENSOR_STATUS_SUCCESS || ret != TRUE) {
            BMI423_ALGO_LOG_ERROR("bmi423_comm_read: FAILED to get sensor value");
            return BMI423_TRANSFER_FAIL;
        }
        reg_data[length - 1] = rx_data.buf[0];
    }
    return BMI423_TRANSFER_OK;
}

void set_sensor_id(sensor_id_t sensor_id)
{
    bmi423_sensor_id = sensor_id;
}