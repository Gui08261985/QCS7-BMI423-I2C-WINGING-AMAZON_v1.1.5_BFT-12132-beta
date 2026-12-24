/**
 * Copyright (c) 2026 Bosch Sensortec GmbH. All rights reserved.
 *
 * BSD-3-Clause
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 */

/**
* @file       bmi423_dma_reg.c
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
*
*/

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#include "bmi423_defs.h"
#include "bmi423_dma_reg.h"

/******************************************************************************/
/***************************** Static Functions *******************************/
/******************************************************************************/

/* Function to calculate the two's complement for a given value and bit width */
int16_t two_comp(uint16_t value, uint8_t bitwidth)
{
    /* Check if the sign bit (MSB of the given bitwidth) is set,
     * indicating a negative value in two's complement representation */
    if (value & (1 << (bitwidth - 1)))
    {

        /* Sign bit is set: subtract 2^bitwidth to convert to signed negative value */
        return (int16_t)(value - (1 << bitwidth));
    }
    else
    {

        /* Sign bit is not set: value is positive, return as-is */
        return (int16_t)value;
    }
}

/* Function to calculate bit width from a mask */
static uint8_t mask2bitwidth(uint16_t mask)
{
    uint8_t bitwidth = 0;

    /* Count the number of bits set by right-shifting until mask becomes zero */
    while (mask)
    {
        bitwidth++;
        mask >>= 1;
    }

    return bitwidth;
}

/******************************************************************************/
/********************* DMA page function definitions **************************/
/******************************************************************************/

/*!
 * @brief This API is to get configuration parameters common across all features
 */
int8_t bmi423_reg_get_general_settings(uint8_t *opt_sw_pwr_save_en, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == opt_sw_pwr_save_en)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GENERAL_SETTINGS_GENERAL_SETTINGS, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *opt_sw_pwr_save_en = BMI423_GET_BITS_POS_0(reg_value,
                                                        BMI423_GENERAL_SETTINGS_GENERAL_SETTINGS_OPT_SW_PWR_SAVE_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration parameters common across all features
 */
int8_t bmi423_reg_set_general_settings(const uint8_t opt_sw_pwr_save_en, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_GENERAL_SETTINGS_GENERAL_SETTINGS,
                                 (uint8_t *)&reg_value,
                                 sizeof(reg_value),
                                 dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_GENERAL_SETTINGS_GENERAL_SETTINGS_OPT_SW_PWR_SAVE_EN,
                                          opt_sw_pwr_save_en);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_GENERAL_SETTINGS_GENERAL_SETTINGS,
                                     (const uint8_t *)data,
                                     sizeof(data),
                                     dev);
    }

    return result;
}

/*!
 * @brief This API is to get operating sample rates of generic interrupt features
 */
int8_t bmi423_reg_get_feature_odr_1(struct bmi423_feature_odr_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_FEATURE_ODR_FEATURE_ODR_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->rate_anymo = BMI423_GET_BITS_POS_0(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO);
            config->rate_nomo = BMI423_GET_BITS(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO);
            config->rate_lowg = BMI423_GET_BITS(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_LOWG);
            config->rate_highg = BMI423_GET_BITS(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_HIGHG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set operating sample rates of generic interrupt features
 */
int8_t bmi423_reg_set_feature_odr_1(const struct bmi423_feature_odr_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_ANYMO, config->rate_anymo);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_NOMO, config->rate_nomo);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_LOWG, config->rate_lowg);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_1_RATE_HIGHG, config->rate_highg);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_FEATURE_ODR_FEATURE_ODR_1, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get execution sample rate of step counter, significant motion
 */
int8_t bmi423_reg_get_feature_odr_2(struct bmi423_feature_odr_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_FEATURE_ODR_FEATURE_ODR_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->sc_sample_rate = BMI423_GET_BITS_POS_0(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_2_SC_SAMPLE_RATE);
            config->sigmo_sample_rate = BMI423_GET_BITS(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_2_SIGMO_SAMPLE_RATE);
            config->www_sample_rate = BMI423_GET_BITS(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_2_WWW_SAMPLE_RATE);
            config->wgd_sample_rate = BMI423_GET_BITS(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_2_WGD_SAMPLE_RATE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set execution sample rate of step counter, significant motion
 */
int8_t bmi423_reg_set_feature_odr_2(const struct bmi423_feature_odr_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_FEATURE_ODR_FEATURE_ODR_2_SC_SAMPLE_RATE,
                                          config->sc_sample_rate);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_FEATURE_ODR_FEATURE_ODR_2_SIGMO_SAMPLE_RATE,
                                    config->sigmo_sample_rate);
        reg_value =
            BMI423_SET_BITS(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_2_WWW_SAMPLE_RATE, config->www_sample_rate);
        reg_value =
            BMI423_SET_BITS(reg_value, BMI423_FEATURE_ODR_FEATURE_ODR_2_WGD_SAMPLE_RATE, config->wgd_sample_rate);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_FEATURE_ODR_FEATURE_ODR_2, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 */
int8_t bmi423_reg_get_gen_int_anymo_1(struct bmi423_gen_int_anymo_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->slope_thres_anymo = BMI423_GET_BITS_POS_0(reg_value,
                                                              BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_SLOPE_THRES_ANYMO);
            config->comb_sel_anymo = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_COMB_SEL_ANYMO);
            config->axis_sel_anymo = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_AXIS_SEL_ANYMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 */
int8_t bmi423_reg_set_gen_int_anymo_1(const struct bmi423_gen_int_anymo_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_SLOPE_THRES_ANYMO,
                                          config->slope_thres_anymo);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_COMB_SEL_ANYMO,
                                    config->comb_sel_anymo);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_1_AXIS_SEL_ANYMO,
                                    config->axis_sel_anymo);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_1, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 */
int8_t bmi423_reg_get_gen_int_anymo_2(struct bmi423_gen_int_anymo_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->hysteresis_anymo = BMI423_GET_BITS_POS_0(reg_value,
                                                             BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_HYSTERESIS_ANYMO);
            config->criterion_sel_anymo = BMI423_GET_BITS(reg_value,
                                                          BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_CRITERION_SEL_ANYMO);
            config->acc_ref_up_anymo =
                BMI423_GET_BITS(reg_value, BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_ACC_REF_UP_ANYMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 */
int8_t bmi423_reg_set_gen_int_anymo_2(const struct bmi423_gen_int_anymo_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_2,
                                     (uint8_t *)&reg_value,
                                     sizeof(reg_value),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_HYSTERESIS_ANYMO,
                                              config->hysteresis_anymo);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_CRITERION_SEL_ANYMO,
                                        config->criterion_sel_anymo);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_2_ACC_REF_UP_ANYMO,
                                        config->acc_ref_up_anymo);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_2,
                                         (const uint8_t *)data,
                                         sizeof(data),
                                         dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get configuration of timing related parameters for
 *          detection of any-motion events by generic interrupt
 */
int8_t bmi423_reg_get_gen_int_anymo_3(struct bmi423_gen_int_anymo_3 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_3, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->duration_anymo = BMI423_GET_BITS_POS_0(reg_value,
                                                           BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_3_DURATION_ANYMO);
            config->wait_time_anymo = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_3_WAIT_TIME_ANYMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of timing related parameters for
 *          detection of any-motion events by generic interrupt
 */
int8_t bmi423_reg_set_gen_int_anymo_3(const struct bmi423_gen_int_anymo_3 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_3_DURATION_ANYMO,
                                          config->duration_anymo);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_3_WAIT_TIME_ANYMO,
                                    config->wait_time_anymo);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_3, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for quiet time between interrupts
 */
int8_t bmi423_reg_get_gen_int_anymo_4(uint16_t *quiet_time_anymo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == quiet_time_anymo)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_4, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *quiet_time_anymo = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_4_QUIET_TIME_ANYMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for quiet time between interrupts
 */
int8_t bmi423_reg_set_gen_int_anymo_4(const uint16_t quiet_time_anymo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result =
        bmi423_get_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_4, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_4_QUIET_TIME_ANYMO,
                                          quiet_time_anymo);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_4, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get manually set acceleration signal reference for
 *          x-axis
 */
int8_t bmi423_reg_get_gen_int_anymo_5(uint16_t *ref_acc_x_anymo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == ref_acc_x_anymo)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_5, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *ref_acc_x_anymo = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_5_REF_ACC_X_ANYMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set manually set acceleration signal reference for
 *          x-axis
 */
int8_t bmi423_reg_set_gen_int_anymo_5(const uint16_t ref_acc_x_anymo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_5_REF_ACC_X_ANYMO, ref_acc_x_anymo);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_5, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get manually set acceleration signal reference for
 *          y-axis
 */
int8_t bmi423_reg_get_gen_int_anymo_6(uint16_t *ref_acc_y_anymo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == ref_acc_y_anymo)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_6, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *ref_acc_y_anymo = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_6_REF_ACC_Y_ANYMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set manually set acceleration signal reference for
 *          y-axis
 */
int8_t bmi423_reg_set_gen_int_anymo_6(const uint16_t ref_acc_y_anymo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_6_REF_ACC_Y_ANYMO, ref_acc_y_anymo);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_6, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get manually set acceleration signal reference for
 *          z-axis
 */
int8_t bmi423_reg_get_gen_int_anymo_7(uint16_t *ref_acc_z_anymo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == ref_acc_z_anymo)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_7, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *ref_acc_z_anymo = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_7_REF_ACC_Z_ANYMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set manually set acceleration signal reference for
 *          z-axis
 */
int8_t bmi423_reg_set_gen_int_anymo_7(const uint16_t ref_acc_z_anymo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_ANYMO_GEN_INT_ANYMO_7_REF_ACC_Z_ANYMO, ref_acc_z_anymo);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_ANYMO_GEN_INT_ANYMO_7, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 */
int8_t bmi423_reg_get_gen_int_nomo_1(struct bmi423_gen_int_nomo_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->slope_thres_nomo = BMI423_GET_BITS_POS_0(reg_value,
                                                             BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_SLOPE_THRES_NOMO);
            config->comb_sel_nomo = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_COMB_SEL_NOMO);
            config->axis_sel_nomo = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_AXIS_SEL_NOMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 */
