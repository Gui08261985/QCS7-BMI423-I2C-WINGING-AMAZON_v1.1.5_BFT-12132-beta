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
* @file       bmi423_sig_group.c
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
*
*/

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#include "bmi423_defs.h"
#include "bmi423_sig_group.h"

/******************************************************************************/
/*********************** User function definitions ****************************/
/******************************************************************************/

/*!
 * @brief This API is to get sensor errors
 */
int8_t bmi423_get_error(struct bmi423_error *error, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == error)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ERR_REG, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            error->fatal_error = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_ERR_REG_FATAL_ERR);
            error->accel_config_error = BMI423_GET_BITS(data[0], BMI423_USR_ERR_REG_ACC_CONF_ERR);
            error->rate_config_error = BMI423_GET_BITS(data[0], BMI423_USR_ERR_REG_GYR_CONF_ERR);
        }
    }

    return result;
}

/*!
 * @brief This API is to get interrupt output mode
 */
int8_t bmi423_get_interrupt_mode(struct bmi423_interrupt_mode *interrupt_mode, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == interrupt_mode)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_INT_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            interrupt_mode->interrupt_mode_1 = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_INT_CONF_INT1_MODE);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            interrupt_mode->interrupt_mode_2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_CONF_INT2_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt output mode
 */
int8_t bmi423_set_interrupt_mode(const struct bmi423_interrupt_mode *interrupt_mode, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == interrupt_mode)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_INT_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data, BMI423_USR_INT_CONF_INT1_MODE, interrupt_mode->interrupt_mode_1);
            data = BMI423_SET_BITS(data, BMI423_USR_INT_CONF_INT2_MODE, interrupt_mode->interrupt_mode_2);
            result = bmi423_set_regs(BMI423_REG_USR_INT_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get interrupt output level
 */
int8_t bmi423_get_interrupt_level(struct bmi423_interrupt_level *interrupt_level, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == interrupt_level)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            interrupt_level->interrupt_level_1 = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_IO_INT_CTRL_INT1_LVL);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            interrupt_level->interrupt_level_2 = BMI423_GET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT2_LVL);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt output level
 */
int8_t bmi423_set_interrupt_level(const struct bmi423_interrupt_level *interrupt_level, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == interrupt_level)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data, BMI423_USR_IO_INT_CTRL_INT1_LVL, interrupt_level->interrupt_level_1);
            data = BMI423_SET_BITS(data, BMI423_USR_IO_INT_CTRL_INT2_LVL, interrupt_level->interrupt_level_2);
            result = bmi423_set_regs(BMI423_REG_USR_IO_INT_CTRL, (const uint8_t *)&data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get interrupt output drive
 */
int8_t bmi423_get_interrupt_out_drive(struct bmi423_interrupt_out_drive *interrupt_out_drive, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == interrupt_out_drive)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            interrupt_out_drive->interrupt_out_drive_1 = BMI423_GET_BITS(data[0], BMI423_USR_IO_INT_CTRL_INT1_OD);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            interrupt_out_drive->interrupt_out_drive_2 = BMI423_GET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT2_OD);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt output drive
 */
