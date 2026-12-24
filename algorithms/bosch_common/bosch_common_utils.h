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
#ifndef BOSCH_COMMON_UTILS_H
#define BOSCH_COMMON_UTILS_H

#include <stdlib.h>
#include <debug_log/debug_log.h>

#include "sensor_hub.h"

#define ALGO_OK                   0
#define SC_E_COM_FAIL     INT8_C(-6)

#define RETURN_ON_FAIL(rslt) \
    do { \
        if (rslt != ALGO_OK) { \
            BMI423_ALGO_LOG_ERROR("Error: %d", rslt); \
            return rslt; \
        } \
    } while(0)

#define RETURN_ON_FALSE(rslt) \
    do { \
        if (rslt == FALSE) { \
            BMI423_ALGO_LOG_ERROR("Error: %d", rslt); \
            return SC_E_COM_FAIL; \
        } \
    } while(0)


int8_t bmi423_comm_write(uint8_t reg_addr, uint8_t *reg_data, uint8_t length);

int8_t bmi423_comm_read(uint8_t reg_addr, uint8_t *reg_data, uint8_t length);

void set_sensor_id(sensor_id_t sensor_id);

typedef struct {
    uint64_t elapsed_us;
    uint32_t last_us;
    bool started;
} bosch_timestamp_t;

uint64_t bosch_timestamp_update(bosch_timestamp_t *time, uint32_t ts_us);

/* Sensor-time based downsampler; one instance per algorithm */
typedef struct {
    uint32_t ideal_interval; /* ticks between accepted samples */
    uint32_t tolerance;      /* accept a sample up to this many ticks early */
    uint32_t next_target;
    uint8_t  started;
} bosch_downsampler_t;

void bosch_downsampler_init(bosch_downsampler_t *ds, uint32_t ideal_interval, uint32_t tolerance);

/* Returns true if the sample at sensor_time should be fed to the algorithm */
bool bosch_downsampler_accept(bosch_downsampler_t *ds, uint32_t sensor_time);

typedef struct {
    float sum[3];
    uint32_t count;
    uint32_t window_size;
    float current_rate;
    float expected_rate;
} bosch_sample_averager_t;

/*
 * Initialize averager to zero before use. Rates must be positive, and
 * current_rate is assumed to be an integer multiple of expected_rate.
 * A rate change discards the partial window.
 * Returns true when average contains a new three-axis result; otherwise
 * returns false without modifying average.
 */
bool bosch_sample_average(bosch_sample_averager_t *averager, float current_rate,
                          float expected_rate, const float sample[3], float average[3]);

#define BMI423_ALGO_LOG_ERROR(format, ...) DEBUG_LOG_ERROR("[BOSCH-ALGO][ERR][%s:%d]"format, __func__, __LINE__,  ##__VA_ARGS__)
#define BMI423_ALGO_LOG_WARN(format, ...) DEBUG_LOG_WARN("[BOSCH-ALGO][WARN][%s:%d]"format, __func__, __LINE__,  ##__VA_ARGS__)
#define BMI423_ALGO_LOG_INFO(format, ...) DEBUG_LOG_INFO("[BOSCH-ALGO][INFO][%s:%d]"format, __func__, __LINE__,  ##__VA_ARGS__)
#define BMI423_ALGO_LOG_DEBUG(format, ...) DEBUG_LOG_DEBUG("[BOSCH-ALGO][DEBUG][%s:%d]"format, __func__, __LINE__,  ##__VA_ARGS__)
#define BMI423_ALGO_LOG_VERBOSE(format, ...) DEBUG_LOG_VERBOSE("[BOSCH-ALGO][VERBOSE][%s:%d]"format, __func__, __LINE__,  ##__VA_ARGS__)

#define BMI423_TRANSFER_OK 0
#define BMI423_TRANSFER_FAIL -1

#endif /* BOSCH_COMMON_UTILS_H */