int8_t bmi423_reg_set_gen_int_nomo_1(const struct bmi423_gen_int_nomo_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_SLOPE_THRES_NOMO,
                                          config->slope_thres_nomo);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_COMB_SEL_NOMO, config->comb_sel_nomo);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_1_AXIS_SEL_NOMO, config->axis_sel_nomo);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_1, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 */
int8_t bmi423_reg_get_gen_int_nomo_2(struct bmi423_gen_int_nomo_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->hysteresis_nomo = BMI423_GET_BITS_POS_0(reg_value,
                                                            BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_HYSTERESIS_NOMO);
            config->criterion_sel_nomo = BMI423_GET_BITS(reg_value,
                                                         BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_CRITERION_SEL_NOMO);
            config->acc_ref_up_nomo = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_ACC_REF_UP_NOMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 */
int8_t bmi423_reg_set_gen_int_nomo_2(const struct bmi423_gen_int_nomo_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_2,
                                     (uint8_t *)&reg_value,
                                     sizeof(reg_value),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_HYSTERESIS_NOMO,
                                              config->hysteresis_nomo);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_CRITERION_SEL_NOMO,
                                        config->criterion_sel_nomo);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GEN_INT_NOMO_GEN_INT_NOMO_2_ACC_REF_UP_NOMO,
                                        config->acc_ref_up_nomo);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_2,
                                         (const uint8_t *)data,
                                         sizeof(data),
                                         dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get configuration of timing related parameters for
 *          detection of no-motion events by generic interrupt
 */
int8_t bmi423_reg_get_gen_int_nomo_3(struct bmi423_gen_int_nomo_3 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_3, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->duration_nomo = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_3_DURATION_NOMO);
            config->wait_time_nomo = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_3_WAIT_TIME_NOMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of timing related parameters for
 *          detection of no-motion events by generic interrupt
 */
int8_t bmi423_reg_set_gen_int_nomo_3(const struct bmi423_gen_int_nomo_3 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_GEN_INT_NOMO_GEN_INT_NOMO_3_DURATION_NOMO,
                                          config->duration_nomo);
        reg_value =
            BMI423_SET_BITS(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_3_WAIT_TIME_NOMO, config->wait_time_nomo);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_3, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for quiet time between interrupts
 */
int8_t bmi423_reg_get_gen_int_nomo_4(uint16_t *quiet_time_nomo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == quiet_time_nomo)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_4, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *quiet_time_nomo = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_4_QUIET_TIME_NOMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for quiet time between interrupts
 */
int8_t bmi423_reg_set_gen_int_nomo_4(const uint16_t quiet_time_nomo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_4, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value =
            BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_4_QUIET_TIME_NOMO, quiet_time_nomo);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_4, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get manually set acceleration signal reference for
 *          x-axis
 */
int8_t bmi423_reg_get_gen_int_nomo_5(uint16_t *ref_acc_x_nomo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == ref_acc_x_nomo)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_5, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *ref_acc_x_nomo = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_5_REF_ACC_X_NOMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set manually set acceleration signal reference for
 *          x-axis
 */
int8_t bmi423_reg_set_gen_int_nomo_5(const uint16_t ref_acc_x_nomo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_5_REF_ACC_X_NOMO, ref_acc_x_nomo);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_5, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get manually set acceleration signal reference for
 *          y-axis
 */
int8_t bmi423_reg_get_gen_int_nomo_6(uint16_t *ref_acc_y_nomo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == ref_acc_y_nomo)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_6, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *ref_acc_y_nomo = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_6_REF_ACC_Y_NOMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set manually set acceleration signal reference for
 *          y-axis
 */
int8_t bmi423_reg_set_gen_int_nomo_6(const uint16_t ref_acc_y_nomo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_6_REF_ACC_Y_NOMO, ref_acc_y_nomo);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_6, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get manually set acceleration signal reference for
 *          z-axis
 */
int8_t bmi423_reg_get_gen_int_nomo_7(uint16_t *ref_acc_z_nomo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == ref_acc_z_nomo)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_7, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *ref_acc_z_nomo = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_7_REF_ACC_Z_NOMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set manually set acceleration signal reference for
 *          z-axis
 */
int8_t bmi423_reg_set_gen_int_nomo_7(const uint16_t ref_acc_z_nomo, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_NOMO_GEN_INT_NOMO_7_REF_ACC_Z_NOMO, ref_acc_z_nomo);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_NOMO_GEN_INT_NOMO_7, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 */
int8_t bmi423_reg_get_gen_int_lowg_1(struct bmi423_gen_int_lowg_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->slope_thres_lowg = BMI423_GET_BITS_POS_0(reg_value,
                                                             BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_SLOPE_THRES_LOWG);
            config->comb_sel_lowg = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_COMB_SEL_LOWG);
            config->axis_sel_lowg = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_AXIS_SEL_LOWG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 */
int8_t bmi423_reg_set_gen_int_lowg_1(const struct bmi423_gen_int_lowg_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_SLOPE_THRES_LOWG,
                                          config->slope_thres_lowg);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_COMB_SEL_LOWG, config->comb_sel_lowg);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_1_AXIS_SEL_LOWG, config->axis_sel_lowg);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_1, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 */
int8_t bmi423_reg_get_gen_int_lowg_2(struct bmi423_gen_int_lowg_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->hysteresis_lowg = BMI423_GET_BITS_POS_0(reg_value,
                                                            BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_HYSTERESIS_LOWG);
            config->criterion_sel_lowg = BMI423_GET_BITS(reg_value,
                                                         BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_CRITERION_SEL_LOWG);
            config->acc_ref_up_lowg = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_ACC_REF_UP_LOWG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 */
int8_t bmi423_reg_set_gen_int_lowg_2(const struct bmi423_gen_int_lowg_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_2,
                                     (uint8_t *)&reg_value,
                                     sizeof(reg_value),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_HYSTERESIS_LOWG,
                                              config->hysteresis_lowg);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_CRITERION_SEL_LOWG,
                                        config->criterion_sel_lowg);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GEN_INT_LOWG_GEN_INT_LOWG_2_ACC_REF_UP_LOWG,
                                        config->acc_ref_up_lowg);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_2,
                                         (const uint8_t *)data,
                                         sizeof(data),
                                         dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get configuration of timing related parameters for
 *          detection of low-g events by generic interrupt
 */
int8_t bmi423_reg_get_gen_int_lowg_3(struct bmi423_gen_int_lowg_3 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_3, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->duration_lowg = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_3_DURATION_LOWG);
            config->wait_time_lowg = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_3_WAIT_TIME_LOWG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of timing related parameters for
 *          detection of low-g events by generic interrupt
 */
int8_t bmi423_reg_set_gen_int_lowg_3(const struct bmi423_gen_int_lowg_3 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_GEN_INT_LOWG_GEN_INT_LOWG_3_DURATION_LOWG,
                                          config->duration_lowg);
        reg_value =
            BMI423_SET_BITS(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_3_WAIT_TIME_LOWG, config->wait_time_lowg);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_3, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for quiet time between interrupts
 */
int8_t bmi423_reg_get_gen_int_lowg_4(uint16_t *quiet_time_lowg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == quiet_time_lowg)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_4, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *quiet_time_lowg = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_4_QUIET_TIME_LOWG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for quiet time between interrupts
 */
int8_t bmi423_reg_set_gen_int_lowg_4(const uint16_t quiet_time_lowg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_4, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value =
            BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_4_QUIET_TIME_LOWG, quiet_time_lowg);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_4, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get manually set acceleration signal reference for
 *          x-axis
 */
int8_t bmi423_reg_get_gen_int_lowg_5(uint16_t *ref_acc_x_lowg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == ref_acc_x_lowg)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_5, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *ref_acc_x_lowg = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_5_REF_ACC_X_LOWG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set manually set acceleration signal reference for
 *          x-axis
 */
int8_t bmi423_reg_set_gen_int_lowg_5(const uint16_t ref_acc_x_lowg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_5_REF_ACC_X_LOWG, ref_acc_x_lowg);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_5, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get manually set acceleration signal reference for
 *          y-axis
 */
int8_t bmi423_reg_get_gen_int_lowg_6(uint16_t *ref_acc_y_lowg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == ref_acc_y_lowg)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_6, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *ref_acc_y_lowg = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_6_REF_ACC_Y_LOWG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set manually set acceleration signal reference for
 *          y-axis
 */
int8_t bmi423_reg_set_gen_int_lowg_6(const uint16_t ref_acc_y_lowg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_6_REF_ACC_Y_LOWG, ref_acc_y_lowg);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_6, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get manually set acceleration signal reference for
 *          z-axis
 */
int8_t bmi423_reg_get_gen_int_lowg_7(uint16_t *ref_acc_z_lowg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == ref_acc_z_lowg)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_7, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *ref_acc_z_lowg = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_7_REF_ACC_Z_LOWG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set manually set acceleration signal reference for
 *          z-axis
 */
int8_t bmi423_reg_set_gen_int_lowg_7(const uint16_t ref_acc_z_lowg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_LOWG_GEN_INT_LOWG_7_REF_ACC_Z_LOWG, ref_acc_z_lowg);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_LOWG_GEN_INT_LOWG_7, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 */
int8_t bmi423_reg_get_gen_int_highg_1(struct bmi423_gen_int_highg_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->slope_thres_highg = BMI423_GET_BITS_POS_0(reg_value,
                                                              BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_SLOPE_THRES_HIGHG);
            config->comb_sel_highg = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_COMB_SEL_HIGHG);
            config->axis_sel_highg = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_AXIS_SEL_HIGHG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of acceleration slope threshold,
 *          axis enabling and evaluation condition between axis
 */
int8_t bmi423_reg_set_gen_int_highg_1(const struct bmi423_gen_int_highg_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_SLOPE_THRES_HIGHG,
                                          config->slope_thres_highg);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_COMB_SEL_HIGHG,
                                    config->comb_sel_highg);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_1_AXIS_SEL_HIGHG,
                                    config->axis_sel_highg);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_1, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 */