int8_t bmi423_set_interrupt_out_drive(const struct bmi423_interrupt_out_drive *interrupt_out_drive,
                                      struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == interrupt_out_drive)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data, BMI423_USR_IO_INT_CTRL_INT1_OD, interrupt_out_drive->interrupt_out_drive_1);
            data = BMI423_SET_BITS(data, BMI423_USR_IO_INT_CTRL_INT2_OD, interrupt_out_drive->interrupt_out_drive_2);
            result = bmi423_set_regs(BMI423_REG_USR_IO_INT_CTRL, (const uint8_t *)&data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get interrupt output enable
 */
int8_t bmi423_get_interrupt_out_en(struct bmi423_interrupt_out_en *interrupt_out_en, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == interrupt_out_en)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            interrupt_out_en->interrupt_output_en_1 = BMI423_GET_BITS(data[0], BMI423_USR_IO_INT_CTRL_INT1_OUTPUT_EN);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            interrupt_out_en->interrupt_output_en_2 = BMI423_GET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT2_OUTPUT_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt output enable
 */
int8_t bmi423_set_interrupt_out_en(const struct bmi423_interrupt_out_en *interrupt_out_en, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == interrupt_out_en)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data =
                BMI423_SET_BITS(data, BMI423_USR_IO_INT_CTRL_INT1_OUTPUT_EN, interrupt_out_en->interrupt_output_en_1);
            data =
                BMI423_SET_BITS(data, BMI423_USR_IO_INT_CTRL_INT2_OUTPUT_EN, interrupt_out_en->interrupt_output_en_2);
            result = bmi423_set_regs(BMI423_REG_USR_IO_INT_CTRL, (const uint8_t *)&data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get interrupt configuration
 */
int8_t bmi423_get_interrupt_config(struct bmi423_interrupt_config_types *config,
                                   uint8_t idr_count,
                                   struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[4] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    uint8_t iterator;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        for (iterator = 0; iterator < idr_count; iterator++)
        {
            result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)data, sizeof(data), dev);
            if (BMI423_OK != result)
            {
                break;
            }

            if (config[iterator].identifier == BMI423_INTERRUPT_CONFIG_1)
            {
                /* Parse needed details from received serial data */
                reg_value = ((uint16_t)data[3] << 8) | ((uint16_t)data[2]);
                config[iterator].interrupt_config.interrupt_mode = BMI423_GET_BITS_POS_0(reg_value,
                                                                                         BMI423_USR_INT_CONF_INT1_MODE);

                reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
                config[iterator].interrupt_config.interrupt_en_out = BMI423_GET_BITS(reg_value,
                                                                                     BMI423_USR_IO_INT_CTRL_INT1_OUTPUT_EN);
                config[iterator].interrupt_config.interrupt_out_drive = BMI423_GET_BITS(reg_value,
                                                                                        BMI423_USR_IO_INT_CTRL_INT1_OD);
                config[iterator].interrupt_config.interrupt_level = BMI423_GET_BITS_POS_0(reg_value,
                                                                                          BMI423_USR_IO_INT_CTRL_INT1_LVL);

            }
            else if (config[iterator].identifier == BMI423_INTERRUPT_CONFIG_2)
            {
                /* Parse needed details from received serial data */
                reg_value = ((uint16_t)data[3] << 8) | ((uint16_t)data[2]);
                config[iterator].interrupt_config.interrupt_mode = BMI423_GET_BITS(reg_value,
                                                                                   BMI423_USR_INT_CONF_INT2_MODE);

                reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
                config[iterator].interrupt_config.interrupt_en_out = BMI423_GET_BITS(reg_value,
                                                                                     BMI423_USR_IO_INT_CTRL_INT2_OUTPUT_EN);
                config[iterator].interrupt_config.interrupt_level = BMI423_GET_BITS(reg_value,
                                                                                    BMI423_USR_IO_INT_CTRL_INT2_LVL);
                config[iterator].interrupt_config.interrupt_out_drive = BMI423_GET_BITS(reg_value,
                                                                                        BMI423_USR_IO_INT_CTRL_INT2_OD);

            }
            else
            {
                result = BMI423_E_INVALID_INTERRUPT;
            }

            if (BMI423_OK != result)
            {
                break;
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt configuration
 */
int8_t bmi423_set_interrupt_config(const struct bmi423_interrupt_config_types *config,
                                   uint8_t idr_count,
                                   struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[4] = { 0 };

    /* Temporary variable to store the signal value to be set */
    uint16_t reg_value = 0;

    uint8_t iterator;

    if (NULL == config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        for (iterator = 0; iterator < idr_count; iterator++)
        {
            result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)data, sizeof(data), dev);
            if (BMI423_OK != result)
            {
                break;
            }

            if (config[iterator].identifier == BMI423_INTERRUPT_CONFIG_1)
            {
                /* Bring up the register value to be set, as per the input details */
                reg_value = ((uint16_t)data[3] << 8) | ((uint16_t)data[2]);
                reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                                  BMI423_USR_INT_CONF_INT1_MODE,
                                                  config[iterator].interrupt_config.interrupt_mode);
                data[3] = (uint8_t)(reg_value >> 8);
                data[2] = (uint8_t)reg_value;

                reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
                reg_value = BMI423_SET_BITS(reg_value,
                                            BMI423_USR_IO_INT_CTRL_INT1_OUTPUT_EN,
                                            config[iterator].interrupt_config.interrupt_en_out);
                reg_value = BMI423_SET_BITS(reg_value,
                                            BMI423_USR_IO_INT_CTRL_INT1_OD,
                                            config[iterator].interrupt_config.interrupt_out_drive);
                reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                                  BMI423_USR_IO_INT_CTRL_INT1_LVL,
                                                  config[iterator].interrupt_config.interrupt_level);
                data[1] = (uint8_t)(reg_value >> 8);
                data[0] = (uint8_t)reg_value;

                result = bmi423_set_regs(BMI423_REG_USR_IO_INT_CTRL, (const uint8_t *)data, sizeof(data), dev);
            }
            else if (config[iterator].identifier == BMI423_INTERRUPT_CONFIG_2)
            {
                /* Bring up the register value to be set, as per the input details */
                reg_value = ((uint16_t)data[3] << 8) | ((uint16_t)data[2]);
                reg_value = BMI423_SET_BITS(reg_value,
                                            BMI423_USR_INT_CONF_INT2_MODE,
                                            config[iterator].interrupt_config.interrupt_mode);
                data[3] = (uint8_t)(reg_value >> 8);
                data[2] = (uint8_t)reg_value;

                reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
                reg_value = BMI423_SET_BITS(reg_value,
                                            BMI423_USR_IO_INT_CTRL_INT2_OUTPUT_EN,
                                            config[iterator].interrupt_config.interrupt_en_out);
                reg_value = BMI423_SET_BITS(reg_value,
                                            BMI423_USR_IO_INT_CTRL_INT2_LVL,
                                            config[iterator].interrupt_config.interrupt_level);
                reg_value = BMI423_SET_BITS(reg_value,
                                            BMI423_USR_IO_INT_CTRL_INT2_OD,
                                            config[iterator].interrupt_config.interrupt_out_drive);
                data[1] = (uint8_t)(reg_value >> 8);
                data[0] = (uint8_t)reg_value;

                result = bmi423_set_regs(BMI423_REG_USR_IO_INT_CTRL, (const uint8_t *)data, sizeof(data), dev);
            }
            else
            {
                result = BMI423_E_INVALID_INTERRUPT;
            }

            if (BMI423_OK != result)
            {
                break;
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer filter configuration
 */
int8_t bmi423_get_accel_filter_config(struct bmi423_accel_filter_config *accel_filter_config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_filter_config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_filter_config->accel_filter_order = BMI423_GET_BITS_POS_0(data[0],
                                                                            BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE);
            accel_filter_config->accel_saturation_ctrl =
                BMI423_GET_BITS(data[0], BMI423_USR_FILTER_CONF_ACC_SAT_FLAG_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer filter configuration
 */
int8_t bmi423_set_accel_filter_config(const struct bmi423_accel_filter_config *accel_filter_config,
                                      struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == accel_filter_config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data,
                                         BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE,
                                         accel_filter_config->accel_filter_order);
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_FILTER_CONF_ACC_SAT_FLAG_EN,
                                   accel_filter_config->accel_saturation_ctrl);
            result = bmi423_set_regs(BMI423_REG_USR_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get user accelerometer configuration (non-legacy mode)
 */
int8_t bmi423_get_accel_config_user(struct bmi423_accel_config_user *accel_config_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_config_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_config_user->accel_output_data_rate_user =
                BMI423_GET_BITS_POS_0(data[2], BMI423_USR_ACC_CONF_ACC_ODR);
            accel_config_user->accel_range_user = BMI423_GET_BITS(data[2], BMI423_USR_ACC_CONF_ACC_RANGE);
            reg_value = (uint16_t)(((uint8_t)data[3] << 8) | ((uint8_t)data[2]));
            accel_config_user->accel_bandwidth_user = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_BW);
            accel_config_user->accel_sample_average_number_user = BMI423_GET_BITS(reg_value,
                                                                                  BMI423_USR_ACC_CONF_ACC_AVG_NUM);
            accel_config_user->accel_mode_user = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_MODE);
            accel_config_user->accel_filter_order = BMI423_GET_BITS_POS_0(data[0],
                                                                          BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE);
            accel_config_user->acc_sat_flag_en = BMI423_GET_BITS(data[0], BMI423_USR_FILTER_CONF_ACC_SAT_FLAG_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set user accelerometer configuration (non-legacy mode)
 */
int8_t bmi423_set_accel_config_user(const struct bmi423_accel_config_user *accel_config_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == accel_config_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data,
                                         BMI423_USR_ACC_CONF_ACC_ODR,
                                         accel_config_user->accel_output_data_rate_user);
            data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_RANGE, accel_config_user->accel_range_user);
            data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_BW, accel_config_user->accel_bandwidth_user);
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_ACC_CONF_ACC_AVG_NUM,
                                   accel_config_user->accel_sample_average_number_user);
            data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_MODE, accel_config_user->accel_mode_user);
            result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);
            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data,
                                             BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE,
                                             accel_config_user->accel_filter_order);
                data =
                    BMI423_SET_BITS(data, BMI423_USR_FILTER_CONF_ACC_SAT_FLAG_EN, accel_config_user->acc_sat_flag_en);
                result = bmi423_set_regs(BMI423_REG_USR_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get user accelerometer configuration (legacy mode)
 */
int8_t bmi423_get_accel_config_legacy_user(struct bmi423_accel_config_legacy_user *accel_config_legacy_user,
                                           struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_config_legacy_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_config_legacy_user->accel_output_data_rate_user = BMI423_GET_BITS_POS_0(data[2],
                                                                                          BMI423_USR_ACC_CONF_ACC_ODR);
            accel_config_legacy_user->accel_range_legacy_user = BMI423_GET_BITS(data[2], BMI423_USR_ACC_CONF_ACC_RANGE);
            reg_value = (uint16_t)(((uint8_t)data[3] << 8) | ((uint8_t)data[2]));
            accel_config_legacy_user->accel_bandwidth_user = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_BW);
            accel_config_legacy_user->accel_sample_average_number_user = BMI423_GET_BITS(reg_value,
                                                                                         BMI423_USR_ACC_CONF_ACC_AVG_NUM);
            accel_config_legacy_user->accel_mode_user = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_MODE);
            accel_config_legacy_user->accel_filter_order = BMI423_GET_BITS_POS_0(data[0],
                                                                                 BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set user accelerometer configuration (legacy mode)
 */
int8_t bmi423_set_accel_config_legacy_user(const struct bmi423_accel_config_legacy_user *accel_config_legacy_user,
                                           struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == accel_config_legacy_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data,
                                         BMI423_USR_ACC_CONF_ACC_ODR,
                                         accel_config_legacy_user->accel_output_data_rate_user);
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_ACC_CONF_ACC_RANGE,
                                   accel_config_legacy_user->accel_range_legacy_user);
            data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_BW, accel_config_legacy_user->accel_bandwidth_user);
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_ACC_CONF_ACC_AVG_NUM,
                                   accel_config_legacy_user->accel_sample_average_number_user);
            data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_MODE, accel_config_legacy_user->accel_mode_user);
            result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data,
                                             BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE,
                                             accel_config_legacy_user->accel_filter_order);

                result = bmi423_set_regs(BMI423_REG_USR_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get alternate accelerometer configuration (non-legacy)
 */
int8_t bmi423_get_accel_config_alternate(struct bmi423_accel_config_alternate *accel_config_alternate,
                                         struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_config_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_config_alternate->accel_output_data_rate_alternate = BMI423_GET_BITS_POS_0(data[0],
                                                                                             BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR);
            accel_config_alternate->accel_range_alternate = BMI423_GET_BITS(data[0],
                                                                            BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            accel_config_alternate->accel_bandwidth_alternate = BMI423_GET_BITS(reg_value,
                                                                                BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW);
            accel_config_alternate->accel_sample_average_number_alternate = BMI423_GET_BITS(reg_value,
                                                                                            BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM);
            accel_config_alternate->accel_mode_alternate = BMI423_GET_BITS(reg_value,
                                                                           BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set alternate accelerometer configuration (non-legacy)
 */
int8_t bmi423_set_accel_config_alternate(const struct bmi423_accel_config_alternate *accel_config_alternate,
                                         struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the signal value to be set */
    uint16_t reg_value = 0;

    if (NULL == accel_config_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        data[0] = data[0] |
                  (uint8_t)(BMI423_SET_BITS_POS_0(data[0], BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR,
                                                  accel_config_alternate->accel_output_data_rate_alternate));
        data[0] = data[0] |
                  (uint8_t)(BMI423_SET_BITS(data[0], BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE,
                                            accel_config_alternate->accel_range_alternate));
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW,
                                    accel_config_alternate->accel_bandwidth_alternate);
        data[0] = data[0] | (uint8_t)reg_value;
        data[1] = data[1] | (uint8_t)(reg_value >> 8);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM,
                                    accel_config_alternate->accel_sample_average_number_alternate);
        data[1] = data[1] | (uint8_t)(reg_value >> 8);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE,
                                    accel_config_alternate->accel_mode_alternate);
        data[1] = data[1] | (uint8_t)(reg_value >> 8);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get alternate accelerometer configuration
 */
int8_t bmi423_get_accel_config_legacy_alternate(
    struct bmi423_accel_config_legacy_alternate *accel_config_legacy_alternate,
    struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_config_legacy_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_config_legacy_alternate->accel_output_data_rate_alternate = BMI423_GET_BITS_POS_0(data[0],
                                                                                                    BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR);
            accel_config_legacy_alternate->accel_range_alternate = BMI423_GET_BITS(data[0],
                                                                                   BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            accel_config_legacy_alternate->accel_bandwidth_alternate = BMI423_GET_BITS(reg_value,
                                                                                       BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW);
            accel_config_legacy_alternate->accel_sample_average_number_alternate = BMI423_GET_BITS(reg_value,
                                                                                                   BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM);
            accel_config_legacy_alternate->accel_mode_alternate = BMI423_GET_BITS(reg_value,
                                                                                  BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set alternate accelerometer configuration
 */
int8_t bmi423_set_accel_config_legacy_alternate(
    const struct bmi423_accel_config_legacy_alternate *accel_config_legacy_alternate,
    struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the signal value to be set */
    uint16_t reg_value = 0;

    if (NULL == accel_config_legacy_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        data[0] = data[0] |
                  (uint8_t)(BMI423_SET_BITS_POS_0(data[0], BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR,
                                                  accel_config_legacy_alternate->accel_output_data_rate_alternate));
        data[0] = data[0] |
                  (uint8_t)(BMI423_SET_BITS(data[0], BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE,
                                            accel_config_legacy_alternate->accel_range_alternate));
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW,
                                    accel_config_legacy_alternate->accel_bandwidth_alternate);
        data[0] = data[0] | (uint8_t)reg_value;
        data[1] = data[1] | (uint8_t)(reg_value >> 8);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM,
                                    accel_config_legacy_alternate->accel_sample_average_number_alternate);
        data[1] = data[1] | (uint8_t)(reg_value >> 8);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE,
                                    accel_config_legacy_alternate->accel_mode_alternate);
        data[1] = data[1] | (uint8_t)(reg_value >> 8);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get output data rate of the accelerometer
 */
int8_t bmi423_get_accel_output_data_rate(struct bmi423_accel_output_data_rate *accel_output_data_rate,
                                         struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[10] = { 0 };

    if (NULL == accel_output_data_rate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_output_data_rate->accel_output_data_rate_user = BMI423_GET_BITS_POS_0(data[0],
                                                                                        BMI423_USR_ACC_CONF_ACC_ODR);
            accel_output_data_rate->accel_output_data_rate_alternate = BMI423_GET_BITS_POS_0(data[8],
                                                                                             BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR);
        }
    }

    return result;
}

/*!
 * @brief This API is to set output data rate of the accelerometer
 */
int8_t bmi423_set_accel_output_data_rate(const struct bmi423_accel_output_data_rate *accel_output_data_rate,
                                         struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == accel_output_data_rate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data,
                                         BMI423_USR_ACC_CONF_ACC_ODR,
                                         accel_output_data_rate->accel_output_data_rate_user);
            result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data,
                                             BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR,
                                             accel_output_data_rate->accel_output_data_rate_alternate);
                result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get range of the accelerometer (non-legacy mode)
 */
int8_t bmi423_get_accel_range(struct bmi423_accel_range *accel_range, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[10] = { 0 };

    if (NULL == accel_range)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_range->accel_range_user = BMI423_GET_BITS(data[0], BMI423_USR_ACC_CONF_ACC_RANGE);
            accel_range->accel_range_alternate = BMI423_GET_BITS(data[8], BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set range of the accelerometer (non-legacy mode)
 */
int8_t bmi423_set_accel_range(const struct bmi423_accel_range *accel_range, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == accel_range)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_RANGE, accel_range->accel_range_user);
            result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS(data, BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE, accel_range->accel_range_alternate);
                result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get range of the accelerometer (legacy mode)
 */
int8_t bmi423_get_accel_range_legacy(struct bmi423_accel_range_legacy *accel_range_legacy, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[10] = { 0 };

    if (NULL == accel_range_legacy)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_range_legacy->accel_range_legacy_user = BMI423_GET_BITS(data[0], BMI423_USR_ACC_CONF_ACC_RANGE);
            accel_range_legacy->accel_range_legacy_alternate = BMI423_GET_BITS(data[8],
                                                                               BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set range of the accelerometer (legacy mode)
 */
int8_t bmi423_set_accel_range_legacy(const struct bmi423_accel_range_legacy *accel_range_legacy, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == accel_range_legacy)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_RANGE, accel_range_legacy->accel_range_legacy_user);
            result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS(data,
                                       BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE,
                                       accel_range_legacy->accel_range_legacy_alternate);
                result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get bandwidth of the accelerometer
 */
int8_t bmi423_get_accel_bandwidth(struct bmi423_accel_bandwidth *accel_bandwidth, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[10] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_bandwidth)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            accel_bandwidth->accel_bandwidth_user = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_BW);
            reg_value = (uint16_t)(((uint8_t)data[9] << 8) | ((uint8_t)data[8]));
            accel_bandwidth->accel_bandwidth_alternate = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW);
        }
    }

    return result;
}