int8_t bmi423_reg_get_gen_int_highg_2(struct bmi423_gen_int_highg_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->hysteresis_highg = BMI423_GET_BITS_POS_0(reg_value,
                                                             BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_HYSTERESIS_HIGHG);
            config->criterion_sel_highg = BMI423_GET_BITS(reg_value,
                                                          BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_CRITERION_SEL_HIGHG);
            config->acc_ref_up_highg =
                BMI423_GET_BITS(reg_value, BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_ACC_REF_UP_HIGHG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for hysteresis of acceleration
 *          slope, motion criterion selection and reference update mode selection.
 */
int8_t bmi423_reg_set_gen_int_highg_2(const struct bmi423_gen_int_highg_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_2,
                                     (uint8_t *)&reg_value,
                                     sizeof(reg_value),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_HYSTERESIS_HIGHG,
                                              config->hysteresis_highg);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_CRITERION_SEL_HIGHG,
                                        config->criterion_sel_highg);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_2_ACC_REF_UP_HIGHG,
                                        config->acc_ref_up_highg);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_2,
                                         (const uint8_t *)data,
                                         sizeof(data),
                                         dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get configuration of timing related parameters for
 *          detection of high-g events by generic interrupt
 */
int8_t bmi423_reg_get_gen_int_highg_3(struct bmi423_gen_int_highg_3 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_3, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->duration_highg = BMI423_GET_BITS_POS_0(reg_value,
                                                           BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_3_DURATION_HIGHG);
            config->wait_time_highg = BMI423_GET_BITS(reg_value, BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_3_WAIT_TIME_HIGHG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of timing related parameters for
 *          detection of high-g events by generic interrupt
 */
int8_t bmi423_reg_set_gen_int_highg_3(const struct bmi423_gen_int_highg_3 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_3_DURATION_HIGHG,
                                          config->duration_highg);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_3_WAIT_TIME_HIGHG,
                                    config->wait_time_highg);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_3, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for quiet time between interrupts
 */
int8_t bmi423_reg_get_gen_int_highg_4(uint16_t *quiet_time_highg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == quiet_time_highg)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_4, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *quiet_time_highg = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_4_QUIET_TIME_HIGHG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for quiet time between interrupts
 */
int8_t bmi423_reg_set_gen_int_highg_4(const uint16_t quiet_time_highg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result =
        bmi423_get_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_4, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_4_QUIET_TIME_HIGHG,
                                          quiet_time_highg);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_4, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get manually set acceleration signal reference for
 *          x-axis
 */
int8_t bmi423_reg_get_gen_int_highg_5(uint16_t *ref_acc_x_highg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == ref_acc_x_highg)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_5, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *ref_acc_x_highg = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_5_REF_ACC_X_HIGHG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set manually set acceleration signal reference for
 *          x-axis
 */
int8_t bmi423_reg_set_gen_int_highg_5(const uint16_t ref_acc_x_highg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_5_REF_ACC_X_HIGHG, ref_acc_x_highg);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_5, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get manually set acceleration signal reference for
 *          y-axis
 */
int8_t bmi423_reg_get_gen_int_highg_6(uint16_t *ref_acc_y_highg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == ref_acc_y_highg)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_6, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *ref_acc_y_highg = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_6_REF_ACC_Y_HIGHG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set manually set acceleration signal reference for
 *          y-axis
 */
int8_t bmi423_reg_set_gen_int_highg_6(const uint16_t ref_acc_y_highg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_6_REF_ACC_Y_HIGHG, ref_acc_y_highg);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_6, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get manually set acceleration signal reference for
 *          z-axis
 */
int8_t bmi423_reg_get_gen_int_highg_7(uint16_t *ref_acc_z_highg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == ref_acc_z_highg)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_7, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *ref_acc_z_highg = BMI423_GET_BITS_POS_0(reg_value, BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_7_REF_ACC_Z_HIGHG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set manually set acceleration signal reference for
 *          z-axis
 */
int8_t bmi423_reg_set_gen_int_highg_7(const uint16_t ref_acc_z_highg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GEN_INT_HIGHG_GEN_INT_HIGHG_7_REF_ACC_Z_HIGHG, ref_acc_z_highg);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_GEN_INT_HIGHG_GEN_INT_HIGHG_7, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get selection of the tap detection axis, gesture
 *          reporting approach, detection mode
 */
int8_t bmi423_reg_get_tap_detector_1(struct bmi423_tap_detector_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_TAP_DETECTOR_TAP_DETECTOR_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->axis_sel = BMI423_GET_BITS_POS_0(reg_value, BMI423_TAP_DETECTOR_TAP_DETECTOR_1_AXIS_SEL);
            config->wait_for_timeout = BMI423_GET_BITS(reg_value, BMI423_TAP_DETECTOR_TAP_DETECTOR_1_WAIT_FOR_TIMEOUT);
            config->max_peaks_for_tap =
                BMI423_GET_BITS(reg_value, BMI423_TAP_DETECTOR_TAP_DETECTOR_1_MAX_PEAKS_FOR_TAP);
            config->mode = BMI423_GET_BITS(reg_value, BMI423_TAP_DETECTOR_TAP_DETECTOR_1_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set selection of the tap detection axis, gesture
 *          reporting approach, detection mode
 */
int8_t bmi423_reg_set_tap_detector_1(const struct bmi423_tap_detector_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_TAP_DETECTOR_TAP_DETECTOR_1,
                                     (uint8_t *)&reg_value,
                                     sizeof(reg_value),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_TAP_DETECTOR_TAP_DETECTOR_1_AXIS_SEL, config->axis_sel);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_TAP_DETECTOR_TAP_DETECTOR_1_WAIT_FOR_TIMEOUT,
                                        config->wait_for_timeout);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_TAP_DETECTOR_TAP_DETECTOR_1_MAX_PEAKS_FOR_TAP,
                                        config->max_peaks_for_tap);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_TAP_DETECTOR_TAP_DETECTOR_1_MODE, config->mode);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_TAP_DETECTOR_TAP_DETECTOR_1,
                                         (const uint8_t *)data,
                                         sizeof(data),
                                         dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get tap detector setting
 */
int8_t bmi423_reg_get_tap_detector_2(struct bmi423_tap_detector_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_TAP_DETECTOR_TAP_DETECTOR_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->tap_peak_thres =
                BMI423_GET_BITS_POS_0(reg_value, BMI423_TAP_DETECTOR_TAP_DETECTOR_2_TAP_PEAK_THRES);
            config->max_gesture_dur = BMI423_GET_BITS(reg_value, BMI423_TAP_DETECTOR_TAP_DETECTOR_2_MAX_GESTURE_DUR);
        }
    }

    return result;
}

/*!
 * @brief This API is to set tap detector setting
 */
int8_t bmi423_reg_set_tap_detector_2(const struct bmi423_tap_detector_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_TAP_DETECTOR_TAP_DETECTOR_2_TAP_PEAK_THRES,
                                          config->tap_peak_thres);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_TAP_DETECTOR_TAP_DETECTOR_2_MAX_GESTURE_DUR,
                                    config->max_gesture_dur);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_TAP_DETECTOR_TAP_DETECTOR_2, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get tap detector setting
 */
int8_t bmi423_reg_get_tap_detector_3(struct bmi423_tap_detector_3 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_TAP_DETECTOR_TAP_DETECTOR_3, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->max_dur_between_peaks = BMI423_GET_BITS_POS_0(reg_value,
                                                                  BMI423_TAP_DETECTOR_TAP_DETECTOR_3_MAX_DUR_BETWEEN_PEAKS);
            config->tap_shock_settling_dur = BMI423_GET_BITS(reg_value,
                                                             BMI423_TAP_DETECTOR_TAP_DETECTOR_3_TAP_SHOCK_SETTLING_DUR);
            config->min_quiet_dur_between_taps = BMI423_GET_BITS(reg_value,
                                                                 BMI423_TAP_DETECTOR_TAP_DETECTOR_3_MIN_QUIET_DUR_BETWEEN_TAPS);
            config->quiet_time_after_gesture = BMI423_GET_BITS(reg_value,
                                                               BMI423_TAP_DETECTOR_TAP_DETECTOR_3_QUIET_TIME_AFTER_GESTURE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set tap detector setting
 */
int8_t bmi423_reg_set_tap_detector_3(const struct bmi423_tap_detector_3 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_TAP_DETECTOR_TAP_DETECTOR_3_MAX_DUR_BETWEEN_PEAKS,
                                          config->max_dur_between_peaks);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_TAP_DETECTOR_TAP_DETECTOR_3_TAP_SHOCK_SETTLING_DUR,
                                    config->tap_shock_settling_dur);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_TAP_DETECTOR_TAP_DETECTOR_3_MIN_QUIET_DUR_BETWEEN_TAPS,
                                    config->min_quiet_dur_between_taps);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_TAP_DETECTOR_TAP_DETECTOR_3_QUIET_TIME_AFTER_GESTURE,
                                    config->quiet_time_after_gesture);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_TAP_DETECTOR_TAP_DETECTOR_3, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for step counter
 *          watermark interrupt, restart of step counting and filter customization
 */
int8_t bmi423_reg_get_step_counter_1(struct bmi423_step_counter_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->sc_wm_level = BMI423_GET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_1_SC_WM_LEVEL);
            config->reset_counter = BMI423_GET_BITS(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_1_RESET_COUNTER);
            config->is_custom_filter = BMI423_GET_BITS(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_1_IS_CUSTOM_FILTER);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for step counter
 *          watermark interrupt, restart of step counting and filter customization
 */
int8_t bmi423_reg_set_step_counter_1(const struct bmi423_step_counter_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value =
            BMI423_SET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_1_SC_WM_LEVEL, config->sc_wm_level);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_1_RESET_COUNTER, config->reset_counter);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_STEP_COUNTER_STEP_COUNTER_1_IS_CUSTOM_FILTER,
                                    config->is_custom_filter);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_1, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get threshold for upper peak
 *          of acceleration magnitude for step detection
 */
int8_t bmi423_reg_get_step_counter_2(uint16_t *envelope_up_thres, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == envelope_up_thres)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *envelope_up_thres = BMI423_GET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_2_ENVELOPE_UP_THRES);
        }
    }

    return result;
}

/*!
 * @brief This API is to set threshold for upper peak
 *          of acceleration magnitude for step detection
 */
int8_t bmi423_reg_set_step_counter_2(const uint16_t envelope_up_thres, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value =
        BMI423_SET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_2_ENVELOPE_UP_THRES, envelope_up_thres);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_2, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get adaptive upper peak threshold decay
 *          coefficient
 */
int8_t bmi423_reg_get_step_counter_3(uint16_t *envelope_up_decay_coeff, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == envelope_up_decay_coeff)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_3, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *envelope_up_decay_coeff = BMI423_GET_BITS_POS_0(reg_value,
                                                             BMI423_STEP_COUNTER_STEP_COUNTER_3_ENVELOPE_UP_DECAY_COEFF);
        }
    }

    return result;
}

/*!
 * @brief This API is to set adaptive upper peak threshold decay
 *          coefficient
 */
int8_t bmi423_reg_set_step_counter_3(const uint16_t envelope_up_decay_coeff, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_STEP_COUNTER_STEP_COUNTER_3_ENVELOPE_UP_DECAY_COEFF,
                                      envelope_up_decay_coeff);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_3, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get threshold for lower peak
 *          of acceleration magnitude for step detection
 */
int8_t bmi423_reg_get_step_counter_4(uint16_t *envelope_down_thres, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == envelope_down_thres)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_4, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *envelope_down_thres = BMI423_GET_BITS_POS_0(reg_value,
                                                         BMI423_STEP_COUNTER_STEP_COUNTER_4_ENVELOPE_DOWN_THRES);
        }
    }

    return result;
}

/*!
 * @brief This API is to set threshold for lower peak
 *          of acceleration magnitude for step detection
 */
int8_t bmi423_reg_set_step_counter_4(const uint16_t envelope_down_thres, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_STEP_COUNTER_STEP_COUNTER_4_ENVELOPE_DOWN_THRES,
                                      envelope_down_thres);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_4, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get adaptive lower peak threshold decay
 *          coefficient
 */
int8_t bmi423_reg_get_step_counter_5(uint16_t *envelope_down_decay_coeff, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == envelope_down_decay_coeff)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_5, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *envelope_down_decay_coeff = BMI423_GET_BITS_POS_0(reg_value,
                                                               BMI423_STEP_COUNTER_STEP_COUNTER_5_ENVELOPE_DOWN_DECAY_COEFF);
        }
    }

    return result;
}

/*!
 * @brief This API is to set adaptive lower peak threshold decay
 *          coefficient
 */
int8_t bmi423_reg_set_step_counter_5(const uint16_t envelope_down_decay_coeff, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_STEP_COUNTER_STEP_COUNTER_5_ENVELOPE_DOWN_DECAY_COEFF,
                                      envelope_down_decay_coeff);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_5, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get exponential smoothing filter coefficient for
 *          computing
 *          mean of acceleration magnitude
 */
int8_t bmi423_reg_get_step_counter_6(uint16_t *acc_mean_decay_coeff, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_mean_decay_coeff)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_6, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_mean_decay_coeff = BMI423_GET_BITS_POS_0(reg_value,
                                                          BMI423_STEP_COUNTER_STEP_COUNTER_6_ACC_MEAN_DECAY_COEFF);
        }
    }

    return result;
}

/*!
 * @brief This API is to set exponential smoothing filter coefficient for
 *          computing
 *          mean of acceleration magnitude
 */
int8_t bmi423_reg_set_step_counter_6(const uint16_t acc_mean_decay_coeff, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_STEP_COUNTER_STEP_COUNTER_6_ACC_MEAN_DECAY_COEFF,
                                      acc_mean_decay_coeff);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_6, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get exponential smoothing filter coefficient for
 *          computing mean duration between steps
 */
int8_t bmi423_reg_get_step_counter_7(uint16_t *step_dur_mean_decay_coeff, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == step_dur_mean_decay_coeff)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_7, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *step_dur_mean_decay_coeff = BMI423_GET_BITS_POS_0(reg_value,
                                                               BMI423_STEP_COUNTER_STEP_COUNTER_7_STEP_DUR_MEAN_DECAY_COEFF);
        }
    }

    return result;
}

/*!
 * @brief This API is to set exponential smoothing filter coefficient for
 *          computing mean duration between steps
 */
int8_t bmi423_reg_set_step_counter_7(const uint16_t step_dur_mean_decay_coeff, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_STEP_COUNTER_STEP_COUNTER_7_STEP_DUR_MEAN_DECAY_COEFF,
                                      step_dur_mean_decay_coeff);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_7, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get configuration of step buffer size, filter
 *          cascading
 *          and step counter increment factor
 */
int8_t bmi423_reg_get_step_counter_8(struct bmi423_step_counter_8 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_8, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->step_buffer_size = BMI423_GET_BITS_POS_0(reg_value,
                                                             BMI423_STEP_COUNTER_STEP_COUNTER_8_STEP_BUFFER_SIZE);
            config->filter_cascade_enabled = BMI423_GET_BITS(reg_value,
                                                             BMI423_STEP_COUNTER_STEP_COUNTER_8_FILTER_CASCADE_ENABLED);
            config->step_counter_increment = BMI423_GET_BITS(reg_value,
                                                             BMI423_STEP_COUNTER_STEP_COUNTER_8_STEP_COUNTER_INCREMENT);
            config->en_half_step = BMI423_GET_BITS(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_8_EN_HALF_STEP);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of step buffer size, filter
 *          cascading
 *          and step counter increment factor
 */
int8_t bmi423_reg_set_step_counter_8(const struct bmi423_step_counter_8 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_8,
                                     (uint8_t *)&reg_value,
                                     sizeof(reg_value),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_STEP_COUNTER_STEP_COUNTER_8_STEP_BUFFER_SIZE,
                                              config->step_buffer_size);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_STEP_COUNTER_STEP_COUNTER_8_FILTER_CASCADE_ENABLED,
                                        config->filter_cascade_enabled);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_STEP_COUNTER_STEP_COUNTER_8_STEP_COUNTER_INCREMENT,
                                        config->step_counter_increment);
            reg_value =
                BMI423_SET_BITS(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_8_EN_HALF_STEP, config->en_half_step);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_8,
                                         (const uint8_t *)data,
                                         sizeof(data),
                                         dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get configuration of minimum duration between
 *          two consecutive steps while walking and running
 */
int8_t bmi423_reg_get_step_counter_9(struct bmi423_step_counter_9 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_9, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->peak_duration_min_walking = BMI423_GET_BITS_POS_0(reg_value,
                                                                      BMI423_STEP_COUNTER_STEP_COUNTER_9_PEAK_DURATION_MIN_WALKING);
            config->peak_duration_min_running = BMI423_GET_BITS(reg_value,
                                                                BMI423_STEP_COUNTER_STEP_COUNTER_9_PEAK_DURATION_MIN_RUNNING);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of minimum duration between
 *          two consecutive steps while walking and running
 */
int8_t bmi423_reg_set_step_counter_9(const struct bmi423_step_counter_9 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_STEP_COUNTER_STEP_COUNTER_9_PEAK_DURATION_MIN_WALKING,
                                          config->peak_duration_min_walking);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_STEP_COUNTER_STEP_COUNTER_9_PEAK_DURATION_MIN_RUNNING,
                                    config->peak_duration_min_running);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_9, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for activity detection
 */
int8_t bmi423_reg_get_step_counter_10(struct bmi423_step_counter_10 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_10, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->activity_detection_factor = BMI423_GET_BITS_POS_0(reg_value,
                                                                      BMI423_STEP_COUNTER_STEP_COUNTER_10_ACTIVITY_DETECTION_FACTOR);
            config->activity_detection_thres = BMI423_GET_BITS(reg_value,
                                                               BMI423_STEP_COUNTER_STEP_COUNTER_10_ACTIVITY_DETECTION_THRES);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for activity detection
 */
int8_t bmi423_reg_set_step_counter_10(const struct bmi423_step_counter_10 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_STEP_COUNTER_STEP_COUNTER_10_ACTIVITY_DETECTION_FACTOR,
                                          config->activity_detection_factor);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_STEP_COUNTER_STEP_COUNTER_10_ACTIVITY_DETECTION_THRES,
                                    config->activity_detection_thres);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_10, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for time sparsity
 *          of step occurance
 */
int8_t bmi423_reg_get_step_counter_11(struct bmi423_step_counter_11 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_11, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->step_duration_max = BMI423_GET_BITS_POS_0(reg_value,
                                                              BMI423_STEP_COUNTER_STEP_COUNTER_11_STEP_DURATION_MAX);
            config->step_duration_window = BMI423_GET_BITS(reg_value,
                                                           BMI423_STEP_COUNTER_STEP_COUNTER_11_STEP_DURATION_WINDOW);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for time sparsity
 *          of step occurance
 */
int8_t bmi423_reg_set_step_counter_11(const struct bmi423_step_counter_11 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_STEP_COUNTER_STEP_COUNTER_11_STEP_DURATION_MAX,
                                          config->step_duration_max);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_STEP_COUNTER_STEP_COUNTER_11_STEP_DURATION_WINDOW,
                                    config->step_duration_window);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_11, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for post-processing of
 *          detected step for step count
 */
int8_t bmi423_reg_get_step_counter_12(struct bmi423_step_counter_12 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_12, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->en_step_dur_pp =
                BMI423_GET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_12_EN_STEP_DUR_PP);
            config->step_dur_thres = BMI423_GET_BITS(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_12_STEP_DUR_THRES);
            config->en_mcr_pp = BMI423_GET_BITS(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_12_EN_MCR_PP);
            config->mcr_thres = BMI423_GET_BITS(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_12_MCR_THRES);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for post-processing of
 *          detected step for step count
 */