/*!
 * @brief This API is to set bandwidth of the accelerometer
 */
int8_t bmi423_set_accel_bandwidth(const struct bmi423_accel_bandwidth *accel_bandwidth, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == accel_bandwidth)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_BW, accel_bandwidth->accel_bandwidth_user);
            result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS(data,
                                       BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW,
                                       accel_bandwidth->accel_bandwidth_alternate);
                result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get number of samples to be averaged of the accelerometer
 */
int8_t bmi423_get_accel_sample_average_number(struct bmi423_accel_sample_average_number *accel_sample_average_number,
                                              struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[10] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_sample_average_number)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            accel_sample_average_number->accel_sample_average_number_user = BMI423_GET_BITS(reg_value,
                                                                                            BMI423_USR_ACC_CONF_ACC_AVG_NUM);
            reg_value = (uint16_t)(((uint8_t)data[9] << 8) | ((uint8_t)data[8]));
            accel_sample_average_number->accel_sample_average_number_alternate = BMI423_GET_BITS(reg_value,
                                                                                                 BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM);
        }
    }

    return result;
}

/*!
 * @brief This API is to set number of samples to be averaged of the accelerometer
 */
int8_t bmi423_set_accel_sample_average_number(
    const struct bmi423_accel_sample_average_number *accel_sample_average_number,
    struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == accel_sample_average_number)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_ACC_CONF_ACC_AVG_NUM,
                                   accel_sample_average_number->accel_sample_average_number_user);
            result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS(data,
                                       BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM,
                                       accel_sample_average_number->accel_sample_average_number_alternate);
                result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get mode of the accelerometer
 */
int8_t bmi423_get_accel_mode(struct bmi423_accel_mode *accel_mode, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[10] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_mode)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            accel_mode->accel_mode_user = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_MODE);
            reg_value = (uint16_t)(((uint8_t)data[9] << 8) | ((uint8_t)data[8]));
            accel_mode->accel_mode_alternate = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set mode of the accelerometer
 */
int8_t bmi423_set_accel_mode(const struct bmi423_accel_mode *accel_mode, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == accel_mode)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_MODE, accel_mode->accel_mode_user);
            result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS(data, BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE, accel_mode->accel_mode_alternate);
                result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer configuration (non-legacy mode)
 */
int8_t bmi423_get_accel_config(struct bmi423_accel_config_types *config, uint8_t idr_count, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    uint8_t iterator;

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
        for (iterator = 0; iterator < idr_count; iterator++)
        {
            if (config[iterator].identifier == BMI423_ACCEL_CONFIG_1)
            {
                result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
            }
            else if (config[iterator].identifier == BMI423_ACCEL_CONFIG_2)
            {
                result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
            }
            else
            {
                result = BMI423_E_INVALID_INTERRUPT;
            }

            if (BMI423_OK != result)
            {
                break;
            }

            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config[iterator].accel_config.output_data_rate = BMI423_GET_BITS_POS_0(reg_value,
                                                                                   BMI423_USR_ACC_CONF_ACC_ODR);
            config[iterator].accel_config.range = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_RANGE);
            config[iterator].accel_config.bandwidth = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_BW);
            config[iterator].accel_config.sample_average_number = BMI423_GET_BITS(reg_value,
                                                                                  BMI423_USR_ACC_CONF_ACC_AVG_NUM);
            config[iterator].accel_config.mode = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer configuration (non-legacy mode)
 */