int8_t bmi423_reg_set_step_counter_12(const struct bmi423_step_counter_12 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_12,
                                     (uint8_t *)&reg_value,
                                     sizeof(reg_value),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_STEP_COUNTER_STEP_COUNTER_12_EN_STEP_DUR_PP,
                                              config->en_step_dur_pp);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_STEP_COUNTER_STEP_COUNTER_12_STEP_DUR_THRES,
                                        config->step_dur_thres);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_12_EN_MCR_PP, config->en_mcr_pp);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_12_MCR_THRES, config->mcr_thres);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_12,
                                         (const uint8_t *)data,
                                         sizeof(data),
                                         dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get config parameter register
 */
int8_t bmi423_reg_get_step_counter_13(uint16_t *config_param_1, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config_param_1)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_13, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *config_param_1 = BMI423_GET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_13_CONFIG_PARAM_1);
        }
    }

    return result;
}

/*!
 * @brief This API is to set config parameter register
 */
int8_t bmi423_reg_set_step_counter_13(const uint16_t config_param_1, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_13_CONFIG_PARAM_1, config_param_1);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_13, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get config parameter register
 */
int8_t bmi423_reg_get_step_counter_14(uint16_t *config_param_2, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config_param_2)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_14, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *config_param_2 = BMI423_GET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_14_CONFIG_PARAM_2);
        }
    }

    return result;
}

/*!
 * @brief This API is to set config parameter register
 */
int8_t bmi423_reg_set_step_counter_14(const uint16_t config_param_2, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_14_CONFIG_PARAM_2, config_param_2);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_14, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get config parameter register
 */
int8_t bmi423_reg_get_step_counter_15(uint16_t *config_param_3, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config_param_3)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_15, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *config_param_3 = BMI423_GET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_15_CONFIG_PARAM_3);
        }
    }

    return result;
}

/*!
 * @brief This API is to set config parameter register
 */
int8_t bmi423_reg_set_step_counter_15(const uint16_t config_param_3, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_15_CONFIG_PARAM_3, config_param_3);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_15, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get config parameter register
 */
int8_t bmi423_reg_get_step_counter_16(uint16_t *config_param_4, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config_param_4)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_16, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *config_param_4 = BMI423_GET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_16_CONFIG_PARAM_4);
        }
    }

    return result;
}

/*!
 * @brief This API is to set config parameter register
 */
int8_t bmi423_reg_set_step_counter_16(const uint16_t config_param_4, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_16_CONFIG_PARAM_4, config_param_4);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_16, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get config parameter register
 */
int8_t bmi423_reg_get_step_counter_17(uint16_t *config_param_5, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config_param_5)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_17, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *config_param_5 = BMI423_GET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_17_CONFIG_PARAM_5);
        }
    }

    return result;
}

/*!
 * @brief This API is to set config parameter register
 */
int8_t bmi423_reg_set_step_counter_17(const uint16_t config_param_5, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_17_CONFIG_PARAM_5, config_param_5);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_17, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get config parameter register
 */
int8_t bmi423_reg_get_step_counter_18(uint16_t *config_param_6, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config_param_6)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_18, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *config_param_6 = BMI423_GET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_18_CONFIG_PARAM_6);
        }
    }

    return result;
}

/*!
 * @brief This API is to set config parameter register
 */
int8_t bmi423_reg_set_step_counter_18(const uint16_t config_param_6, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_STEP_COUNTER_STEP_COUNTER_18_CONFIG_PARAM_6, config_param_6);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_18, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get size of the segment for detection of
 *          significant motion
 */
int8_t bmi423_reg_get_significant_motion_1(struct bmi423_significant_motion_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_1,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->segment_size = BMI423_GET_BITS_POS_0(reg_value,
                                                         BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_1_SEGMENT_SIZE);
            config->segment_count = BMI423_GET_BITS(reg_value,
                                                    BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_1_SEGMENT_COUNT);
        }
    }

    return result;
}

/*!
 * @brief This API is to set size of the segment for detection of
 *          significant motion
 */
int8_t bmi423_reg_set_significant_motion_1(const struct bmi423_significant_motion_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_1_SEGMENT_SIZE,
                                          config->segment_size);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_1_SEGMENT_COUNT,
                                    config->segment_count);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_1, (const uint8_t *)data, sizeof(data),
                                dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration of minimum value of peak to peak
 *          acceleration magnitude and mean crossing rate
 */
int8_t bmi423_reg_get_significant_motion_2(struct bmi423_significant_motion_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_2,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->p2p_min = BMI423_GET_BITS_POS_0(reg_value, BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_2_P2P_MIN);
            config->mcr_min = BMI423_GET_BITS(reg_value, BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_2_MCR_MIN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of minimum value of peak to peak
 *          acceleration magnitude and mean crossing rate
 */
int8_t bmi423_reg_set_significant_motion_2(const struct bmi423_significant_motion_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_2_P2P_MIN,
                                          config->p2p_min);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_2_MCR_MIN, config->mcr_min);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_2, (const uint8_t *)data, sizeof(data),
                                dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration of maximum value of peak to peak
 *          acceleration magnitude and mean crossing rate
 */
int8_t bmi423_reg_get_significant_motion_3(struct bmi423_significant_motion_3 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_3,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->p2p_max = BMI423_GET_BITS_POS_0(reg_value, BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_3_P2P_MAX);
            config->mcr_max = BMI423_GET_BITS(reg_value, BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_3_MCR_MAX);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of maximum value of peak to peak
 *          acceleration magnitude and mean crossing rate
 */
int8_t bmi423_reg_set_significant_motion_3(const struct bmi423_significant_motion_3 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_3_P2P_MAX,
                                          config->p2p_max);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_3_MCR_MAX, config->mcr_max);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_SIGNIFICANT_MOTION_SIGNIFICANT_MOTION_3, (const uint8_t *)data, sizeof(data),
                                dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for Setting 1
 */
int8_t bmi423_reg_get_wrist_gesture_detector_1(uint16_t *min_flick_peak_y_threshold, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == min_flick_peak_y_threshold)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_1,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *min_flick_peak_y_threshold = BMI423_GET_BITS_POS_0(reg_value,
                                                                BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_1_MIN_FLICK_PEAK_Y_THRESHOLD);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for Setting 1
 */
int8_t bmi423_reg_set_wrist_gesture_detector_1(const uint16_t min_flick_peak_y_threshold, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_1_MIN_FLICK_PEAK_Y_THRESHOLD,
                                      min_flick_peak_y_threshold);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_1,
                                 (const uint8_t *)data,
                                 sizeof(data),
                                 dev);

    return result;
}

/*!
 * @brief This API is to get configuration for Setting 2
 */
int8_t bmi423_reg_get_wrist_gesture_detector_2(uint16_t *min_flick_peak_z_threshold, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == min_flick_peak_z_threshold)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_2,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *min_flick_peak_z_threshold = BMI423_GET_BITS_POS_0(reg_value,
                                                                BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_2_MIN_FLICK_PEAK_Z_THRESHOLD);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for Setting 2
 */
int8_t bmi423_reg_set_wrist_gesture_detector_2(const uint16_t min_flick_peak_z_threshold, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_2_MIN_FLICK_PEAK_Z_THRESHOLD,
                                      min_flick_peak_z_threshold);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_2,
                                 (const uint8_t *)data,
                                 sizeof(data),
                                 dev);

    return result;
}

/*!
 * @brief This API is to get configuration for Setting 3
 */
int8_t bmi423_reg_get_wrist_gesture_detector_3(uint16_t *gravity_bound_x_neg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gravity_bound_x_neg)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_3,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gravity_bound_x_neg = BMI423_GET_BITS_POS_0(reg_value,
                                                         BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_3_GRAVITY_BOUND_X_NEG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for Setting 3
 */
int8_t bmi423_reg_set_wrist_gesture_detector_3(const uint16_t gravity_bound_x_neg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_3_GRAVITY_BOUND_X_NEG,
                                      gravity_bound_x_neg);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_3,
                                 (const uint8_t *)data,
                                 sizeof(data),
                                 dev);

    return result;
}

/*!
 * @brief This API is to get configuration for Setting 4
 */
int8_t bmi423_reg_get_wrist_gesture_detector_4(uint16_t *gravity_bound_x_pos, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gravity_bound_x_pos)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_4,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gravity_bound_x_pos = BMI423_GET_BITS_POS_0(reg_value,
                                                         BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_4_GRAVITY_BOUND_X_POS);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for Setting 4
 */
int8_t bmi423_reg_set_wrist_gesture_detector_4(const uint16_t gravity_bound_x_pos, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_4_GRAVITY_BOUND_X_POS,
                                      gravity_bound_x_pos);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_4,
                                 (const uint8_t *)data,
                                 sizeof(data),
                                 dev);

    return result;
}

/*!
 * @brief This API is to get configuration for Setting 5
 */
int8_t bmi423_reg_get_wrist_gesture_detector_5(uint16_t *gravity_bound_y_neg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gravity_bound_y_neg)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_5,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gravity_bound_y_neg = BMI423_GET_BITS_POS_0(reg_value,
                                                         BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_5_GRAVITY_BOUND_Y_NEG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for Setting 5
 */
int8_t bmi423_reg_set_wrist_gesture_detector_5(const uint16_t gravity_bound_y_neg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_5_GRAVITY_BOUND_Y_NEG,
                                      gravity_bound_y_neg);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_5,
                                 (const uint8_t *)data,
                                 sizeof(data),
                                 dev);

    return result;
}

/*!
 * @brief This API is to get configuration for Setting 6
 */
int8_t bmi423_reg_get_wrist_gesture_detector_6(uint16_t *gravity_bound_z_neg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gravity_bound_z_neg)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_6,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gravity_bound_z_neg = BMI423_GET_BITS_POS_0(reg_value,
                                                         BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_6_GRAVITY_BOUND_Z_NEG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for Setting 6
 */
int8_t bmi423_reg_set_wrist_gesture_detector_6(const uint16_t gravity_bound_z_neg, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_6_GRAVITY_BOUND_Z_NEG,
                                      gravity_bound_z_neg);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_6,
                                 (const uint8_t *)data,
                                 sizeof(data),
                                 dev);

    return result;
}