int8_t bmi423_set_accel_config(const struct bmi423_accel_config_types *config, uint8_t idr_count,
                               struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    uint8_t iterator;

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
        for (iterator = 0; iterator < idr_count; iterator++)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_USR_ACC_CONF_ACC_ODR,
                                              config[iterator].accel_config.output_data_rate);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_RANGE, config[iterator].accel_config.range);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_BW, config[iterator].accel_config.bandwidth);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_ACC_CONF_ACC_AVG_NUM,
                                        config[iterator].accel_config.sample_average_number);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_MODE, config[iterator].accel_config.mode);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;

            if (config[iterator].identifier == BMI423_ACCEL_CONFIG_1)
            {
                result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)data, sizeof(data), dev);
            }
            else if (config[iterator].identifier == BMI423_ACCEL_CONFIG_2)
            {
                result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)data, sizeof(data), dev);
            }
            else
            {
                result = BMI423_E_INVALID_INTERRUPT;
            }

            if (BMI423_OK != result)
            {
                break;
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer configuration (legacy mode)
 */
int8_t bmi423_get_accel_config_legacy(struct bmi423_accel_config_legacy_types *config,
                                      uint8_t idr_count,
                                      struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    uint8_t iterator;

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
        for (iterator = 0; iterator < idr_count; iterator++)
        {
            if (config[iterator].identifier == BMI423_ACCEL_CONFIG_LEGACY_1)
            {
                result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
            }
            else if (config[iterator].identifier == BMI423_ACCEL_CONFIG_LEGACY_2)
            {
                result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
            }
            else
            {
                result = BMI423_E_INVALID_INTERRUPT;
            }

            if (BMI423_OK != result)
            {
                break;
            }

            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config[iterator].accel_config_legacy.output_data_rate = BMI423_GET_BITS_POS_0(reg_value,
                                                                                          BMI423_USR_ACC_CONF_ACC_ODR);
            config[iterator].accel_config_legacy.range = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_RANGE);
            config[iterator].accel_config_legacy.bandwidth = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_BW);
            config[iterator].accel_config_legacy.sample_average_number = BMI423_GET_BITS(reg_value,
                                                                                         BMI423_USR_ACC_CONF_ACC_AVG_NUM);
            config[iterator].accel_config_legacy.mode = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer configuration (legacy mode)
 */
int8_t bmi423_set_accel_config_legacy(const struct bmi423_accel_config_legacy_types *config,
                                      uint8_t idr_count,
                                      struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    uint8_t iterator;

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
        for (iterator = 0; iterator < idr_count; iterator++)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_USR_ACC_CONF_ACC_ODR,
                                              config[iterator].accel_config_legacy.output_data_rate);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_ACC_CONF_ACC_RANGE,
                                        config[iterator].accel_config_legacy.range);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_ACC_CONF_ACC_BW,
                                        config[iterator].accel_config_legacy.bandwidth);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_ACC_CONF_ACC_AVG_NUM,
                                        config[iterator].accel_config_legacy.sample_average_number);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_ACC_CONF_ACC_MODE,
                                        config[iterator].accel_config_legacy.mode);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;

            if (config[iterator].identifier == BMI423_ACCEL_CONFIG_LEGACY_1)
            {
                result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)data, sizeof(data), dev);
            }
            else if (config[iterator].identifier == BMI423_ACCEL_CONFIG_LEGACY_2)
            {
                result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)data, sizeof(data), dev);
            }
            else
            {
                result = BMI423_E_INVALID_INTERRUPT;
            }

            if (BMI423_OK != result)
            {
                break;
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration in x-, y-, and z-Axis
 */
int8_t bmi423_get_accel_data(struct bmi423_accel_data *accel_data, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[12] = { 0 };

    if (NULL == accel_data)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_data->accel_data_x =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
            accel_data->accel_data_y =
                (((int32_t)data[7] << 24) | ((int32_t)data[6] << 16) | ((int32_t)data[5] << 8) | ((int32_t)data[4]));
            accel_data->accel_data_z =
                (((int32_t)data[11] << 24) | ((int32_t)data[10] << 16) | ((int32_t)data[9] << 8) | ((int32_t)data[8]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration in x-, y-, and z-Axis with saturation flag
 */
int8_t bmi423_get_accel_data_sat_flag_en(struct bmi423_accel_data_sat_flag *accel_data_sat_flag, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[12] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value[3] = { 0 };

    if (NULL == accel_data_sat_flag)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Hold the X-Axis 32-bit Acceleration Data */
            reg_value[0] =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            /* Hold the Y-Axis 32-bit Acceleration Data */
            reg_value[1] =
                (((uint32_t)data[7] << 24) | ((uint32_t)data[6] << 16) | ((uint32_t)data[5] << 8) |
                 ((uint32_t)data[4]));

            /* Hold the Z-Axis 32-bit Acceleration Data */
            reg_value[2] =
                (((uint32_t)data[11] << 24) | ((uint32_t)data[10] << 16) | ((uint32_t)data[9] << 8) |
                 ((uint32_t)data[8]));

            /* Extract acceleration data from register value */
            accel_data_sat_flag->accel_data_x = (int32_t)(reg_value[0] & BMI423_ACC_SAT_FLAG_ACC_DATA_MSK);
            accel_data_sat_flag->accel_data_y = (int32_t)(reg_value[1] & BMI423_ACC_SAT_FLAG_ACC_DATA_MSK);
            accel_data_sat_flag->accel_data_z = (int32_t)(reg_value[2] & BMI423_ACC_SAT_FLAG_ACC_DATA_MSK);

            /* Extract saturation flags data from register value */
            accel_data_sat_flag->acc_sat_flag_x = (uint8_t)(reg_value[0] & BMI423_ACC_SAT_FLAG_SAT_FLAG_MSK);
            accel_data_sat_flag->acc_sat_flag_y = (uint8_t)(reg_value[1] & BMI423_ACC_SAT_FLAG_SAT_FLAG_MSK);
            accel_data_sat_flag->acc_sat_flag_z = (uint8_t)(reg_value[2] & BMI423_ACC_SAT_FLAG_SAT_FLAG_MSK);

        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration in x-, y-, and z-Axis, compact 24 bit
 */
int8_t bmi423_get_accel_data_compact(struct bmi423_accel_data_compact *accel_data_compact, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[12] = { 0 };

    if (NULL == accel_data_compact)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_data_compact->accel_data_compact_x =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
            accel_data_compact->accel_data_compact_y =
                (((int32_t)data[7] << 24) | ((int32_t)data[6] << 16) | ((int32_t)data[5] << 8) | ((int32_t)data[4]));
            accel_data_compact->accel_data_compact_z =
                (((int32_t)data[11] << 24) | ((int32_t)data[10] << 16) | ((int32_t)data[9] << 8) | ((int32_t)data[8]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get legacy acceleration in x-, y-, and z-Axis
 */
int8_t bmi423_get_accel_data_legacy(struct bmi423_accel_data_legacy *accel_data_legacy, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[6] = { 0 };

    if (NULL == accel_data_legacy)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_ACC_DATA_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_data_legacy->accel_data_legacy_x = ((int16_t)data[1] << 8) | ((int16_t)data[0]);
            accel_data_legacy->accel_data_legacy_y = ((int16_t)data[3] << 8) | ((int16_t)data[2]);
            accel_data_legacy->accel_data_legacy_z = ((int16_t)data[5] << 8) | ((int16_t)data[4]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset parameter for ±32 g range
 */
int8_t bmi423_get_accel_offset_32g(struct bmi423_accel_offset_32g *accel_offset_32g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[6] = { 0 };

    if (NULL == accel_offset_32g)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_offset_32g->accel_offset_x_32g = data[0];
            accel_offset_32g->accel_offset_y_32g = data[2];
            accel_offset_32g->accel_offset_z_32g = data[4];
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset parameter for ±32 g range
 */
int8_t bmi423_set_accel_offset_32g(const struct bmi423_accel_offset_32g *accel_offset_32g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    if (NULL == accel_offset_32g)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_X, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data,
                                         BMI423_USR_ACC_OFFS_32G_X_ACC_OFFS_32G_X,
                                         accel_offset_32g->accel_offset_x_32g);
            result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_32G_X, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_Y, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data,
                                             BMI423_USR_ACC_OFFS_32G_Y_ACC_OFFS_32G_Y,
                                             accel_offset_32g->accel_offset_y_32g);
                result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_32G_Y, (const uint8_t *)&data, sizeof(data), dev);
            }
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_Z, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data,
                                             BMI423_USR_ACC_OFFS_32G_Z_ACC_OFFS_32G_Z,
                                             accel_offset_32g->accel_offset_z_32g);
                result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_32G_Z, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset parameter for ±8 g range
 */
int8_t bmi423_get_accel_offset_8g(struct bmi423_accel_offset_8g *accel_offset_8g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[6] = { 0 };

    if (NULL == accel_offset_8g)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_offset_8g->accel_offset_x_8g = data[0];
            accel_offset_8g->accel_offset_y_8g = data[2];
            accel_offset_8g->accel_offset_z_8g = data[4];
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset parameter for ±8 g range
 */
int8_t bmi423_set_accel_offset_8g(const struct bmi423_accel_offset_8g *accel_offset_8g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    if (NULL == accel_offset_8g)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_X, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data,
                                         BMI423_USR_ACC_OFFS_8G_X_ACC_OFFS_8G_X,
                                         accel_offset_8g->accel_offset_x_8g);
            result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_8G_X, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_Y, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data,
                                             BMI423_USR_ACC_OFFS_8G_Y_ACC_OFFS_8G_Y,
                                             accel_offset_8g->accel_offset_y_8g);
                result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_8G_Y, (const uint8_t *)&data, sizeof(data), dev);
            }
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_Z, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data,
                                             BMI423_USR_ACC_OFFS_8G_Z_ACC_OFFS_8G_Z,
                                             accel_offset_8g->accel_offset_z_8g);
                result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_8G_Z, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get temperature independent gain correction for accelerometer
 */
int8_t bmi423_get_accel_gain_correction_s0(struct bmi423_accel_gain_correction_s0 *accel_gain_correction_s0,
                                           struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[6] = { 0 };

    if (NULL == accel_gain_correction_s0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            accel_gain_correction_s0->accel_gain_correction_s0_x = data[0];
            accel_gain_correction_s0->accel_gain_correction_s0_y = data[2];
            accel_gain_correction_s0->accel_gain_correction_s0_z = data[4];
        }
    }

    return result;
}

/*!
 * @brief This API is to set temperature independent gain correction for accelerometer
 */
int8_t bmi423_set_accel_gain_correction_s0(const struct bmi423_accel_gain_correction_s0 *accel_gain_correction_s0,
                                           struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    if (NULL == accel_gain_correction_s0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_X, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data,
                                         BMI423_USR_ACC_GAIN_X_ACC_GAIN_X,
                                         accel_gain_correction_s0->accel_gain_correction_s0_x);
            result = bmi423_set_regs(BMI423_REG_USR_ACC_GAIN_X, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_Y, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data,
                                             BMI423_USR_ACC_GAIN_Y_ACC_GAIN_Y,
                                             accel_gain_correction_s0->accel_gain_correction_s0_y);
                result = bmi423_set_regs(BMI423_REG_USR_ACC_GAIN_Y, (const uint8_t *)&data, sizeof(data), dev);
            }
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_Z, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data,
                                             BMI423_USR_ACC_GAIN_Z_ACC_GAIN_Z,
                                             accel_gain_correction_s0->accel_gain_correction_s0_z);
                result = bmi423_set_regs(BMI423_REG_USR_ACC_GAIN_Z, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate filter configuration
 */
int8_t bmi423_get_rate_filter_config(struct bmi423_rate_filter_config *rate_filter_config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_filter_config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            rate_filter_config->rate_filter_order = BMI423_GET_BITS(reg_value, BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE);
            rate_filter_config->rate_saturation_ctrl =
                BMI423_GET_BITS(reg_value, BMI423_USR_FILTER_CONF_GYR_SAT_FLAG_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set rate filter configuration
 */
int8_t bmi423_set_rate_filter_config(const struct bmi423_rate_filter_config *rate_filter_config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == rate_filter_config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data, BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE, rate_filter_config->rate_filter_order);
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_FILTER_CONF_GYR_SAT_FLAG_EN,
                                   rate_filter_config->rate_saturation_ctrl);
            result = bmi423_set_regs(BMI423_REG_USR_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get user rate configuration (non-legacy mode)
 */
int8_t bmi423_get_rate_config_user(struct bmi423_rate_config_user *rate_config_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[6] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_config_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            rate_config_user->rate_output_data_rate_user = BMI423_GET_BITS_POS_0(data[4], BMI423_USR_GYR_CONF_GYR_ODR);
            rate_config_user->rate_range_user = BMI423_GET_BITS(data[4], BMI423_USR_GYR_CONF_GYR_RANGE);
            reg_value = (uint16_t)(((uint8_t)data[5] << 8) | ((uint8_t)data[4]));
            rate_config_user->rate_bandwidth_user = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_BW);
            rate_config_user->rate_sample_average_number_user = BMI423_GET_BITS(reg_value,
                                                                                BMI423_USR_GYR_CONF_GYR_AVG_NUM);
            rate_config_user->rate_mode_user = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_MODE);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            rate_config_user->rate_filter_order = BMI423_GET_BITS(reg_value, BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE);
            rate_config_user->rate_sat_flag_en = BMI423_GET_BITS(reg_value, BMI423_USR_FILTER_CONF_GYR_SAT_FLAG_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set user rate configuration (non-legacy mode)
 */
int8_t bmi423_set_rate_config_user(const struct bmi423_rate_config_user *rate_config_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == rate_config_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data =
                BMI423_SET_BITS_POS_0(data, BMI423_USR_GYR_CONF_GYR_ODR, rate_config_user->rate_output_data_rate_user);
            data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_RANGE, rate_config_user->rate_range_user);
            data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_BW, rate_config_user->rate_bandwidth_user);
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_GYR_CONF_GYR_AVG_NUM,
                                   rate_config_user->rate_sample_average_number_user);
            data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_MODE, rate_config_user->rate_mode_user);
            result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data =
                    BMI423_SET_BITS(data, BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE, rate_config_user->rate_filter_order);
                data =
                    BMI423_SET_BITS(data, BMI423_USR_FILTER_CONF_GYR_SAT_FLAG_EN, rate_config_user->rate_sat_flag_en);
                result = bmi423_set_regs(BMI423_REG_USR_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get user rate configuration (legacy mode)
 */
int8_t bmi423_get_rate_config_legacy_user(struct bmi423_rate_config_legacy_user *rate_config_legacy_user,
                                          struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[6] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_config_legacy_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            rate_config_legacy_user->rate_output_data_rate_user = BMI423_GET_BITS_POS_0(data[4],
                                                                                        BMI423_USR_GYR_CONF_GYR_ODR);
            rate_config_legacy_user->rate_range_legacy_user = BMI423_GET_BITS(data[4], BMI423_USR_GYR_CONF_GYR_RANGE);
            reg_value = (uint16_t)(((uint8_t)data[5] << 8) | ((uint8_t)data[4]));
            rate_config_legacy_user->rate_bandwidth_user = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_BW);
            rate_config_legacy_user->rate_sample_average_number_user = BMI423_GET_BITS(reg_value,
                                                                                       BMI423_USR_GYR_CONF_GYR_AVG_NUM);
            rate_config_legacy_user->rate_mode_user = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_MODE);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            rate_config_legacy_user->rate_filter_order = BMI423_GET_BITS(reg_value,
                                                                         BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set user rate configuration (legacy mode)
 */
int8_t bmi423_set_rate_config_legacy_user(const struct bmi423_rate_config_legacy_user *rate_config_legacy_user,
                                          struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == rate_config_legacy_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data,
                                         BMI423_USR_GYR_CONF_GYR_ODR,
                                         rate_config_legacy_user->rate_output_data_rate_user);
            data =
                BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_RANGE, rate_config_legacy_user->rate_range_legacy_user);
            data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_BW, rate_config_legacy_user->rate_bandwidth_user);
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_GYR_CONF_GYR_AVG_NUM,
                                   rate_config_legacy_user->rate_sample_average_number_user);
            data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_MODE, rate_config_legacy_user->rate_mode_user);
            result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS(data,
                                       BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE,
                                       rate_config_legacy_user->rate_filter_order);
                result = bmi423_set_regs(BMI423_REG_USR_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get alternate accelerometer configuration (non-legacy mode)
 */
int8_t bmi423_get_rate_config_alternate(struct bmi423_rate_config_alternate *rate_config_alternate,
                                        struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_config_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            rate_config_alternate->rate_output_data_rate_alternate = BMI423_GET_BITS_POS_0(data[0],
                                                                                           BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR);
            rate_config_alternate->rate_range_alternate =
                BMI423_GET_BITS(data[0], BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            rate_config_alternate->rate_bandwidth_alternate = BMI423_GET_BITS(reg_value,
                                                                              BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW);
            rate_config_alternate->rate_sample_average_number_alternate = BMI423_GET_BITS(reg_value,
                                                                                          BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM);
            rate_config_alternate->rate_mode_alternate =
                BMI423_GET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set alternate accelerometer configuration (non-legacy mode)
 */
int8_t bmi423_set_rate_config_alternate(const struct bmi423_rate_config_alternate *rate_config_alternate,
                                        struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the signal value to be set */
    uint16_t reg_value = 0;

    if (NULL == rate_config_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        data[0] = data[0] |
                  (uint8_t)(BMI423_SET_BITS_POS_0(data[0], BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR,
                                                  rate_config_alternate->rate_output_data_rate_alternate));
        data[0] = data[0] |
                  (uint8_t)(BMI423_SET_BITS(data[0], BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE,
                                            rate_config_alternate->rate_range_alternate));
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW,
                                    rate_config_alternate->rate_bandwidth_alternate);
        data[0] = data[0] | (uint8_t)reg_value;
        data[1] = data[1] | (uint8_t)(reg_value >> 8);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM,
                                    rate_config_alternate->rate_sample_average_number_alternate);
        data[1] = data[1] | (uint8_t)(reg_value >> 8);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE,
                                    rate_config_alternate->rate_mode_alternate);
        data[1] = data[1] | (uint8_t)(reg_value >> 8);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get alternate accelerometer configuration (legacy mode)
 */
int8_t bmi423_get_rate_config_legacy_alternate(struct bmi423_rate_config_legacy_alternate *rate_config_legacy_alternate,
                                               struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_config_legacy_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            rate_config_legacy_alternate->rate_output_data_rate_alternate = BMI423_GET_BITS_POS_0(data[0],
                                                                                                  BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR);
            rate_config_legacy_alternate->rate_range_legacy_alternate = BMI423_GET_BITS(data[0],
                                                                                        BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            rate_config_legacy_alternate->rate_bandwidth_alternate = BMI423_GET_BITS(reg_value,
                                                                                     BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW);
            rate_config_legacy_alternate->rate_sample_average_number_alternate = BMI423_GET_BITS(reg_value,
                                                                                                 BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM);
            rate_config_legacy_alternate->rate_mode_alternate = BMI423_GET_BITS(reg_value,
                                                                                BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set alternate accelerometer configuration (legacy mode)
 */
int8_t bmi423_set_rate_config_legacy_alternate(
    const struct bmi423_rate_config_legacy_alternate *rate_config_legacy_alternate,
    struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the signal value to be set */
    uint16_t reg_value = 0;

    if (NULL == rate_config_legacy_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        data[0] = data[0] |
                  (uint8_t)(BMI423_SET_BITS_POS_0(data[0], BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR,
                                                  rate_config_legacy_alternate->rate_output_data_rate_alternate));
        data[0] = data[0] |
                  (uint8_t)(BMI423_SET_BITS(data[0], BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE,
                                            rate_config_legacy_alternate->rate_range_legacy_alternate));
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW,
                                    rate_config_legacy_alternate->rate_bandwidth_alternate);
        data[0] = data[0] | (uint8_t)reg_value;
        data[1] = data[1] | (uint8_t)(reg_value >> 8);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM,
                                    rate_config_legacy_alternate->rate_sample_average_number_alternate);
        data[1] = data[1] | (uint8_t)(reg_value >> 8);
        reg_value = BMI423_SET_BITS(reg_value,
                                    BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE,
                                    rate_config_legacy_alternate->rate_mode_alternate);
        data[1] = data[1] | (uint8_t)(reg_value >> 8);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get output data rate of the rate
 */
int8_t bmi423_get_rate_output_data_rate(struct bmi423_rate_output_data_rate *rate_output_data_rate,
                                        struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[10] = { 0 };

    if (NULL == rate_output_data_rate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            rate_output_data_rate->rate_output_data_rate_user = BMI423_GET_BITS_POS_0(data[0],
                                                                                      BMI423_USR_GYR_CONF_GYR_ODR);
            rate_output_data_rate->rate_output_data_rate_alternate = BMI423_GET_BITS_POS_0(data[8],
                                                                                           BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR);
        }
    }

    return result;
}

/*!
 * @brief This API is to set output data rate of the rate
 */
int8_t bmi423_set_rate_output_data_rate(const struct bmi423_rate_output_data_rate *rate_output_data_rate,
                                        struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == rate_output_data_rate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data,
                                         BMI423_USR_GYR_CONF_GYR_ODR,
                                         rate_output_data_rate->rate_output_data_rate_user);
            result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data,
                                             BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR,
                                             rate_output_data_rate->rate_output_data_rate_alternate);
                result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get range of the rate (non-legacy mode)
 */
int8_t bmi423_get_rate_range(struct bmi423_rate_range *rate_range, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[10] = { 0 };

    if (NULL == rate_range)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            rate_range->rate_range_user = BMI423_GET_BITS(data[0], BMI423_USR_GYR_CONF_GYR_RANGE);
            rate_range->rate_range_alternate = BMI423_GET_BITS(data[8], BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set range of the rate (non-legacy mode)
 */
int8_t bmi423_set_rate_range(const struct bmi423_rate_range *rate_range, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == rate_range)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_RANGE, rate_range->rate_range_user);
            result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS(data, BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE, rate_range->rate_range_alternate);
                result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get range of the rate (legacy mode)
 */
int8_t bmi423_get_rate_range_legacy(struct bmi423_rate_range_legacy *rate_range_legacy, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[10] = { 0 };

    if (NULL == rate_range_legacy)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            rate_range_legacy->rate_range_legacy_user = BMI423_GET_BITS(data[0], BMI423_USR_GYR_CONF_GYR_RANGE);
            rate_range_legacy->rate_range_legacy_alternate = BMI423_GET_BITS(data[8],
                                                                             BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set range of the rate (legacy mode)
 */
int8_t bmi423_set_rate_range_legacy(const struct bmi423_rate_range_legacy *rate_range_legacy, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == rate_range_legacy)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_RANGE, rate_range_legacy->rate_range_legacy_user);
            result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS(data,
                                       BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE,
                                       rate_range_legacy->rate_range_legacy_alternate);
                result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get bandwidth of the rate
 */
int8_t bmi423_get_rate_bandwidth(struct bmi423_rate_bandwidth *rate_bandwidth, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[10] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_bandwidth)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            rate_bandwidth->rate_bandwidth_user = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_BW);
            reg_value = (uint16_t)(((uint8_t)data[9] << 8) | ((uint8_t)data[8]));
            rate_bandwidth->rate_bandwidth_alternate = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW);
        }
    }

    return result;
}