/*!
 * @brief This API is to get configuration for Setting 7
 */
int8_t bmi423_reg_get_wrist_gesture_detector_7(uint16_t *max_duration_jiggle_peaks, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == max_duration_jiggle_peaks)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_7,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *max_duration_jiggle_peaks = BMI423_GET_BITS_POS_0(reg_value,
                                                               BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_7_MAX_DURATION_JIGGLE_PEAKS);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for Setting 7
 */
int8_t bmi423_reg_set_wrist_gesture_detector_7(const uint16_t max_duration_jiggle_peaks, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_7_MAX_DURATION_JIGGLE_PEAKS,
                                      max_duration_jiggle_peaks);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_7,
                                 (const uint8_t *)data,
                                 sizeof(data),
                                 dev);

    return result;
}

/*!
 * @brief This API is to get configuration for Setting 8
 */
int8_t bmi423_reg_get_wrist_gesture_detector_8(uint8_t *device_wear_position, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == device_wear_position)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_8,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *device_wear_position = BMI423_GET_BITS_POS_0(reg_value,
                                                          BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_8_DEVICE_WEAR_POSITION);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for Setting 8
 */
int8_t bmi423_reg_set_wrist_gesture_detector_8(const uint8_t device_wear_position, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_8,
                                 (uint8_t *)&reg_value,
                                 sizeof(reg_value),
                                 dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_8_DEVICE_WEAR_POSITION,
                                          device_wear_position);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_WRIST_GESTURE_DETECTOR_WRIST_GESTURE_DETECTOR_8,
                                     (const uint8_t *)data,
                                     sizeof(data),
                                     dev);
    }

    return result;
}

/*!
 * @brief This API is to get maximum tilt angle for focus pose in portrait direction
 */
int8_t bmi423_reg_get_wrist_wear_wakeup_1(struct bmi423_wrist_wear_wakeup_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_1,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->angle_portrait_down = BMI423_GET_BITS_POS_0(reg_value,
                                                                BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_1_ANGLE_PORTRAIT_DOWN);
            config->angle_portrait_up = BMI423_GET_BITS(reg_value,
                                                        BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_1_ANGLE_PORTRAIT_UP);
        }
    }

    return result;
}

/*!
 * @brief This API is to set maximum tilt angle for focus pose in portrait direction
 */
int8_t bmi423_reg_set_wrist_wear_wakeup_1(const struct bmi423_wrist_wear_wakeup_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_1_ANGLE_PORTRAIT_DOWN,
                                          config->angle_portrait_down);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_1_ANGLE_PORTRAIT_UP,
                                    config->angle_portrait_up);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_1,
                                (const uint8_t *)data,
                                sizeof(data),
                                dev);
    }

    return result;
}

/*!
 * @brief This API is to get maximum tilt angle for focus pose in landscape direction
 */
int8_t bmi423_reg_get_wrist_wear_wakeup_2(struct bmi423_wrist_wear_wakeup_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_2,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->angle_landscape_right = BMI423_GET_BITS_POS_0(reg_value,
                                                                  BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_2_ANGLE_LANDSCAPE_RIGHT);
            config->angle_landscape_left = BMI423_GET_BITS(reg_value,
                                                           BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_2_ANGLE_LANDSCAPE_LEFT);
        }
    }

    return result;
}

/*!
 * @brief This API is to set maximum tilt angle for focus pose in landscape direction
 */
int8_t bmi423_reg_set_wrist_wear_wakeup_2(const struct bmi423_wrist_wear_wakeup_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_2_ANGLE_LANDSCAPE_RIGHT,
                                          config->angle_landscape_right);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_2_ANGLE_LANDSCAPE_LEFT,
                                    config->angle_landscape_left);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_2,
                                (const uint8_t *)data,
                                sizeof(data),
                                dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for minimum change of orientation angle for gesture detection in non-focus pose
 */
int8_t bmi423_reg_get_wrist_wear_wakeup_3(uint16_t *min_angle_non_focus_pose, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == min_angle_non_focus_pose)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_3,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *min_angle_non_focus_pose = BMI423_GET_BITS_POS_0(reg_value,
                                                              BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_3_MIN_ANGLE_NON_FOCUS_POSE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for minimum change of orientation angle for gesture detection in non-focus pose
 */
int8_t bmi423_reg_set_wrist_wear_wakeup_3(const uint16_t min_angle_non_focus_pose, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_3_MIN_ANGLE_NON_FOCUS_POSE,
                                      min_angle_non_focus_pose);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_3,
                                 (const uint8_t *)data,
                                 sizeof(data),
                                 dev);

    return result;
}

/*!
 * @brief This API is to get configuration for minimum change of orientation angle for gesture detection in focus pose
 */
int8_t bmi423_reg_get_wrist_wear_wakeup_4(uint16_t *min_angle_focus_pose, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == min_angle_focus_pose)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_4,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *min_angle_focus_pose = BMI423_GET_BITS_POS_0(reg_value,
                                                          BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_4_MIN_ANGLE_FOCUS_POSE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for minimum change of orientation angle for gesture detection in focus pose
 */
int8_t bmi423_reg_set_wrist_wear_wakeup_4(const uint16_t min_angle_focus_pose, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                      BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_4_MIN_ANGLE_FOCUS_POSE,
                                      min_angle_focus_pose);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_4,
                                 (const uint8_t *)data,
                                 sizeof(data),
                                 dev);

    return result;
}

/*!
 * @brief This API is to get configuration register for minimum durations in gesture classification
 */
int8_t bmi423_reg_get_wrist_wear_wakeup_5(struct bmi423_wrist_wear_wakeup_5 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_5,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->min_dur_in_motion = BMI423_GET_BITS_POS_0(reg_value,
                                                              BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_5_MIN_DUR_IN_MOTION);
            config->min_dur_static = BMI423_GET_BITS(reg_value,
                                                     BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_5_MIN_DUR_STATIC);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration register for minimum durations in gesture classification
 */
int8_t bmi423_reg_set_wrist_wear_wakeup_5(const struct bmi423_wrist_wear_wakeup_5 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_5_MIN_DUR_IN_MOTION,
                                          config->min_dur_in_motion);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_5_MIN_DUR_STATIC,
                                    config->min_dur_static);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_5,
                                (const uint8_t *)data,
                                sizeof(data),
                                dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for activation of wrist wear drop detection and stretch and pull down usecase
 */
int8_t bmi423_reg_get_wrist_wear_wakeup_6(struct bmi423_wrist_wear_wakeup_6 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6,
                                     (uint8_t *)data,
                                     sizeof(data),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->enable_drop = BMI423_GET_BITS_POS_0(reg_value,
                                                        BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6_ENABLE_DROP);
            config->enable_arm_stretch_pulldown = BMI423_GET_BITS(reg_value,
                                                                  BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6_ENABLE_ARM_STRETCH_PULLDOWN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for activation of wrist wear drop detection and stretch and pull down usecase
 */
int8_t bmi423_reg_set_wrist_wear_wakeup_6(const struct bmi423_wrist_wear_wakeup_6 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result =
            bmi423_get_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6,
                                (uint8_t *)&reg_value,
                                sizeof(reg_value),
                                dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6_ENABLE_DROP,
                                              config->enable_drop);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6_ENABLE_ARM_STRETCH_PULLDOWN,
                                        config->enable_arm_stretch_pulldown);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_WRIST_WEAR_WAKEUP_WRIST_WEAR_WAKEUP_6,
                                         (const uint8_t *)data,
                                         sizeof(data),
                                         dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get settings for voice activity detection
 */
int8_t bmi423_reg_get_vad_1(struct bmi423_vad_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_VAD_VAD_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->en_vad_chnl = BMI423_GET_BITS_POS_0(reg_value, BMI423_VAD_VAD_1_EN_VAD_CHNL);
            config->cls_mode = BMI423_GET_BITS(reg_value, BMI423_VAD_VAD_1_CLS_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set settings for voice activity detection
 */
int8_t bmi423_reg_set_vad_1(const struct bmi423_vad_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_VAD_VAD_1, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_VAD_VAD_1_EN_VAD_CHNL, config->en_vad_chnl);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_VAD_VAD_1_CLS_MODE, config->cls_mode);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_VAD_VAD_1, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get configurations for the accelerometer self-test
 */
int8_t bmi423_reg_get_acc_st(struct bmi423_acc_st *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_ACC_ST_ACC_ST, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->samples_to_meas = BMI423_GET_BITS_POS_0(reg_value, BMI423_ACC_ST_ACC_ST_SAMPLES_TO_MEAS);
            config->samples_to_settle = BMI423_GET_BITS(reg_value, BMI423_ACC_ST_ACC_ST_SAMPLES_TO_SETTLE);
            config->en_sig_int_valid = BMI423_GET_BITS(reg_value, BMI423_ACC_ST_ACC_ST_EN_SIG_INT_VALID);
            config->sig_int_thres = BMI423_GET_BITS(reg_value, BMI423_ACC_ST_ACC_ST_SIG_INT_THRES);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configurations for the accelerometer self-test
 */
int8_t bmi423_reg_set_acc_st(const struct bmi423_acc_st *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_ACC_ST_ACC_ST, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_ACC_ST_ACC_ST_SAMPLES_TO_MEAS, config->samples_to_meas);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_ACC_ST_ACC_ST_SAMPLES_TO_SETTLE, config->samples_to_settle);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_ACC_ST_ACC_ST_EN_SIG_INT_VALID, config->en_sig_int_valid);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_ACC_ST_ACC_ST_SIG_INT_THRES, config->sig_int_thres);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_ACC_ST_ACC_ST, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset error estimation configurations
 */
int8_t bmi423_reg_get_acc_offs_est_1(struct bmi423_acc_offs_est_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_EST_ACC_OFFS_EST_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->samples_to_measure = BMI423_GET_BITS_POS_0(reg_value,
                                                               BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_SAMPLES_TO_MEASURE);
            config->samples_to_settle =
                BMI423_GET_BITS(reg_value, BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_SAMPLES_TO_SETTLE);
            config->en_sig_int_valid = BMI423_GET_BITS(reg_value, BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_EN_SIG_INT_VALID);
            config->sig_int_thres = BMI423_GET_BITS(reg_value, BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_SIG_INT_THRES);
            config->apply_corr = BMI423_GET_BITS(reg_value, BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_APPLY_CORR);
            config->axis_1g = BMI423_GET_BITS(reg_value, BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_AXIS_1G);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset error estimation configurations
 */
int8_t bmi423_reg_set_acc_offs_est_1(const struct bmi423_acc_offs_est_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_EST_ACC_OFFS_EST_1,
                                     (uint8_t *)&reg_value,
                                     sizeof(reg_value),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_SAMPLES_TO_MEASURE,
                                              config->samples_to_measure);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_SAMPLES_TO_SETTLE,
                                        config->samples_to_settle);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_EN_SIG_INT_VALID,
                                        config->en_sig_int_valid);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_SIG_INT_THRES,
                                        config->sig_int_thres);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_APPLY_CORR, config->apply_corr);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_ACC_OFFS_EST_ACC_OFFS_EST_1_AXIS_1G, config->axis_1g);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_ACC_OFFS_EST_ACC_OFFS_EST_1,
                                         (const uint8_t *)data,
                                         sizeof(data),
                                         dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get configuration register 1 for the gyroscope self-test
 */
int8_t bmi423_reg_get_gyr_st_conf_1(struct bmi423_gyr_st_conf_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GYR_ST_GYR_ST_CONF_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->samples_to_measure =
                BMI423_GET_BITS_POS_0(reg_value, BMI423_GYR_ST_GYR_ST_CONF_1_SAMPLES_TO_MEASURE);
            config->samples_to_settle = BMI423_GET_BITS(reg_value, BMI423_GYR_ST_GYR_ST_CONF_1_SAMPLES_TO_SETTLE);
            config->en_sig_int_valid = BMI423_GET_BITS(reg_value, BMI423_GYR_ST_GYR_ST_CONF_1_EN_SIG_INT_VALID);
            config->sig_int_thres = BMI423_GET_BITS(reg_value, BMI423_GYR_ST_GYR_ST_CONF_1_SIG_INT_THRES);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration register 1 for the gyroscope self-test
 */
int8_t bmi423_reg_set_gyr_st_conf_1(const struct bmi423_gyr_st_conf_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_GYR_ST_GYR_ST_CONF_1, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_GYR_ST_GYR_ST_CONF_1_SAMPLES_TO_MEASURE,
                                              config->samples_to_measure);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GYR_ST_GYR_ST_CONF_1_SAMPLES_TO_SETTLE,
                                        config->samples_to_settle);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GYR_ST_GYR_ST_CONF_1_EN_SIG_INT_VALID,
                                        config->en_sig_int_valid);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_GYR_ST_GYR_ST_CONF_1_SIG_INT_THRES, config->sig_int_thres);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_GYR_ST_GYR_ST_CONF_1, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get configuration register 2 for the gyroscope self-test
 */
int8_t bmi423_reg_get_gyr_st_conf_2(struct bmi423_gyr_st_conf_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GYR_ST_GYR_ST_CONF_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->en_motion_detect = BMI423_GET_BITS_POS_0(reg_value, BMI423_GYR_ST_GYR_ST_CONF_2_EN_MOTION_DETECT);
            config->motion_detect_thres = BMI423_GET_BITS(reg_value, BMI423_GYR_ST_GYR_ST_CONF_2_MOTION_DETECT_THRES);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration register 2 for the gyroscope self-test
 */
int8_t bmi423_reg_set_gyr_st_conf_2(const struct bmi423_gyr_st_conf_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_GYR_ST_GYR_ST_CONF_2, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_GYR_ST_GYR_ST_CONF_2_EN_MOTION_DETECT,
                                              config->en_motion_detect);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GYR_ST_GYR_ST_CONF_2_MOTION_DETECT_THRES,
                                        config->motion_detect_thres);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_GYR_ST_GYR_ST_CONF_2, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope offset error estimation configurations
 */
int8_t bmi423_reg_get_gyr_offs_est_1(struct bmi423_gyr_offs_est_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GYR_OFFS_EST_GYR_OFFS_EST_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->samples_to_measure = BMI423_GET_BITS_POS_0(reg_value,
                                                               BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_SAMPLES_TO_MEASURE);
            config->samples_to_settle =
                BMI423_GET_BITS(reg_value, BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_SAMPLES_TO_SETTLE);
            config->en_sig_int_valid = BMI423_GET_BITS(reg_value, BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_EN_SIG_INT_VALID);
            config->sig_int_thres = BMI423_GET_BITS(reg_value, BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_SIG_INT_THRES);
            config->apply_corr = BMI423_GET_BITS(reg_value, BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_APPLY_CORR);
        }
    }

    return result;
}

/*!
 * @brief This API is to set gyroscope offset error estimation configurations
 */
int8_t bmi423_reg_set_gyr_offs_est_1(const struct bmi423_gyr_offs_est_1 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_GYR_OFFS_EST_GYR_OFFS_EST_1,
                                     (uint8_t *)&reg_value,
                                     sizeof(reg_value),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_SAMPLES_TO_MEASURE,
                                              config->samples_to_measure);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_SAMPLES_TO_SETTLE,
                                        config->samples_to_settle);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_EN_SIG_INT_VALID,
                                        config->en_sig_int_valid);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_SIG_INT_THRES,
                                        config->sig_int_thres);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_GYR_OFFS_EST_GYR_OFFS_EST_1_APPLY_CORR, config->apply_corr);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_GYR_OFFS_EST_GYR_OFFS_EST_1,
                                         (const uint8_t *)data,
                                         sizeof(data),
                                         dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope offset error estimation configurations
 */
int8_t bmi423_reg_get_gyr_offs_est_2(struct bmi423_gyr_offs_est_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GYR_OFFS_EST_GYR_OFFS_EST_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->en_motion_detect = BMI423_GET_BITS_POS_0(reg_value,
                                                             BMI423_GYR_OFFS_EST_GYR_OFFS_EST_2_EN_MOTION_DETECT);
            config->motion_detect_thres = BMI423_GET_BITS(reg_value,
                                                          BMI423_GYR_OFFS_EST_GYR_OFFS_EST_2_MOTION_DETECT_THRES);
        }
    }

    return result;
}

/*!
 * @brief This API is to set gyroscope offset error estimation configurations
 */
int8_t bmi423_reg_set_gyr_offs_est_2(const struct bmi423_gyr_offs_est_2 *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_GYR_OFFS_EST_GYR_OFFS_EST_2,
                                     (uint8_t *)&reg_value,
                                     sizeof(reg_value),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_GYR_OFFS_EST_GYR_OFFS_EST_2_EN_MOTION_DETECT,
                                              config->en_motion_detect);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GYR_OFFS_EST_GYR_OFFS_EST_2_MOTION_DETECT_THRES,
                                        config->motion_detect_thres);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_GYR_OFFS_EST_GYR_OFFS_EST_2,
                                         (const uint8_t *)data,
                                         sizeof(data),
                                         dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get self-test (accelerometer and gyroscope) results
 */
int8_t bmi423_reg_get_st_result(struct bmi423_st_result *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GYR_ACC_ST_RESULT_ST_RESULT, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->acc_sens_x_ok = BMI423_GET_BITS_POS_0(reg_value, BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_X_OK);
            config->acc_sens_y_ok = BMI423_GET_BITS(reg_value, BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_Y_OK);
            config->acc_sens_z_ok = BMI423_GET_BITS(reg_value, BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_Z_OK);
            config->gyr_sens_x_ok = BMI423_GET_BITS(reg_value, BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_X_OK);
            config->gyr_sens_y_ok = BMI423_GET_BITS(reg_value, BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_Y_OK);
            config->gyr_sens_z_ok = BMI423_GET_BITS(reg_value, BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_Z_OK);
            config->gyr_drive_ok = BMI423_GET_BITS(reg_value, BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_DRIVE_OK);
            config->acc_st_ok = BMI423_GET_BITS(reg_value, BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_ST_OK);
            config->gyr_st_ok = BMI423_GET_BITS(reg_value, BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_ST_OK);
        }
    }

    return result;
}

/*!
 * @brief This API is to set self-test (accelerometer and gyroscope) results
 */
int8_t bmi423_reg_set_st_result(const struct bmi423_st_result *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_GYR_ACC_ST_RESULT_ST_RESULT,
                                     (uint8_t *)&reg_value,
                                     sizeof(reg_value),
                                     dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_X_OK,
                                              config->acc_sens_x_ok);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_Y_OK,
                                        config->acc_sens_y_ok);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_SENS_Z_OK,
                                        config->acc_sens_z_ok);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_X_OK,
                                        config->gyr_sens_x_ok);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_Y_OK,
                                        config->gyr_sens_y_ok);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_SENS_Z_OK,
                                        config->gyr_sens_z_ok);
            reg_value =
                BMI423_SET_BITS(reg_value, BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_DRIVE_OK, config->gyr_drive_ok);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_GYR_ACC_ST_RESULT_ST_RESULT_ACC_ST_OK, config->acc_st_ok);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_GYR_ACC_ST_RESULT_ST_RESULT_GYR_ST_OK, config->gyr_st_ok);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_GYR_ACC_ST_RESULT_ST_RESULT,
                                         (const uint8_t *)data,
                                         sizeof(data),
                                         dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset estimation result for 8g range X-Axis
 */
int8_t bmi423_reg_get_acc_offs_est_8g_x(int8_t *offs_est_8g_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == offs_est_8g_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);

            /* Extract the relevant bits for FOC offset using the bitmask */
            uint16_t offset = BMI423_GET_BITS_POS_0(reg_value, BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_X_OFFS_EST_8G_X);

            /* Perform two's complement conversion to handle signed offset */
            *offs_est_8g_x =
                two_comp(offset, mask2bitwidth(BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_X_OFFS_EST_8G_X_MSK));
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset estimation result for 8g range X-Axis
 */