/*!
 * @brief This API is to set bandwidth of the rate
 */
int8_t bmi423_set_rate_bandwidth(const struct bmi423_rate_bandwidth *rate_bandwidth, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == rate_bandwidth)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_BW, rate_bandwidth->rate_bandwidth_user);
            result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS(data,
                                       BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW,
                                       rate_bandwidth->rate_bandwidth_alternate);
                result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get number of samples to be averaged of the rate
 */
int8_t bmi423_get_rate_sample_average_number(struct bmi423_rate_sample_average_number *rate_sample_average_number,
                                             struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[10] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_sample_average_number)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            rate_sample_average_number->rate_sample_average_number_user = BMI423_GET_BITS(reg_value,
                                                                                          BMI423_USR_GYR_CONF_GYR_AVG_NUM);
            reg_value = (uint16_t)(((uint8_t)data[9] << 8) | ((uint8_t)data[8]));
            rate_sample_average_number->rate_sample_average_number_alternate = BMI423_GET_BITS(reg_value,
                                                                                               BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM);
        }
    }

    return result;
}

/*!
 * @brief This API is to set number of samples to be averaged of the rate
 */
int8_t bmi423_set_rate_sample_average_number(const struct bmi423_rate_sample_average_number *rate_sample_average_number,
                                             struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == rate_sample_average_number)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_GYR_CONF_GYR_AVG_NUM,
                                   rate_sample_average_number->rate_sample_average_number_user);
            result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS(data,
                                       BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM,
                                       rate_sample_average_number->rate_sample_average_number_alternate);
                result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get mode of the rate
 */
int8_t bmi423_get_rate_mode(struct bmi423_rate_mode *rate_mode, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[10] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_mode)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            rate_mode->rate_mode_user = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_MODE);
            reg_value = (uint16_t)(((uint8_t)data[9] << 8) | ((uint8_t)data[8]));
            rate_mode->rate_mode_alternate = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set mode of the rate
 */
int8_t bmi423_set_rate_mode(const struct bmi423_rate_mode *rate_mode, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == rate_mode)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_MODE, rate_mode->rate_mode_user);
            result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS(data, BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE, rate_mode->rate_mode_alternate);
                result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate configuration (non-legacy mode)
 */
int8_t bmi423_get_rate_config(struct bmi423_rate_config_types *config, uint8_t idr_count, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    uint8_t iterator;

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
        for (iterator = 0; iterator < idr_count; iterator++)
        {
            if (config[iterator].identifier == BMI423_RATE_CONFIG_1)
            {
                result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
            }
            else if (config[iterator].identifier == BMI423_RATE_CONFIG_2)
            {
                result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
            }
            else
            {
                result = BMI423_E_INVALID_INTERRUPT;
            }

            if (BMI423_OK != result)
            {
                break;
            }

            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config[iterator].rate_config.output_data_rate =
                BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_CONF_GYR_ODR);
            config[iterator].rate_config.range = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_RANGE);
            config[iterator].rate_config.bandwidth = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_BW);
            config[iterator].rate_config.sample_average_number = BMI423_GET_BITS(reg_value,
                                                                                 BMI423_USR_GYR_CONF_GYR_AVG_NUM);
            config[iterator].rate_config.mode = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set rate configuration (non-legacy mode)
 */