int8_t bmi423_reg_set_acc_offs_est_8g_x(const int8_t offs_est_8g_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_X,
                                 (uint8_t *)&reg_value,
                                 sizeof(reg_value),
                                 dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_X_OFFS_EST_8G_X,
                                          offs_est_8g_x);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_X,
                                     (const uint8_t *)data,
                                     sizeof(data),
                                     dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset estimation result for 8g range Y-Axis
 */
int8_t bmi423_reg_get_acc_offs_est_8g_y(int8_t *offs_est_8g_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == offs_est_8g_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);

            /* Extract the relevant bits for FOC offset using the bitmask */
            uint16_t offset = BMI423_GET_BITS_POS_0(reg_value, BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Y_OFFS_EST_8G_Y);

            /* Perform two's complement conversion to handle signed offset */
            *offs_est_8g_y =
                two_comp(offset, mask2bitwidth(BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Y_OFFS_EST_8G_Y_MSK));
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset estimation result for 8g range Y-Axis
 */
int8_t bmi423_reg_set_acc_offs_est_8g_y(const int8_t offs_est_8g_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Y,
                                 (uint8_t *)&reg_value,
                                 sizeof(reg_value),
                                 dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Y_OFFS_EST_8G_Y,
                                          offs_est_8g_y);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Y,
                                     (const uint8_t *)data,
                                     sizeof(data),
                                     dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset estimation result for 8g range Y-Axis
 */
int8_t bmi423_reg_get_acc_offs_est_8g_z(int8_t *offs_est_8g_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == offs_est_8g_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);

            /* Extract the relevant bits for FOC offset using the bitmask */
            uint16_t offset = BMI423_GET_BITS_POS_0(reg_value, BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Z_OFFS_EST_8G_Z);

            /* Perform two's complement conversion to handle signed offset */
            *offs_est_8g_z =
                two_comp(offset, mask2bitwidth(BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Z_OFFS_EST_8G_Z_MSK));
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset estimation result for 8g range Y-Axis
 */
int8_t bmi423_reg_set_acc_offs_est_8g_z(const int8_t offs_est_8g_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Z,
                                 (uint8_t *)&reg_value,
                                 sizeof(reg_value),
                                 dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Z_OFFS_EST_8G_Z,
                                          offs_est_8g_z);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_8G_Z,
                                     (const uint8_t *)data,
                                     sizeof(data),
                                     dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset estimation result for 32g range X-Axis
 */
int8_t bmi423_reg_get_acc_offs_est_32g_x(int8_t *offs_est_32g_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == offs_est_32g_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);

            /* Extract the relevant bits for FOC offset using the bitmask */
            uint16_t offset =
                BMI423_GET_BITS_POS_0(reg_value, BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_X_OFFS_EST_32G_X);

            /* Perform two's complement conversion to handle signed offset */
            *offs_est_32g_x =
                two_comp(offset, mask2bitwidth(BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_X_OFFS_EST_32G_X_MSK));
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset estimation result for 32g range X-Axis
 */
int8_t bmi423_reg_set_acc_offs_est_32g_x(const int8_t offs_est_32g_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_X,
                                 (uint8_t *)&reg_value,
                                 sizeof(reg_value),
                                 dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_X_OFFS_EST_32G_X,
                                          offs_est_32g_x);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_X,
                                     (const uint8_t *)data,
                                     sizeof(data),
                                     dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset estimation result for 32g range Y-Axis
 */
int8_t bmi423_reg_get_acc_offs_est_32g_y(int8_t *offs_est_32g_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == offs_est_32g_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);

            uint16_t offset =
                BMI423_GET_BITS_POS_0(reg_value, BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Y_OFFS_EST_32G_Y);

            /* Perform two's complement conversion to handle signed offset */
            *offs_est_32g_y =
                two_comp(offset, mask2bitwidth(BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Y_OFFS_EST_32G_Y_MSK));
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset estimation result for 32g range Y-Axis
 */
int8_t bmi423_reg_set_acc_offs_est_32g_y(const int8_t offs_est_32g_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Y,
                                 (uint8_t *)&reg_value,
                                 sizeof(reg_value),
                                 dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Y_OFFS_EST_32G_Y,
                                          offs_est_32g_y);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Y,
                                     (const uint8_t *)data,
                                     sizeof(data),
                                     dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset estimation result for 32g range Y-Axis
 */
int8_t bmi423_reg_get_acc_offs_est_32g_z(int8_t *offs_est_32g_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == offs_est_32g_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);

            /* Extract the relevant bits for FOC offset using the bitmask */
            uint16_t offset =
                BMI423_GET_BITS_POS_0(reg_value, BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Z_OFFS_EST_32G_Z);

            /* Perform two's complement conversion to handle signed offset */
            *offs_est_32g_z =
                two_comp(offset, mask2bitwidth(BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Z_OFFS_EST_32G_Z_MSK));
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset estimation result for 32g range Y-Axis
 */
int8_t bmi423_reg_set_acc_offs_est_32g_z(const int8_t offs_est_32g_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Z,
                                 (uint8_t *)&reg_value,
                                 sizeof(reg_value),
                                 dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                          BMI423_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Z_OFFS_EST_32G_Z,
                                          offs_est_32g_z);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_dma_regs(BMI423_REG_ACC_OFFS_RESULT_ACC_OFFS_EST_32G_Z,
                                     (const uint8_t *)data,
                                     sizeof(data),
                                     dev);
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope offset estimation result for X-Axis
 */
int8_t bmi423_reg_get_gyr_offs_est_x(int8_t *offs_est_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == offs_est_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GYR_OFFS_RESULT_GYR_OFFS_EST_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *offs_est_x = BMI423_GET_BITS_POS_0(reg_value, BMI423_GYR_OFFS_RESULT_GYR_OFFS_EST_X_OFFS_EST_X);
        }
    }

    return result;
}

/*!
 * @brief This API is to set gyroscope offset estimation result for X-Axis
 */
int8_t bmi423_reg_set_gyr_offs_est_x(const int8_t offs_est_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_GYR_OFFS_RESULT_GYR_OFFS_EST_X,
                                 (uint8_t *)&reg_value,
                                 sizeof(reg_value),
                                 dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GYR_OFFS_RESULT_GYR_OFFS_EST_X_OFFS_EST_X, offs_est_x);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_GYR_OFFS_RESULT_GYR_OFFS_EST_X, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope offset estimation result for Y-Axis
 */
int8_t bmi423_reg_get_gyr_offs_est_y(int8_t *offs_est_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == offs_est_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GYR_OFFS_RESULT_GYR_OFFS_EST_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *offs_est_y = BMI423_GET_BITS_POS_0(reg_value, BMI423_GYR_OFFS_RESULT_GYR_OFFS_EST_Y_OFFS_EST_Y);
        }
    }

    return result;
}

/*!
 * @brief This API is to set gyroscope offset estimation result for Y-Axis
 */
int8_t bmi423_reg_set_gyr_offs_est_y(const int8_t offs_est_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_GYR_OFFS_RESULT_GYR_OFFS_EST_Y,
                                 (uint8_t *)&reg_value,
                                 sizeof(reg_value),
                                 dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GYR_OFFS_RESULT_GYR_OFFS_EST_Y_OFFS_EST_Y, offs_est_y);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_GYR_OFFS_RESULT_GYR_OFFS_EST_Y, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope offset estimation result for Z-Axis
 */
int8_t bmi423_reg_get_gyr_offs_est_z(int8_t *offs_est_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == offs_est_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_GYR_OFFS_RESULT_GYR_OFFS_EST_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *offs_est_z = BMI423_GET_BITS_POS_0(reg_value, BMI423_GYR_OFFS_RESULT_GYR_OFFS_EST_Z_OFFS_EST_Z);
        }
    }

    return result;
}

/*!
 * @brief This API is to set gyroscope offset estimation result for Z-Axis
 */
int8_t bmi423_reg_set_gyr_offs_est_z(const int8_t offs_est_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_dma_regs(BMI423_REG_GYR_OFFS_RESULT_GYR_OFFS_EST_Z,
                                 (uint8_t *)&reg_value,
                                 sizeof(reg_value),
                                 dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_GYR_OFFS_RESULT_GYR_OFFS_EST_Z_OFFS_EST_Z, offs_est_z);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result =
            bmi423_set_dma_regs(BMI423_REG_GYR_OFFS_RESULT_GYR_OFFS_EST_Z, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get describes axis map settings
 */
int8_t bmi423_reg_get_axis_map(struct bmi423_axis_map *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_dma_regs(BMI423_REG_AXIS_MAP_AXIS_MAP, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->axis_ex = BMI423_GET_BITS_POS_0(reg_value, BMI423_AXIS_MAP_AXIS_MAP_AXIS_EX);
            config->invert_x = BMI423_GET_BITS(reg_value, BMI423_AXIS_MAP_AXIS_MAP_INVERT_X);
            config->invert_y = BMI423_GET_BITS(reg_value, BMI423_AXIS_MAP_AXIS_MAP_INVERT_Y);
            config->invert_z = BMI423_GET_BITS(reg_value, BMI423_AXIS_MAP_AXIS_MAP_INVERT_Z);
        }
    }

    return result;
}

/*!
 * @brief This API is to set describes axis map settings
 */
int8_t bmi423_reg_set_axis_map(const struct bmi423_axis_map *config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {

        /* Perform read-modify-write operation */
        result = bmi423_get_dma_regs(BMI423_REG_AXIS_MAP_AXIS_MAP, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_AXIS_MAP_AXIS_MAP_AXIS_EX, config->axis_ex);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_AXIS_MAP_AXIS_MAP_INVERT_X, config->invert_x);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_AXIS_MAP_AXIS_MAP_INVERT_Y, config->invert_y);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_AXIS_MAP_AXIS_MAP_INVERT_Z, config->invert_z);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_dma_regs(BMI423_REG_AXIS_MAP_AXIS_MAP, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}