int8_t bmi423_set_rate_config(const struct bmi423_rate_config_types *config, uint8_t idr_count, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    uint8_t iterator;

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
        for (iterator = 0; iterator < idr_count; iterator++)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_USR_GYR_CONF_GYR_ODR,
                                              config[iterator].rate_config.output_data_rate);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_RANGE, config[iterator].rate_config.range);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_BW, config[iterator].rate_config.bandwidth);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_GYR_CONF_GYR_AVG_NUM,
                                        config[iterator].rate_config.sample_average_number);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_MODE, config[iterator].rate_config.mode);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;

            if (config[iterator].identifier == BMI423_RATE_CONFIG_1)
            {
                result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)data, sizeof(data), dev);
            }
            else if (config[iterator].identifier == BMI423_RATE_CONFIG_2)
            {
                result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)data, sizeof(data), dev);
            }
            else
            {
                result = BMI423_E_INVALID_INTERRUPT;
            }

            if (BMI423_OK != result)
            {
                break;
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate configuration (legacy mode)
 */
int8_t bmi423_get_rate_config_legacy(struct bmi423_rate_config_legacy_types *config,
                                     uint8_t idr_count,
                                     struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    uint8_t iterator;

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
        for (iterator = 0; iterator < idr_count; iterator++)
        {
            if (config[iterator].identifier == BMI423_RATE_CONFIG_LEGACY_1)
            {
                result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
            }
            else if (config[iterator].identifier == BMI423_RATE_CONFIG_LEGACY_2)
            {
                result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
            }
            else
            {
                result = BMI423_E_INVALID_INTERRUPT;
            }

            if (BMI423_OK != result)
            {
                break;
            }

            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config[iterator].rate_config_legacy.output_data_rate = BMI423_GET_BITS_POS_0(reg_value,
                                                                                         BMI423_USR_GYR_CONF_GYR_ODR);
            config[iterator].rate_config_legacy.range = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_RANGE);
            config[iterator].rate_config_legacy.bandwidth = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_BW);
            config[iterator].rate_config_legacy.sample_average_number = BMI423_GET_BITS(reg_value,
                                                                                        BMI423_USR_GYR_CONF_GYR_AVG_NUM);
            config[iterator].rate_config_legacy.mode = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set rate configuration (legacy mode)
 */
int8_t bmi423_set_rate_config_legacy(const struct bmi423_rate_config_legacy_types *config,
                                     uint8_t idr_count,
                                     struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    uint8_t iterator;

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
        for (iterator = 0; iterator < idr_count; iterator++)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_USR_GYR_CONF_GYR_ODR,
                                              config[iterator].rate_config_legacy.output_data_rate);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_GYR_CONF_GYR_RANGE,
                                        config[iterator].rate_config_legacy.range);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_GYR_CONF_GYR_BW,
                                        config[iterator].rate_config_legacy.bandwidth);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_GYR_CONF_GYR_AVG_NUM,
                                        config[iterator].rate_config_legacy.sample_average_number);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_GYR_CONF_GYR_MODE,
                                        config[iterator].rate_config_legacy.mode);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;

            if (config[iterator].identifier == BMI423_RATE_CONFIG_LEGACY_1)
            {
                result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)data, sizeof(data), dev);
            }
            else if (config[iterator].identifier == BMI423_RATE_CONFIG_LEGACY_2)
            {
                result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)data, sizeof(data), dev);
            }
            else
            {
                result = BMI423_E_INVALID_INTERRUPT;
            }

            if (BMI423_OK != result)
            {
                break;
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate data in x-, y-, and z-Axis
 */
int8_t bmi423_get_rate_data(struct bmi423_rate_data *rate_data, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[12] = { 0 };

    if (NULL == rate_data)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            rate_data->rate_data_x =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
            rate_data->rate_data_y =
                (((int32_t)data[7] << 24) | ((int32_t)data[6] << 16) | ((int32_t)data[5] << 8) | ((int32_t)data[4]));
            rate_data->rate_data_z =
                (((int32_t)data[11] << 24) | ((int32_t)data[10] << 16) | ((int32_t)data[9] << 8) | ((int32_t)data[8]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate in x-, y-, and z-Axis with saturation flag
 */
int8_t bmi423_get_rate_data_sat_flag_en(struct bmi423_rate_data_sat_flag *rate_data_sat_flag, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[12] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value[3] = { 0 };

    if (NULL == rate_data_sat_flag)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Hold the X-Axis 32-bit Rate Data */
            reg_value[0] =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            /* Hold the Y-Axis 32-bit Rate Data */
            reg_value[1] =
                (((uint32_t)data[7] << 24) | ((uint32_t)data[6] << 16) | ((uint32_t)data[5] << 8) |
                 ((uint32_t)data[4]));

            /* Hold the Z-Axis 32-bit Rate Data */
            reg_value[2] =
                (((uint32_t)data[11] << 24) | ((uint32_t)data[10] << 16) | ((uint32_t)data[9] << 8) |
                 ((uint32_t)data[8]));

            /* Extract rate data from register value */
            rate_data_sat_flag->rate_data_x = (int32_t)(reg_value[0] & BMI423_GYRO_SAT_FLAG_GYRO_DATA_MSK);
            rate_data_sat_flag->rate_data_y = (int32_t)(reg_value[1] & BMI423_GYRO_SAT_FLAG_GYRO_DATA_MSK);
            rate_data_sat_flag->rate_data_z = (int32_t)(reg_value[2] & BMI423_GYRO_SAT_FLAG_GYRO_DATA_MSK);

            /* Extract saturation flags data from register value */
            rate_data_sat_flag->rate_sat_flag_x = (uint8_t)(reg_value[0] & BMI423_GYRO_SAT_FLAG_SAT_FLAG_MSK);
            rate_data_sat_flag->rate_sat_flag_y = (uint8_t)(reg_value[1] & BMI423_GYRO_SAT_FLAG_SAT_FLAG_MSK);
            rate_data_sat_flag->rate_sat_flag_z = (uint8_t)(reg_value[2] & BMI423_GYRO_SAT_FLAG_SAT_FLAG_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate data in x-, y-, and z-Axis, compact 24 bit.
 */
int8_t bmi423_get_rate_data_compact(struct bmi423_rate_data_compact *rate_data_compact, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[12] = { 0 };

    if (NULL == rate_data_compact)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            rate_data_compact->rate_data_compact_x =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
            rate_data_compact->rate_data_compact_y =
                (((int32_t)data[7] << 24) | ((int32_t)data[6] << 16) | ((int32_t)data[5] << 8) | ((int32_t)data[4]));
            rate_data_compact->rate_data_compact_z =
                (((int32_t)data[11] << 24) | ((int32_t)data[10] << 16) | ((int32_t)data[9] << 8) | ((int32_t)data[8]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate data in x-, y-, and z-Axis
 */
int8_t bmi423_get_rate_data_legacy(struct bmi423_rate_data_legacy *rate_data_legacy, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[6] = { 0 };

    if (NULL == rate_data_legacy)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_GYR_DATA_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            rate_data_legacy->rate_data_legacy_x = ((int16_t)data[1] << 8) | ((int16_t)data[0]);
            rate_data_legacy->rate_data_legacy_y = ((int16_t)data[3] << 8) | ((int16_t)data[2]);
            rate_data_legacy->rate_data_legacy_z = ((int16_t)data[5] << 8) | ((int16_t)data[4]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate offset parameter
 */
int8_t bmi423_get_rate_offset(struct bmi423_rate_offset *rate_offset, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[6] = { 0 };

    if (NULL == rate_offset)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            rate_offset->rate_offset_x = data[0];
            rate_offset->rate_offset_y = data[2];
            rate_offset->rate_offset_z = data[4];
        }
    }

    return result;
}

/*!
 * @brief This API is to set rate offset parameter
 */
int8_t bmi423_set_rate_offset(const struct bmi423_rate_offset *rate_offset, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    if (NULL == rate_offset)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_X, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data, BMI423_USR_GYR_OFFS_X_GYR_OFFS_X, rate_offset->rate_offset_x);
            result = bmi423_set_regs(BMI423_REG_USR_GYR_OFFS_X, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_Y, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data, BMI423_USR_GYR_OFFS_Y_GYR_OFFS_Y, rate_offset->rate_offset_y);
                result = bmi423_set_regs(BMI423_REG_USR_GYR_OFFS_Y, (const uint8_t *)&data, sizeof(data), dev);
            }
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_Z, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data, BMI423_USR_GYR_OFFS_Z_GYR_OFFS_Z, rate_offset->rate_offset_z);
                result = bmi423_set_regs(BMI423_REG_USR_GYR_OFFS_Z, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get temperature independent gain correction for rate
 */
int8_t bmi423_get_rate_gain_correction_s0(struct bmi423_rate_gain_correction_s0 *rate_gain_correction_s0,
                                          struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[6] = { 0 };

    if (NULL == rate_gain_correction_s0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            rate_gain_correction_s0->rate_gain_correction_s0_x = data[0];
            rate_gain_correction_s0->rate_gain_correction_s0_y = data[2];
            rate_gain_correction_s0->rate_gain_correction_s0_z = data[4];
        }
    }

    return result;
}

/*!
 * @brief This API is to set temperature independent gain correction for rate
 */
int8_t bmi423_set_rate_gain_correction_s0(const struct bmi423_rate_gain_correction_s0 *rate_gain_correction_s0,
                                          struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    if (NULL == rate_gain_correction_s0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_X, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data,
                                         BMI423_USR_GYR_GAIN_X_GYR_GAIN_X,
                                         rate_gain_correction_s0->rate_gain_correction_s0_x);
            result = bmi423_set_regs(BMI423_REG_USR_GYR_GAIN_X, (const uint8_t *)&data, sizeof(data), dev);
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_Y, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data,
                                             BMI423_USR_GYR_GAIN_Y_GYR_GAIN_Y,
                                             rate_gain_correction_s0->rate_gain_correction_s0_y);
                result = bmi423_set_regs(BMI423_REG_USR_GYR_GAIN_Y, (const uint8_t *)&data, sizeof(data), dev);
            }
        }

        if (BMI423_OK == result)
        {
            data = 0;
            result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_Z, (uint8_t *)&data, sizeof(data), dev);

            if (BMI423_OK == result)
            {
                data = BMI423_SET_BITS_POS_0(data,
                                             BMI423_USR_GYR_GAIN_Z_GYR_GAIN_Z,
                                             rate_gain_correction_s0->rate_gain_correction_s0_z);
                result = bmi423_set_regs(BMI423_REG_USR_GYR_GAIN_Z, (const uint8_t *)&data, sizeof(data), dev);
            }
        }
    }

    return result;
}

/*!
 * @brief This API is to get inertial data
 */
int8_t bmi423_get_inertial_data(struct bmi423_inertial_data *inertial_data, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[24] = { 0 };

    if (NULL == inertial_data)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            inertial_data->accel_data_x =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
            inertial_data->accel_data_y =
                (((int32_t)data[7] << 24) | ((int32_t)data[6] << 16) | ((int32_t)data[5] << 8) | ((int32_t)data[4]));
            inertial_data->accel_data_z =
                (((int32_t)data[11] << 24) | ((int32_t)data[10] << 16) | ((int32_t)data[9] << 8) | ((int32_t)data[8]));
            inertial_data->rate_data_x =
                (((int32_t)data[15] << 24) | ((int32_t)data[14] << 16) | ((int32_t)data[13] << 8) |
                 ((int32_t)data[12]));
            inertial_data->rate_data_y =
                (((int32_t)data[19] << 24) | ((int32_t)data[18] << 16) | ((int32_t)data[17] << 8) |
                 ((int32_t)data[16]));
            inertial_data->rate_data_z =
                (((int32_t)data[23] << 24) | ((int32_t)data[22] << 16) | ((int32_t)data[21] << 8) |
                 ((int32_t)data[20]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get legacy inertial data
 */
int8_t bmi423_get_inertial_data_legacy(struct bmi423_inertial_data_legacy *inertial_data_legacy, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[12] = { 0 };

    if (NULL == inertial_data_legacy)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_ACC_DATA_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            inertial_data_legacy->accel_data_legacy_x = ((int16_t)data[1] << 8) | ((int16_t)data[0]);
            inertial_data_legacy->accel_data_legacy_y = ((int16_t)data[3] << 8) | ((int16_t)data[2]);
            inertial_data_legacy->accel_data_legacy_z = ((int16_t)data[5] << 8) | ((int16_t)data[4]);
            inertial_data_legacy->rate_data_legacy_x = ((int16_t)data[7] << 8) | ((int16_t)data[6]);
            inertial_data_legacy->rate_data_legacy_y = ((int16_t)data[9] << 8) | ((int16_t)data[8]);
            inertial_data_legacy->rate_data_legacy_z = ((int16_t)data[11] << 8) | ((int16_t)data[10]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get filter configuration for both accelerometer and rate
 */
int8_t bmi423_get_filter_config(struct bmi423_filter_config *filter_config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == filter_config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            filter_config->accel_filter_order = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE);
            filter_config->accel_saturation_ctrl = BMI423_GET_BITS(data[0], BMI423_USR_FILTER_CONF_ACC_SAT_FLAG_EN);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            filter_config->rate_filter_order = BMI423_GET_BITS(reg_value, BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE);
            filter_config->rate_saturation_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_FILTER_CONF_GYR_SAT_FLAG_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set filter configuration for both accelerometer and rate
 */
int8_t bmi423_set_filter_config(const struct bmi423_filter_config *filter_config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == filter_config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data =
                BMI423_SET_BITS_POS_0(data, BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE, filter_config->accel_filter_order);
            data = BMI423_SET_BITS(data, BMI423_USR_FILTER_CONF_ACC_SAT_FLAG_EN, filter_config->accel_saturation_ctrl);
            data = BMI423_SET_BITS(data, BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE, filter_config->rate_filter_order);
            data = BMI423_SET_BITS(data, BMI423_USR_FILTER_CONF_GYR_SAT_FLAG_EN, filter_config->rate_saturation_ctrl);
            result = bmi423_set_regs(BMI423_REG_USR_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get alternate filter configuration for both accelerometer and rate
 */
int8_t bmi423_get_filter_config_alternate(struct bmi423_filter_config_alternate *filter_config_alternate,
                                          struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == filter_config_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            filter_config_alternate->accel_filter_order_alternate = BMI423_GET_BITS_POS_0(data[0],
                                                                                          BMI423_USR_ALT_FILTER_CONF_ALT_ACC_FILTER_TYPE);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            filter_config_alternate->rate_filter_order_alternate = BMI423_GET_BITS(reg_value,
                                                                                   BMI423_USR_ALT_FILTER_CONF_ALT_GYR_FILTER_TYPE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set alternate filter configuration for both accelerometer and rate
 */
int8_t bmi423_set_filter_config_alternate(const struct bmi423_filter_config_alternate *filter_config_alternate,
                                          struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == filter_config_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data,
                                         BMI423_USR_ALT_FILTER_CONF_ALT_ACC_FILTER_TYPE,
                                         filter_config_alternate->accel_filter_order_alternate);
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_ALT_FILTER_CONF_ALT_GYR_FILTER_TYPE,
                                   filter_config_alternate->rate_filter_order_alternate);
            result = bmi423_set_regs(BMI423_REG_USR_ALT_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get enable or disable the possibility to switch to the alternate config for accelerometer and rate
 */
int8_t bmi423_get_alternate_config(struct bmi423_alternate_config *alternate_config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == alternate_config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            alternate_config->accel_alternate_config_ctrl = BMI423_GET_BITS_POS_0(data[0],
                                                                                  BMI423_USR_ALT_CONF_ALT_ACC_EN);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            alternate_config->rate_alternate_config_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_CONF_ALT_GYR_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set enable or disable the possibility to switch to the alternate config for accelerometer and rate
 */
int8_t bmi423_set_alternate_config(const struct bmi423_alternate_config *alternate_config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == alternate_config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_CONF, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS_POS_0(data,
                                         BMI423_USR_ALT_CONF_ALT_ACC_EN,
                                         alternate_config->accel_alternate_config_ctrl);
            data = BMI423_SET_BITS(data, BMI423_USR_ALT_CONF_ALT_GYR_EN, alternate_config->rate_alternate_config_ctrl);
            result = bmi423_set_regs(BMI423_REG_USR_ALT_CONF, (const uint8_t *)&data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get
 */
int8_t bmi423_get_alternate_status(struct bmi423_alternate_status *alternate_status, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == alternate_status)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_STATUS, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            alternate_status->accel_config_status =
                BMI423_GET_BITS_POS_0(data[0], BMI423_USR_ALT_STATUS_ALT_ACC_ACTIVE);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            alternate_status->rate_config_status = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_STATUS_ALT_GYR_ACTIVE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control the DMA transaction
 */
int8_t bmi423_set_dma_ctrl(const struct bmi423_dma_ctrl *dma_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == dma_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_DATA_CTRL, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD, dma_ctrl->dma_command);
            data = BMI423_SET_BITS_POS_0(data, BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR, dma_ctrl->dma_start_address);
            result = bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_CTRL, (const uint8_t *)&data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get accel and rate data in x-, y-, and z-Axis
 */
int8_t bmi423_get_imu_data(struct bmi423_imu_data *imu_data, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[24] = { 0 };

    if (NULL == imu_data)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            imu_data->rate_data_x =
                (((int32_t)data[15] << 24) | ((int32_t)data[14] << 16) | ((int32_t)data[13] << 8) |
                 ((int32_t)data[12]));
            imu_data->rate_data_y =
                (((int32_t)data[19] << 24) | ((int32_t)data[18] << 16) | ((int32_t)data[17] << 8) |
                 ((int32_t)data[16]));
            imu_data->rate_data_z =
                (((int32_t)data[23] << 24) | ((int32_t)data[22] << 16) | ((int32_t)data[21] << 8) |
                 ((int32_t)data[20]));
            imu_data->accel_data_x =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
            imu_data->accel_data_y =
                (((int32_t)data[7] << 24) | ((int32_t)data[6] << 16) | ((int32_t)data[5] << 8) | ((int32_t)data[4]));
            imu_data->accel_data_z =
                (((int32_t)data[11] << 24) | ((int32_t)data[10] << 16) | ((int32_t)data[9] << 8) | ((int32_t)data[8]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get accel and rate data in x-, y-, and z-Axis plus sensor time
 */
int8_t bmi423_get_imu_time_data(struct bmi423_imu_time_data *imu_time_data, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[30] = { 0 };

    if (NULL == imu_time_data)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            imu_time_data->sensor_time =
                (((uint32_t)data[28] << 16) | ((uint32_t)data[27] << 8) | ((uint32_t)data[26]));
            imu_time_data->rate_data_x =
                (((uint32_t)data[15] << 24) | ((uint32_t)data[14] << 16) | ((uint32_t)data[13] << 8) |
                 ((uint32_t)data[12]));
            imu_time_data->rate_data_y =
                (((uint32_t)data[19] << 24) | ((uint32_t)data[18] << 16) | ((uint32_t)data[17] << 8) |
                 ((uint32_t)data[16]));
            imu_time_data->rate_data_z =
                (((uint32_t)data[23] << 24) | ((uint32_t)data[22] << 16) | ((uint32_t)data[21] << 8) |
                 ((uint32_t)data[20]));
            imu_time_data->accel_data_x =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));
            imu_time_data->accel_data_y =
                (((uint32_t)data[7] << 24) | ((uint32_t)data[6] << 16) | ((uint32_t)data[5] << 8) |
                 ((uint32_t)data[4]));
            imu_time_data->accel_data_z =
                (((uint32_t)data[11] << 24) | ((uint32_t)data[10] << 16) | ((uint32_t)data[9] << 8) |
                 ((uint32_t)data[8]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get IMU data in x-, y-, and z-Axis with saturation flag
 */
int8_t bmi423_get_imu_data_sat_flag_en(struct bmi423_imu_data_sat_flag *imu_data_sat_flag, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[24] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value[6] = { 0 };

    if (NULL == imu_data_sat_flag)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Hold the X-Axis 32-bit Acceleration Data */
            reg_value[0] =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            /* Hold the Y-Axis 32-bit Acceleration Data */
            reg_value[1] =
                (((uint32_t)data[7] << 24) | ((uint32_t)data[6] << 16) | ((uint32_t)data[5] << 8) |
                 ((uint32_t)data[4]));

            /* Hold the Z-Axis 32-bit Acceleration Data */
            reg_value[2] =
                (((uint32_t)data[11] << 24) | ((uint32_t)data[10] << 16) | ((uint32_t)data[9] << 8) |
                 ((uint32_t)data[8]));

            /* Hold the X-Axis 32-bit Gyro Data */
            reg_value[3] =
                (((uint32_t)data[15] << 24) | ((uint32_t)data[14] << 16) | ((uint32_t)data[13] << 8) |
                 ((uint32_t)data[12]));

            /* Hold the Y-Axis 32-bit Gyro Data */
            reg_value[4] =
                (((uint32_t)data[19] << 24) | ((uint32_t)data[18] << 16) | ((uint32_t)data[17] << 8) |
                 ((uint32_t)data[16]));

            /* Hold the Z-Axis 32-bit Gyro Data */
            reg_value[5] =
                (((uint32_t)data[23] << 24) | ((uint32_t)data[22] << 16) | ((uint32_t)data[21] << 8) |
                 ((uint32_t)data[20]));

            /* Extract acceleration data from register value */
            imu_data_sat_flag->accel_data_x = (int32_t)(reg_value[0] & BMI423_IMU_SAT_FLAG_IMU_DATA_MSK);
            imu_data_sat_flag->accel_data_y = (int32_t)(reg_value[1] & BMI423_IMU_SAT_FLAG_IMU_DATA_MSK);
            imu_data_sat_flag->accel_data_z = (int32_t)(reg_value[2] & BMI423_IMU_SAT_FLAG_IMU_DATA_MSK);

            /* Extract saturation flags data from register value */
            imu_data_sat_flag->acc_sat_flag_x = (uint8_t)(reg_value[0] & BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK);
            imu_data_sat_flag->acc_sat_flag_y = (uint8_t)(reg_value[1] & BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK);
            imu_data_sat_flag->acc_sat_flag_z = (uint8_t)(reg_value[2] & BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK);

            /* Extract gyroscope data from register value */
            imu_data_sat_flag->rate_data_x = (int32_t)(reg_value[3] & BMI423_IMU_SAT_FLAG_IMU_DATA_MSK);
            imu_data_sat_flag->rate_data_y = (int32_t)(reg_value[4] & BMI423_IMU_SAT_FLAG_IMU_DATA_MSK);
            imu_data_sat_flag->rate_data_z = (int32_t)(reg_value[5] & BMI423_IMU_SAT_FLAG_IMU_DATA_MSK);

            /* Extract saturation flags data from register value */
            imu_data_sat_flag->rate_sat_flag_x = (uint8_t)(reg_value[3] & BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK);
            imu_data_sat_flag->rate_sat_flag_y = (uint8_t)(reg_value[4] & BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK);
            imu_data_sat_flag->rate_sat_flag_z = (uint8_t)(reg_value[5] & BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get IMU time data in x-, y-, and z-Axis with saturation flag
 */
int8_t bmi423_get_imu_time_data_sat_flag_en(struct bmi423_imu_time_data_sat_flag *imu_time_data_sat_flag,
                                            struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[30] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value[6] = { 0 };

    if (NULL == imu_time_data_sat_flag)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Hold the X-Axis 32-bit Acceleration Data */
            reg_value[0] =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            /* Hold the Y-Axis 32-bit Acceleration Data */
            reg_value[1] =
                (((uint32_t)data[7] << 24) | ((uint32_t)data[6] << 16) | ((uint32_t)data[5] << 8) |
                 ((uint32_t)data[4]));

            /* Hold the Z-Axis 32-bit Acceleration Data */
            reg_value[2] =
                (((uint32_t)data[11] << 24) | ((uint32_t)data[10] << 16) | ((uint32_t)data[9] << 8) |
                 ((uint32_t)data[8]));

            /* Hold the X-Axis 32-bit Gyro Data */
            reg_value[3] =
                (((uint32_t)data[15] << 24) | ((uint32_t)data[14] << 16) | ((uint32_t)data[13] << 8) |
                 ((uint32_t)data[12]));

            /* Hold the Y-Axis 32-bit Gyro Data */
            reg_value[4] =
                (((uint32_t)data[19] << 24) | ((uint32_t)data[18] << 16) | ((uint32_t)data[17] << 8) |
                 ((uint32_t)data[16]));

            /* Hold the Z-Axis 32-bit Gyro Data */
            reg_value[5] =
                (((uint32_t)data[23] << 24) | ((uint32_t)data[22] << 16) | ((uint32_t)data[21] << 8) |
                 ((uint32_t)data[20]));

            imu_time_data_sat_flag->sensor_time =
                (((uint32_t)data[28] << 16) | ((uint32_t)data[27] << 8) | ((uint32_t)data[26]));

            /* Extract acceleration data from register value */
            imu_time_data_sat_flag->accel_data_x = (int32_t)(reg_value[0] & BMI423_IMU_SAT_FLAG_IMU_DATA_MSK);
            imu_time_data_sat_flag->accel_data_y = (int32_t)(reg_value[1] & BMI423_IMU_SAT_FLAG_IMU_DATA_MSK);
            imu_time_data_sat_flag->accel_data_z = (int32_t)(reg_value[2] & BMI423_IMU_SAT_FLAG_IMU_DATA_MSK);

            /* Extract saturation flags data from register value */
            imu_time_data_sat_flag->acc_sat_flag_x = (uint8_t)(reg_value[0] & BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK);
            imu_time_data_sat_flag->acc_sat_flag_y = (uint8_t)(reg_value[1] & BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK);
            imu_time_data_sat_flag->acc_sat_flag_z = (uint8_t)(reg_value[2] & BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK);

            /* Extract gyroscope data from register value */
            imu_time_data_sat_flag->rate_data_x = (int32_t)(reg_value[3] & BMI423_IMU_SAT_FLAG_IMU_DATA_MSK);
            imu_time_data_sat_flag->rate_data_y = (int32_t)(reg_value[4] & BMI423_IMU_SAT_FLAG_IMU_DATA_MSK);
            imu_time_data_sat_flag->rate_data_z = (int32_t)(reg_value[5] & BMI423_IMU_SAT_FLAG_IMU_DATA_MSK);

            /* Extract saturation flags data from register value */
            imu_time_data_sat_flag->rate_sat_flag_x = (uint8_t)(reg_value[3] & BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK);
            imu_time_data_sat_flag->rate_sat_flag_y = (uint8_t)(reg_value[4] & BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK);
            imu_time_data_sat_flag->rate_sat_flag_z = (uint8_t)(reg_value[5] & BMI423_IMU_SAT_FLAG_SAT_FLAG_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get accel and rate legacy data in x-, y-, and z-Axis
 */
int8_t bmi423_get_imu_legacy_data(struct bmi423_imu_legacy_data *imu_legacy_data, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[12] = { 0 };

    if (NULL == imu_legacy_data)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_ACC_DATA_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            imu_legacy_data->rate_data_legacy_x = ((int16_t)data[7] << 8) | ((int16_t)data[6]);
            imu_legacy_data->rate_data_legacy_y = ((int16_t)data[9] << 8) | ((int16_t)data[8]);
            imu_legacy_data->rate_data_legacy_z = ((int16_t)data[11] << 8) | ((int16_t)data[10]);
            imu_legacy_data->accel_data_legacy_x = ((int16_t)data[1] << 8) | ((int16_t)data[0]);
            imu_legacy_data->accel_data_legacy_y = ((int16_t)data[3] << 8) | ((int16_t)data[2]);
            imu_legacy_data->accel_data_legacy_z = ((int16_t)data[5] << 8) | ((int16_t)data[4]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get accel and rate legacy data in x-, y-, and z-Axis plus sensor time
 */
int8_t bmi423_get_imu_time_legacy_data(struct bmi423_imu_time_legacy_data *imu_time_legacy_data, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[18] = { 0 };

    if (NULL == imu_time_legacy_data)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_ACC_DATA_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            imu_time_legacy_data->sensor_time_legacy =
                (((uint32_t)data[16] << 16) | ((uint32_t)data[15] << 8) | ((uint32_t)data[14]));
            imu_time_legacy_data->rate_data_legacy_x = ((uint32_t)data[7] << 8) | ((uint32_t)data[6]);
            imu_time_legacy_data->rate_data_legacy_y = ((uint32_t)data[9] << 8) | ((uint32_t)data[8]);
            imu_time_legacy_data->rate_data_legacy_z = ((uint32_t)data[11] << 8) | ((uint32_t)data[10]);
            imu_time_legacy_data->accel_data_legacy_x = ((uint32_t)data[1] << 8) | ((uint32_t)data[0]);
            imu_time_legacy_data->accel_data_legacy_y = ((uint32_t)data[3] << 8) | ((uint32_t)data[2]);
            imu_time_legacy_data->accel_data_legacy_z = ((uint32_t)data[5] << 8) | ((uint32_t)data[4]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get control generic interrupts
 */
int8_t bmi423_get_generic_interrupts_ctrl(struct bmi423_generic_interrupts_ctrl *generic_interrupts_ctrl,
                                          struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == generic_interrupts_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            generic_interrupts_ctrl->generic_interrupt_1_ctrl = BMI423_GET_BITS(data[0],
                                                                                BMI423_USR_FEATURE_IO_2_EN_GEN_INT_ANYMO);
            generic_interrupts_ctrl->generic_interrupt_2_ctrl = BMI423_GET_BITS(data[0],
                                                                                BMI423_USR_FEATURE_IO_2_EN_GEN_INT_NOMO);
            generic_interrupts_ctrl->generic_interrupt_3_ctrl = BMI423_GET_BITS(data[0],
                                                                                BMI423_USR_FEATURE_IO_2_EN_GEN_INT_LOWG);
            generic_interrupts_ctrl->generic_interrupt_4_ctrl = BMI423_GET_BITS(data[0],
                                                                                BMI423_USR_FEATURE_IO_2_EN_GEN_INT_HIGHG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control generic interrupts
 */
int8_t bmi423_set_generic_interrupts_ctrl(const struct bmi423_generic_interrupts_ctrl *generic_interrupts_ctrl,
                                          struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == generic_interrupts_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_FEATURE_IO_2_EN_GEN_INT_ANYMO,
                                   generic_interrupts_ctrl->generic_interrupt_1_ctrl);
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_FEATURE_IO_2_EN_GEN_INT_NOMO,
                                   generic_interrupts_ctrl->generic_interrupt_2_ctrl);
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_FEATURE_IO_2_EN_GEN_INT_LOWG,
                                   generic_interrupts_ctrl->generic_interrupt_3_ctrl);
            data = BMI423_SET_BITS(data,
                                   BMI423_USR_FEATURE_IO_2_EN_GEN_INT_HIGHG,
                                   generic_interrupts_ctrl->generic_interrupt_4_ctrl);
            result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get control tapping
 */
int8_t bmi423_get_tapping_ctrl(struct bmi423_tapping_ctrl *tapping_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == tapping_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            tapping_ctrl->single_tap_ctrl = BMI423_GET_BITS(data[0], BMI423_USR_FEATURE_IO_2_EN_SINGLE_TAP);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            tapping_ctrl->double_tap_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_DOUBLE_TAP);
            tapping_ctrl->triple_tap_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_TRIPLE_TAP);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control tapping
 */
int8_t bmi423_set_tapping_ctrl(const struct bmi423_tapping_ctrl *tapping_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    if (NULL == tapping_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_SINGLE_TAP, tapping_ctrl->single_tap_ctrl);
            data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_DOUBLE_TAP, tapping_ctrl->double_tap_ctrl);
            data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_TRIPLE_TAP, tapping_ctrl->triple_tap_ctrl);
            result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get status of the generic interrupts
 */
int8_t bmi423_get_generic_interrupts_status(struct bmi423_generic_interrupts_status *generic_interrupts_status,
                                            struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == generic_interrupts_status)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_0, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            generic_interrupts_status->generic_interrupt_1_status = BMI423_GET_BITS(data[0],
                                                                                    BMI423_USR_FEATURE_STATUS_0_STATUS_ANY_MOTION);
            generic_interrupts_status->generic_interrupt_2_status = BMI423_GET_BITS(data[0],
                                                                                    BMI423_USR_FEATURE_STATUS_0_STATUS_NO_MOTION);
            generic_interrupts_status->generic_interrupt_3_status = BMI423_GET_BITS(data[0],
                                                                                    BMI423_USR_FEATURE_STATUS_0_STATUS_LOW_G);
            generic_interrupts_status->generic_interrupt_4_status = BMI423_GET_BITS(data[0],
                                                                                    BMI423_USR_FEATURE_STATUS_0_STATUS_HIGH_G);
        }
    }

    return result;
}

/*!
 * @brief This API is to get status of tapping
 */
int8_t bmi423_get_tapping_status(struct bmi423_tapping_status *tapping_status, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == tapping_status)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_0, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            tapping_status->single_tap_status = BMI423_GET_BITS(data[0], BMI423_USR_FEATURE_STATUS_0_STATUS_SINGLE_TAP);
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));
            tapping_status->double_tap_status =
                BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_DOUBLE_TAP);
            tapping_status->triple_tap_status =
                BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_TRIPLE_TAP);
        }
    }

    return result;
}
