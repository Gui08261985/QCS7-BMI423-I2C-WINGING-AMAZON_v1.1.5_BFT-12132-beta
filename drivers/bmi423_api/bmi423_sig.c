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
* @file       bmi423_sig.c
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
*
*/

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#include "bmi423_defs.h"
#include "bmi423_sig.h"

/******************************************************************************/
/*********************** User function definitions ****************************/
/******************************************************************************/

/*!
 * @brief This API is to get fatal Error, chip is not in operational state (Boot-, power-system). This flag will be reset only by power-on-reset or softreset.
 */
int8_t bmi423_sig_get_fatal_error(uint8_t *fatal_error, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == fatal_error)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ERR_REG, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *fatal_error = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_ERR_REG_FATAL_ERR);
        }
    }

    return result;
}

/*!
 * @brief This API is to get unsupported accelerometer configuration set by user. This flag will be reset when configuration has been corrected.
 */
int8_t bmi423_sig_get_accel_config_error(uint8_t *accel_config_error, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_config_error)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ERR_REG, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_config_error = BMI423_GET_BITS(data[0], BMI423_USR_ERR_REG_ACC_CONF_ERR);
        }
    }

    return result;
}

/*!
 * @brief This API is to get unsupported rate configuration set by user. This flag will be reset when configuration has been corrected.
 */
int8_t bmi423_sig_get_rate_config_error(uint8_t *rate_config_error, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == rate_config_error)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ERR_REG, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_config_error = BMI423_GET_BITS(data[0], BMI423_USR_ERR_REG_GYR_CONF_ERR);
        }
    }

    return result;
}

/*!
 * @brief This API is to get interrupt output mode
 */
int8_t bmi423_sig_get_interrupt_mode_1(uint8_t *interrupt_mode_1, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == interrupt_mode_1)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_INT_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *interrupt_mode_1 = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_INT_CONF_INT1_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt output mode
 */
int8_t bmi423_sig_set_interrupt_mode_1(const uint8_t interrupt_mode_1, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_INT_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_INT_CONF_INT1_MODE, interrupt_mode_1);
        result = bmi423_set_regs(BMI423_REG_USR_INT_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get interrupt output mode
 */
int8_t bmi423_sig_get_interrupt_mode_2(uint8_t *interrupt_mode_2, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == interrupt_mode_2)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_INT_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *interrupt_mode_2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_CONF_INT2_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt output mode
 */
int8_t bmi423_sig_set_interrupt_mode_2(const uint8_t interrupt_mode_2, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_INT_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_INT_CONF_INT2_MODE, interrupt_mode_2);
        result = bmi423_set_regs(BMI423_REG_USR_INT_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get interrupt output level
 */
int8_t bmi423_sig_get_interrupt_level_1(uint8_t *interrupt_level_1, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == interrupt_level_1)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *interrupt_level_1 = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_IO_INT_CTRL_INT1_LVL);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt output level
 */
int8_t bmi423_sig_set_interrupt_level_1(const uint8_t interrupt_level_1, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_IO_INT_CTRL_INT1_LVL, interrupt_level_1);
        result = bmi423_set_regs(BMI423_REG_USR_IO_INT_CTRL, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get interrupt output level
 */
int8_t bmi423_sig_get_interrupt_level_2(uint8_t *interrupt_level_2, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == interrupt_level_2)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *interrupt_level_2 = BMI423_GET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT2_LVL);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt output level
 */
int8_t bmi423_sig_set_interrupt_level_2(const uint8_t interrupt_level_2, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_IO_INT_CTRL_INT2_LVL, interrupt_level_2);
        result = bmi423_set_regs(BMI423_REG_USR_IO_INT_CTRL, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get interrupt output drive
 */
int8_t bmi423_sig_get_interrupt_out_drive_1(uint8_t *interrupt_out_drive_1, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == interrupt_out_drive_1)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *interrupt_out_drive_1 = BMI423_GET_BITS(data[0], BMI423_USR_IO_INT_CTRL_INT1_OD);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt output drive
 */
int8_t bmi423_sig_set_interrupt_out_drive_1(const uint8_t interrupt_out_drive_1, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_IO_INT_CTRL_INT1_OD, interrupt_out_drive_1);
        result = bmi423_set_regs(BMI423_REG_USR_IO_INT_CTRL, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get interrupt output drive
 */
int8_t bmi423_sig_get_interrupt_out_drive_2(uint8_t *interrupt_out_drive_2, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == interrupt_out_drive_2)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *interrupt_out_drive_2 = BMI423_GET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT2_OD);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt output drive
 */
int8_t bmi423_sig_set_interrupt_out_drive_2(const uint8_t interrupt_out_drive_2, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_IO_INT_CTRL_INT2_OD, interrupt_out_drive_2);
        result = bmi423_set_regs(BMI423_REG_USR_IO_INT_CTRL, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get interrupt output enable
 */
int8_t bmi423_sig_get_interrupt_output_en_1(uint8_t *interrupt_output_en_1, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == interrupt_output_en_1)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *interrupt_output_en_1 = BMI423_GET_BITS(data[0], BMI423_USR_IO_INT_CTRL_INT1_OUTPUT_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt output enable
 */
int8_t bmi423_sig_set_interrupt_output_en_1(const uint8_t interrupt_output_en_1, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_IO_INT_CTRL_INT1_OUTPUT_EN, interrupt_output_en_1);
        result = bmi423_set_regs(BMI423_REG_USR_IO_INT_CTRL, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get interrupt output enable
 */
int8_t bmi423_sig_get_interrupt_output_en_2(uint8_t *interrupt_output_en_2, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == interrupt_output_en_2)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *interrupt_output_en_2 = BMI423_GET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT2_OUTPUT_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt output enable
 */
int8_t bmi423_sig_set_interrupt_output_en_2(const uint8_t interrupt_output_en_2, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_IO_INT_CTRL_INT2_OUTPUT_EN, interrupt_output_en_2);
        result = bmi423_set_regs(BMI423_REG_USR_IO_INT_CTRL, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer IIR filter order
 */
int8_t bmi423_sig_get_accel_filter_order(uint8_t *accel_filter_order, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_filter_order)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_filter_order = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer IIR filter order
 */
int8_t bmi423_sig_set_accel_filter_order(const uint8_t accel_filter_order, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE, accel_filter_order);
        result = bmi423_set_regs(BMI423_REG_USR_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get set accelerometer saturation
 */
int8_t bmi423_sig_get_accel_saturation_ctrl(uint8_t *accel_saturation_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_saturation_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_saturation_ctrl = BMI423_GET_BITS(data[0], BMI423_USR_FILTER_CONF_ACC_SAT_FLAG_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set set accelerometer saturation
 */
int8_t bmi423_sig_set_accel_saturation_ctrl(const uint8_t accel_saturation_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FILTER_CONF_ACC_SAT_FLAG_EN, accel_saturation_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get alternate accelerometer IIR filter order
 */
int8_t bmi423_sig_get_accel_filter_order_alternate(uint8_t *accel_filter_order_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_filter_order_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_filter_order_alternate = BMI423_GET_BITS_POS_0(data[0],
                                                                  BMI423_USR_ALT_FILTER_CONF_ALT_ACC_FILTER_TYPE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set alternate accelerometer IIR filter order
 */
int8_t bmi423_sig_set_accel_filter_order_alternate(const uint8_t accel_filter_order_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data =
            BMI423_SET_BITS_POS_0(data, BMI423_USR_ALT_FILTER_CONF_ALT_ACC_FILTER_TYPE, accel_filter_order_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get output data rate of the accelerometer
 */
int8_t bmi423_sig_get_accel_output_data_rate_user(uint8_t *accel_output_data_rate_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_output_data_rate_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_output_data_rate_user = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_ACC_CONF_ACC_ODR);
        }
    }

    return result;
}

/*!
 * @brief This API is to set output data rate of the accelerometer
 */
int8_t bmi423_sig_set_accel_output_data_rate_user(const uint8_t accel_output_data_rate_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ACC_CONF_ACC_ODR, accel_output_data_rate_user);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get range of the accelerometer (non-legacy mode)
 */
int8_t bmi423_sig_get_accel_range_user(uint8_t *accel_range_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_range_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_range_user = BMI423_GET_BITS(data[0], BMI423_USR_ACC_CONF_ACC_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set range of the accelerometer (non-legacy mode)
 */
int8_t bmi423_sig_set_accel_range_user(const uint8_t accel_range_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_RANGE, accel_range_user);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get range of the accelerometer (legacy mode)
 */
int8_t bmi423_sig_get_accel_range_legacy_user(uint8_t *accel_range_legacy_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_range_legacy_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_range_legacy_user = BMI423_GET_BITS(data[0], BMI423_USR_ACC_CONF_ACC_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set range of the accelerometer (legacy mode)
 */
int8_t bmi423_sig_set_accel_range_legacy_user(const uint8_t accel_range_legacy_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_RANGE, accel_range_legacy_user);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get bandwidth of the accelerometer
 */
int8_t bmi423_sig_get_accel_bandwidth_user(uint8_t *accel_bandwidth_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_bandwidth_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *accel_bandwidth_user = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_BW);
        }
    }

    return result;
}

/*!
 * @brief This API is to set bandwidth of the accelerometer
 */
int8_t bmi423_sig_set_accel_bandwidth_user(const uint8_t accel_bandwidth_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_BW, accel_bandwidth_user);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get number of samples to be averaged
 */
int8_t bmi423_sig_get_accel_sample_average_number_user(uint8_t *accel_sample_average_number_user,
                                                       struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_sample_average_number_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *accel_sample_average_number_user = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_AVG_NUM);
        }
    }

    return result;
}

/*!
 * @brief This API is to set number of samples to be averaged
 */
int8_t bmi423_sig_set_accel_sample_average_number_user(const uint8_t accel_sample_average_number_user,
                                                       struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_AVG_NUM, accel_sample_average_number_user);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get mode of the accelerometer
 */
int8_t bmi423_sig_get_accel_mode_user(uint8_t *accel_mode_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_mode_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *accel_mode_user = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set mode of the accelerometer
 */
int8_t bmi423_sig_set_accel_mode_user(const uint8_t accel_mode_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ACC_CONF_ACC_MODE, accel_mode_user);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get output data rate of the accelerometer
 */
int8_t bmi423_sig_get_accel_output_data_rate_alternate(uint8_t *accel_output_data_rate_alternate,
                                                       struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_output_data_rate_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_output_data_rate_alternate = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR);
        }
    }

    return result;
}

/*!
 * @brief This API is to set output data rate of the accelerometer
 */
int8_t bmi423_sig_set_accel_output_data_rate_alternate(const uint8_t accel_output_data_rate_alternate,
                                                       struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR, accel_output_data_rate_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get range of the accelerometer
 */
int8_t bmi423_sig_get_accel_range_alternate(uint8_t *accel_range_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_range_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_range_alternate = BMI423_GET_BITS(data[0], BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set range of the accelerometer
 */
int8_t bmi423_sig_set_accel_range_alternate(const uint8_t accel_range_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE, accel_range_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get range of the accelerometer (legacy mode)
 */
int8_t bmi423_sig_get_accel_range_legacy_alternate(uint8_t *accel_range_legacy_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_range_legacy_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_range_legacy_alternate = BMI423_GET_BITS(data[0], BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set range of the accelerometer (legacy mode)
 */
int8_t bmi423_sig_set_accel_range_legacy_alternate(const uint8_t accel_range_legacy_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE, accel_range_legacy_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get bandwidth of the accelerometer
 */
int8_t bmi423_sig_get_accel_bandwidth_alternate(uint8_t *accel_bandwidth_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_bandwidth_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *accel_bandwidth_alternate = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW);
        }
    }

    return result;
}

/*!
 * @brief This API is to set bandwidth of the accelerometer
 */
int8_t bmi423_sig_set_accel_bandwidth_alternate(const uint8_t accel_bandwidth_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW, accel_bandwidth_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get number of samples to be averaged
 */
int8_t bmi423_sig_get_accel_sample_average_number_alternate(uint8_t *accel_sample_average_number_alternate,
                                                            struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_sample_average_number_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *accel_sample_average_number_alternate =
                BMI423_GET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM);
        }
    }

    return result;
}

/*!
 * @brief This API is to set number of samples to be averaged
 */
int8_t bmi423_sig_set_accel_sample_average_number_alternate(const uint8_t accel_sample_average_number_alternate,
                                                            struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM, accel_sample_average_number_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get mode of the accelerometer
 */
int8_t bmi423_sig_get_accel_mode_alternate(uint8_t *accel_mode_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == accel_mode_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *accel_mode_alternate = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set mode of the accelerometer
 */
int8_t bmi423_sig_set_accel_mode_alternate(const uint8_t accel_mode_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE, accel_mode_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get acceleration in the x-axis
 */
int8_t bmi423_sig_get_accel_data_x(int32_t *accel_data_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == accel_data_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_data_x =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration in the y-axis
 */
int8_t bmi423_sig_get_accel_data_y(int32_t *accel_data_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == accel_data_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_Y_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_data_y =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration in the z-axis
 */
int8_t bmi423_sig_get_accel_data_z(int32_t *accel_data_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == accel_data_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_Z_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_data_z =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration in the x-axis
 */
int8_t bmi423_sig_get_accel_data_sat_flag_en_x(int32_t *accel_data_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value = 0;

    if (NULL == accel_data_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            reg_value =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            *accel_data_x = (int32_t)(reg_value & BMI423_ACC_SAT_FLAG_ACC_DATA_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration in the y-axis
 */
int8_t bmi423_sig_get_accel_data_sat_flag_en_y(int32_t *accel_data_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value = 0;

    if (NULL == accel_data_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_Y_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            reg_value =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            *accel_data_y = (int32_t)(reg_value & BMI423_ACC_SAT_FLAG_ACC_DATA_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration in the z-axis
 */
int8_t bmi423_sig_get_accel_data_sat_flag_en_z(int32_t *accel_data_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value = 0;

    if (NULL == accel_data_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_Z_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            reg_value =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            *accel_data_z = (int32_t)(reg_value & BMI423_ACC_SAT_FLAG_ACC_DATA_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get saturation flag from acceleration data in the x-axis
 */
int8_t bmi423_sig_get_accel_sat_flag_data_sat_flag_en_x(uint8_t *sat_flag_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value = 0;

    if (NULL == sat_flag_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            reg_value =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            *sat_flag_x = (uint8_t)(reg_value & BMI423_ACC_SAT_FLAG_SAT_FLAG_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get saturation flag from acceleration data in the y-axis
 */
int8_t bmi423_sig_get_accel_sat_flag_data_sat_flag_en_y(uint8_t *sat_flag_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value = 0;

    if (NULL == sat_flag_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_Y_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            reg_value =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            *sat_flag_y = (uint8_t)(reg_value & BMI423_ACC_SAT_FLAG_SAT_FLAG_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get saturation flag from acceleration data in the z-axis
 */
int8_t bmi423_sig_get_accel_sat_flag_data_sat_flag_en_z(uint8_t *sat_flag_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value = 0;

    if (NULL == sat_flag_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_Z_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            reg_value =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            *sat_flag_z = (uint8_t)(reg_value & BMI423_ACC_SAT_FLAG_SAT_FLAG_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration in the x-axis
 */
int8_t bmi423_sig_get_accel_data_compact_x(int32_t *accel_data_compact_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == accel_data_compact_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_data_compact_x =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration in the y-axis
 */
int8_t bmi423_sig_get_accel_data_compact_y(int32_t *accel_data_compact_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == accel_data_compact_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_Y_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_data_compact_y =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration in the z-axis
 */
int8_t bmi423_sig_get_accel_data_compact_z(int32_t *accel_data_compact_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == accel_data_compact_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_Z_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_data_compact_z =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get legacy acceleration in the x-axis
 */
int8_t bmi423_sig_get_accel_data_legacy_x(int16_t *accel_data_legacy_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_data_legacy_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_ACC_DATA_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_data_legacy_x = ((int16_t)data[1] << 8) | ((int16_t)data[0]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get legacy acceleration in the y-axis
 */
int8_t bmi423_sig_get_accel_data_legacy_y(int16_t *accel_data_legacy_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_data_legacy_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_ACC_DATA_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_data_legacy_y = ((int16_t)data[1] << 8) | ((int16_t)data[0]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get legacy acceleration in the z-axis
 */
int8_t bmi423_sig_get_accel_data_legacy_z(int16_t *accel_data_legacy_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_data_legacy_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_ACC_DATA_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_data_legacy_z = ((int16_t)data[1] << 8) | ((int16_t)data[0]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset parameter in the x-axis for ±32 g range
 */
int8_t bmi423_sig_get_accel_offset_x_32g(int8_t *accel_offset_x_32g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == accel_offset_x_32g)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_offset_x_32g = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset parameter in the x-axis for ±32 g range
 */
int8_t bmi423_sig_set_accel_offset_x_32g(const int8_t accel_offset_x_32g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_X, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ACC_OFFS_32G_X_ACC_OFFS_32G_X, accel_offset_x_32g);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_32G_X, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset parameter in the y-axis for ±32 g range
 */
int8_t bmi423_sig_get_accel_offset_y_32g(int8_t *accel_offset_y_32g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == accel_offset_y_32g)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_offset_y_32g = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset parameter in the y-axis for ±32 g range
 */
int8_t bmi423_sig_set_accel_offset_y_32g(const int8_t accel_offset_y_32g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_Y, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ACC_OFFS_32G_Y_ACC_OFFS_32G_Y, accel_offset_y_32g);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_32G_Y, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset parameter in the z-axis for ±32 g range
 */
int8_t bmi423_sig_get_accel_offset_z_32g(int8_t *accel_offset_z_32g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == accel_offset_z_32g)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_offset_z_32g = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset parameter in the z-axis for ±32 g range
 */
int8_t bmi423_sig_set_accel_offset_z_32g(const int8_t accel_offset_z_32g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_Z, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ACC_OFFS_32G_Z_ACC_OFFS_32G_Z, accel_offset_z_32g);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_32G_Z, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset parameter in the x-axis for ±8 g range
 */
int8_t bmi423_sig_get_accel_offset_x_8g(int8_t *accel_offset_x_8g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == accel_offset_x_8g)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_offset_x_8g = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset parameter in the x-axis for ±8 g range
 */
int8_t bmi423_sig_set_accel_offset_x_8g(const int8_t accel_offset_x_8g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_X, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ACC_OFFS_8G_X_ACC_OFFS_8G_X, accel_offset_x_8g);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_8G_X, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset parameter in the y-axis for ±8 g range
 */
int8_t bmi423_sig_get_accel_offset_y_8g(int8_t *accel_offset_y_8g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == accel_offset_y_8g)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_offset_y_8g = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset parameter in the y-axis for ±8 g range
 */
int8_t bmi423_sig_set_accel_offset_y_8g(const int8_t accel_offset_y_8g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_Y, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ACC_OFFS_8G_Y_ACC_OFFS_8G_Y, accel_offset_y_8g);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_8G_Y, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset parameter in the z-axis for ±8 g range
 */
int8_t bmi423_sig_get_accel_offset_z_8g(int8_t *accel_offset_z_8g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == accel_offset_z_8g)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_offset_z_8g = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset parameter in the z-axis for ±8 g range
 */
int8_t bmi423_sig_set_accel_offset_z_8g(const int8_t accel_offset_z_8g, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_Z, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ACC_OFFS_8G_Z_ACC_OFFS_8G_Z, accel_offset_z_8g);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_8G_Z, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get temperature independent gain correction in x-axis for accelerometer
 */
int8_t bmi423_sig_get_accel_gain_correction_s0_x(int8_t *accel_gain_correction_s0_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == accel_gain_correction_s0_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_gain_correction_s0_x = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set temperature independent gain correction in x-axis for accelerometer
 */
int8_t bmi423_sig_set_accel_gain_correction_s0_x(const int8_t accel_gain_correction_s0_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_X, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ACC_GAIN_X_ACC_GAIN_X, accel_gain_correction_s0_x);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_GAIN_X, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get temperature independent gain correction in y-axis for accelerometer
 */
int8_t bmi423_sig_get_accel_gain_correction_s0_y(int8_t *accel_gain_correction_s0_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == accel_gain_correction_s0_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_gain_correction_s0_y = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set temperature independent gain correction in y-axis for accelerometer
 */
int8_t bmi423_sig_set_accel_gain_correction_s0_y(const int8_t accel_gain_correction_s0_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_Y, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ACC_GAIN_Y_ACC_GAIN_Y, accel_gain_correction_s0_y);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_GAIN_Y, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get temperature independent gain correction in z-axis for accelerometer
 */
int8_t bmi423_sig_get_accel_gain_correction_s0_z(int8_t *accel_gain_correction_s0_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == accel_gain_correction_s0_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_gain_correction_s0_z = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set temperature independent gain correction in z-axis for accelerometer
 */
int8_t bmi423_sig_set_accel_gain_correction_s0_z(const int8_t accel_gain_correction_s0_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_Z, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ACC_GAIN_Z_ACC_GAIN_Z, accel_gain_correction_s0_z);
        result = bmi423_set_regs(BMI423_REG_USR_ACC_GAIN_Z, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get rate IIR filter order
 */
int8_t bmi423_sig_get_rate_filter_order(uint8_t *rate_filter_order, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_filter_order)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *rate_filter_order = BMI423_GET_BITS(reg_value, BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set rate IIR filter order
 */
int8_t bmi423_sig_set_rate_filter_order(const uint8_t rate_filter_order, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE, rate_filter_order);
        result = bmi423_set_regs(BMI423_REG_USR_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get set rate saturation
 */
int8_t bmi423_sig_get_rate_saturation_ctrl(uint8_t *rate_saturation_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_saturation_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *rate_saturation_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_FILTER_CONF_GYR_SAT_FLAG_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set set rate saturation
 */
int8_t bmi423_sig_set_rate_saturation_ctrl(const uint8_t rate_saturation_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FILTER_CONF_GYR_SAT_FLAG_EN, rate_saturation_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get alternate rate IIR filter order
 */
int8_t bmi423_sig_get_rate_filter_order_alternate(uint8_t *rate_filter_order_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_filter_order_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *rate_filter_order_alternate = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_FILTER_CONF_ALT_GYR_FILTER_TYPE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set alternate rate IIR filter order
 */
int8_t bmi423_sig_set_rate_filter_order_alternate(const uint8_t rate_filter_order_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_FILTER_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_FILTER_CONF_ALT_GYR_FILTER_TYPE, rate_filter_order_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_FILTER_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get output data rate of the rate
 */
int8_t bmi423_sig_get_rate_output_data_rate_user(uint8_t *rate_output_data_rate_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == rate_output_data_rate_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_output_data_rate_user = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_GYR_CONF_GYR_ODR);
        }
    }

    return result;
}

/*!
 * @brief This API is to set output data rate of the rate
 */
int8_t bmi423_sig_set_rate_output_data_rate_user(const uint8_t rate_output_data_rate_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_GYR_CONF_GYR_ODR, rate_output_data_rate_user);
        result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get range of the rate (non-legacy mode)
 */
int8_t bmi423_sig_get_rate_range_user(uint8_t *rate_range_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == rate_range_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_range_user = BMI423_GET_BITS(data[0], BMI423_USR_GYR_CONF_GYR_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set range of the rate (non-legacy mode)
 */
int8_t bmi423_sig_set_rate_range_user(const uint8_t rate_range_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_RANGE, rate_range_user);
        result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get range of the rate (legacy mode)
 */
int8_t bmi423_sig_get_rate_range_legacy_user(uint8_t *rate_range_legacy_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == rate_range_legacy_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_range_legacy_user = BMI423_GET_BITS(data[0], BMI423_USR_GYR_CONF_GYR_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set range of the rate (legacy mode)
 */
int8_t bmi423_sig_set_rate_range_legacy_user(const uint8_t rate_range_legacy_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_RANGE, rate_range_legacy_user);
        result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get bandwidth of the rate
 */
int8_t bmi423_sig_get_rate_bandwidth_user(uint8_t *rate_bandwidth_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_bandwidth_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *rate_bandwidth_user = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_BW);
        }
    }

    return result;
}

/*!
 * @brief This API is to set bandwidth of the rate
 */
int8_t bmi423_sig_set_rate_bandwidth_user(const uint8_t rate_bandwidth_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_BW, rate_bandwidth_user);
        result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get number of samples to be averaged
 */
int8_t bmi423_sig_get_rate_sample_average_number_user(uint8_t *rate_sample_average_number_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_sample_average_number_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *rate_sample_average_number_user = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_AVG_NUM);
        }
    }

    return result;
}

/*!
 * @brief This API is to set number of samples to be averaged
 */
int8_t bmi423_sig_set_rate_sample_average_number_user(const uint8_t rate_sample_average_number_user,
                                                      struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_AVG_NUM, rate_sample_average_number_user);
        result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get mode of the rate
 */
int8_t bmi423_sig_get_rate_mode_user(uint8_t *rate_mode_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_mode_user)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *rate_mode_user = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set mode of the rate
 */
int8_t bmi423_sig_set_rate_mode_user(const uint8_t rate_mode_user, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_GYR_CONF_GYR_MODE, rate_mode_user);
        result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get output data rate of the rate
 */
int8_t bmi423_sig_get_rate_output_data_rate_alternate(uint8_t *rate_output_data_rate_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == rate_output_data_rate_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_output_data_rate_alternate = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR);
        }
    }

    return result;
}

/*!
 * @brief This API is to set output data rate of the rate
 */
int8_t bmi423_sig_set_rate_output_data_rate_alternate(const uint8_t rate_output_data_rate_alternate,
                                                      struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR, rate_output_data_rate_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get range of the rate (non-legacy mode)
 */
int8_t bmi423_sig_get_rate_range_alternate(uint8_t *rate_range_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == rate_range_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_range_alternate = BMI423_GET_BITS(data[0], BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set range of the rate (non-legacy mode)
 */
int8_t bmi423_sig_set_rate_range_alternate(const uint8_t rate_range_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE, rate_range_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get range of the rate (legacy mode)
 */
int8_t bmi423_sig_get_rate_range_legacy_alternate(uint8_t *rate_range_legacy_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == rate_range_legacy_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_range_legacy_alternate = BMI423_GET_BITS(data[0], BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set range of the rate (legacy mode)
 */
int8_t bmi423_sig_set_rate_range_legacy_alternate(const uint8_t rate_range_legacy_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE, rate_range_legacy_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get bandwidth of the rate
 */
int8_t bmi423_sig_get_rate_bandwidth_alternate(uint8_t *rate_bandwidth_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_bandwidth_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *rate_bandwidth_alternate = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW);
        }
    }

    return result;
}

/*!
 * @brief This API is to set bandwidth of the rate
 */
int8_t bmi423_sig_set_rate_bandwidth_alternate(const uint8_t rate_bandwidth_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW, rate_bandwidth_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get number of samples to be averaged
 */
int8_t bmi423_sig_get_rate_sample_average_number_alternate(uint8_t *rate_sample_average_number_alternate,
                                                           struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_sample_average_number_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *rate_sample_average_number_alternate = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM);
        }
    }

    return result;
}

/*!
 * @brief This API is to set number of samples to be averaged
 */
int8_t bmi423_sig_set_rate_sample_average_number_alternate(const uint8_t rate_sample_average_number_alternate,
                                                           struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM, rate_sample_average_number_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get mode of the rate
 */
int8_t bmi423_sig_get_rate_mode_alternate(uint8_t *rate_mode_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_mode_alternate)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *rate_mode_alternate = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set mode of the rate
 */
int8_t bmi423_sig_set_rate_mode_alternate(const uint8_t rate_mode_alternate, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE, rate_mode_alternate);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get rate data in the x-axis
 */
int8_t bmi423_sig_get_rate_data_x(int32_t *rate_data_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == rate_data_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_data_x =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate data in the y-axis
 */
int8_t bmi423_sig_get_rate_data_y(int32_t *rate_data_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == rate_data_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_Y_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_data_y =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate data in the z-axis
 */
int8_t bmi423_sig_get_rate_data_z(int32_t *rate_data_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == rate_data_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_Z_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_data_z =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate data in the x-axis
 */
int8_t bmi423_sig_get_rate_data_sat_flag_en_x(int32_t *rate_data_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value = 0;

    if (NULL == rate_data_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            reg_value =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            *rate_data_x = (int32_t)(reg_value & BMI423_GYRO_SAT_FLAG_GYRO_DATA_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate data in the y-axis
 */
int8_t bmi423_sig_get_rate_data_sat_flag_en_y(int32_t *rate_data_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value = 0;

    if (NULL == rate_data_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_Y_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            reg_value =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            *rate_data_y = (int32_t)(reg_value & BMI423_GYRO_SAT_FLAG_GYRO_DATA_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate data in the z-axis
 */
int8_t bmi423_sig_get_rate_data_sat_flag_en_z(int32_t *rate_data_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value = 0;

    if (NULL == rate_data_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_Z_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            reg_value =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            *rate_data_z = (int32_t)(reg_value & BMI423_GYRO_SAT_FLAG_GYRO_DATA_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get saturation flag from rate data in the x-axis
 */
int8_t bmi423_sig_get_rate_sat_flag_data_sat_flag_en_x(uint8_t *sat_flag_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value = 0;

    if (NULL == sat_flag_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            reg_value =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            *sat_flag_x = (uint8_t)(reg_value & BMI423_GYRO_SAT_FLAG_SAT_FLAG_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get saturation flag from rate data in the y-axis
 */
int8_t bmi423_sig_get_rate_sat_flag_data_sat_flag_en_y(uint8_t *sat_flag_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value = 0;

    if (NULL == sat_flag_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_Y_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            reg_value =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            *sat_flag_y = (uint8_t)(reg_value & BMI423_GYRO_SAT_FLAG_SAT_FLAG_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get get saturation flag from rate data in the z-axis
 */
int8_t bmi423_sig_get_rate_sat_flag_data_sat_flag_en_z(uint8_t *sat_flag_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    /* Temporary variable to carry the register value */
    uint32_t reg_value = 0;

    if (NULL == sat_flag_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_Z_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            reg_value =
                (((uint32_t)data[3] << 24) | ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[0]));

            *sat_flag_z = (uint8_t)(reg_value & BMI423_GYRO_SAT_FLAG_SAT_FLAG_MSK);
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate data in the x-axis
 */
int8_t bmi423_sig_get_rate_data_compact_x(int32_t *rate_data_compact_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == rate_data_compact_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_data_compact_x =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate data in the y-axis
 */
int8_t bmi423_sig_get_rate_data_compact_y(int32_t *rate_data_compact_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == rate_data_compact_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_Y_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_data_compact_y =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate data in the z-axis
 */
int8_t bmi423_sig_get_rate_data_compact_z(int32_t *rate_data_compact_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == rate_data_compact_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_Z_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_data_compact_z =
                (((int32_t)data[3] << 24) | ((int32_t)data[2] << 16) | ((int32_t)data[1] << 8) | ((int32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get legacy rate data in the x-axis
 */
int8_t bmi423_sig_get_rate_data_legacy_x(int16_t *rate_data_legacy_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == rate_data_legacy_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_GYR_DATA_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_data_legacy_x = ((int16_t)data[1] << 8) | ((int16_t)data[0]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get legacy rate data in the y-axis
 */
int8_t bmi423_sig_get_rate_data_legacy_y(int16_t *rate_data_legacy_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == rate_data_legacy_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_GYR_DATA_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_data_legacy_y = ((int16_t)data[1] << 8) | ((int16_t)data[0]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get legacy rate data in the z-axis
 */
int8_t bmi423_sig_get_rate_data_legacy_z(int16_t *rate_data_legacy_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == rate_data_legacy_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_GYR_DATA_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_data_legacy_z = ((int16_t)data[1] << 8) | ((int16_t)data[0]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get rate offset parameter in the x-axis
 */
int8_t bmi423_sig_get_rate_offset_x(int8_t *rate_offset_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == rate_offset_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_offset_x = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set rate offset parameter in the x-axis
 */
int8_t bmi423_sig_set_rate_offset_x(const int8_t rate_offset_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_X, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_GYR_OFFS_X_GYR_OFFS_X, rate_offset_x);
        result = bmi423_set_regs(BMI423_REG_USR_GYR_OFFS_X, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get rate offset parameter in the y-axis
 */
int8_t bmi423_sig_get_rate_offset_y(int8_t *rate_offset_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == rate_offset_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_offset_y = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set rate offset parameter in the y-axis
 */
int8_t bmi423_sig_set_rate_offset_y(const int8_t rate_offset_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_Y, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_GYR_OFFS_Y_GYR_OFFS_Y, rate_offset_y);
        result = bmi423_set_regs(BMI423_REG_USR_GYR_OFFS_Y, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get rate offset parameter in the z-axis
 */
int8_t bmi423_sig_get_rate_offset_z(int8_t *rate_offset_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == rate_offset_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_offset_z = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set rate offset parameter in the z-axis
 */
int8_t bmi423_sig_set_rate_offset_z(const int8_t rate_offset_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_Z, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_GYR_OFFS_Z_GYR_OFFS_Z, rate_offset_z);
        result = bmi423_set_regs(BMI423_REG_USR_GYR_OFFS_Z, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get temperature independent gain correction in x-axis for rate
 */
int8_t bmi423_sig_get_rate_gain_correction_s0_x(int8_t *rate_gain_correction_s0_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == rate_gain_correction_s0_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_gain_correction_s0_x = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set temperature independent gain correction in x-axis for rate
 */
int8_t bmi423_sig_set_rate_gain_correction_s0_x(const int8_t rate_gain_correction_s0_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_X, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_GYR_GAIN_X_GYR_GAIN_X, rate_gain_correction_s0_x);
        result = bmi423_set_regs(BMI423_REG_USR_GYR_GAIN_X, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get temperature independent gain correction in y-axis for rate
 */
int8_t bmi423_sig_get_rate_gain_correction_s0_y(int8_t *rate_gain_correction_s0_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == rate_gain_correction_s0_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_gain_correction_s0_y = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set temperature independent gain correction in y-axis for rate
 */
int8_t bmi423_sig_set_rate_gain_correction_s0_y(const int8_t rate_gain_correction_s0_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_Y, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_GYR_GAIN_Y_GYR_GAIN_Y, rate_gain_correction_s0_y);
        result = bmi423_set_regs(BMI423_REG_USR_GYR_GAIN_Y, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get temperature independent gain correction in z-axis for rate
 */
int8_t bmi423_sig_get_rate_gain_correction_s0_z(int8_t *rate_gain_correction_s0_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int8_t data[2] = { 0 };

    if (NULL == rate_gain_correction_s0_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *rate_gain_correction_s0_z = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to set temperature independent gain correction in z-axis for rate
 */
int8_t bmi423_sig_set_rate_gain_correction_s0_z(const int8_t rate_gain_correction_s0_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    int16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_Z, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_GYR_GAIN_Z_GYR_GAIN_Z, rate_gain_correction_s0_z);
        result = bmi423_set_regs(BMI423_REG_USR_GYR_GAIN_Z, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get sensor temperature
 */
int8_t bmi423_sig_get_temperature(int16_t *temperature, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == temperature)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_TEMP_DATA, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *temperature = ((int16_t)data[1] << 8) | ((int16_t)data[0]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get legacy sensor temperature
 */
int8_t bmi423_sig_get_temperature_legacy(int16_t *temperature_legacy, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == temperature_legacy)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_TEMP_DATA, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *temperature_legacy = ((int16_t)data[1] << 8) | ((int16_t)data[0]);
        }
    }

    return result;
}

/*!
 * @brief This API is to get sensor time
 */
int8_t bmi423_sig_get_sensor_time(uint32_t *sensor_time, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == sensor_time)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_SENSORTIME_DATA_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *sensor_time = (((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) | ((uint32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get legacy sensor time
 */
int8_t bmi423_sig_get_sensor_time_legacy(uint32_t *sensor_time_legacy, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[4] = { 0 };

    if (NULL == sensor_time_legacy)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_SENSORTIME_DATA_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *sensor_time_legacy = (((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8) | ((uint32_t)data[0]));
        }
    }

    return result;
}

/*!
 * @brief This API is to get control the possibility to switch to the alternate configuration for accelerometer.
 */
int8_t bmi423_sig_get_accel_alternate_config_ctrl(uint8_t *accel_alternate_config_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_alternate_config_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_alternate_config_ctrl = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_ALT_CONF_ALT_ACC_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control the possibility to switch to the alternate configuration for accelerometer.
 */
int8_t bmi423_sig_set_accel_alternate_config_ctrl(const uint8_t accel_alternate_config_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_ALT_CONF_ALT_ACC_EN, accel_alternate_config_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get control the possibility to switch to the alternate configuration for rate.
 */
int8_t bmi423_sig_get_rate_alternate_config_ctrl(uint8_t *rate_alternate_config_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_alternate_config_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *rate_alternate_config_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_CONF_ALT_GYR_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control the possibility to switch to the alternate configuration for rate.
 */
int8_t bmi423_sig_set_rate_alternate_config_ctrl(const uint8_t rate_alternate_config_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_CONF_ALT_GYR_EN, rate_alternate_config_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get if enabled, any write to the accelerometer or rate user configuration will instantly switch back to associated user configuration.
 */
int8_t bmi423_sig_get_reset_config_on_write_ctrl(uint8_t *reset_config_on_write_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == reset_config_on_write_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *reset_config_on_write_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_CONF_ALT_RST_CONF_WRITE_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set if enabled, any write to the accelerometer or rate user configuration will instantly switch back to associated user configuration.
 */
int8_t bmi423_sig_set_reset_config_on_write_ctrl(const uint8_t reset_config_on_write_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_ALT_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_ALT_CONF_ALT_RST_CONF_WRITE_EN, reset_config_on_write_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_ALT_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get whether the accelerometer config is set to user or alternate configuration
 */
int8_t bmi423_sig_get_accel_config_status(uint8_t *accel_config_status, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == accel_config_status)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_STATUS, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *accel_config_status = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_ALT_STATUS_ALT_ACC_ACTIVE);
        }
    }

    return result;
}

/*!
 * @brief This API is to get whether the rate config is set to user or alternate configuration
 */
int8_t bmi423_sig_get_rate_config_status(uint8_t *rate_config_status, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == rate_config_status)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ALT_STATUS, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *rate_config_status = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_STATUS_ALT_GYR_ACTIVE);
        }
    }

    return result;
}

/*!
 * @brief This API is to get control the legacy mode
 */
int8_t bmi423_sig_get_legacy_mode_ctrl(uint8_t *legacy_mode_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == legacy_mode_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEGACY_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *legacy_mode_ctrl = BMI423_GET_BITS_POS_0(data[0], BMI423_USR_LEGACY_CONF_LEGACY_RANGE_CONF);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control the legacy mode
 */
int8_t bmi423_sig_set_legacy_mode_ctrl(const uint8_t legacy_mode_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_LEGACY_CONF, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_LEGACY_CONF_LEGACY_RANGE_CONF, legacy_mode_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_LEGACY_CONF, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to set command to initialize a read, or write or terminate a DMA transaction
 */
int8_t bmi423_sig_set_dma_command(const uint8_t dma_command, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_DATA_CTRL, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD, dma_command);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_CTRL, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to set set the dma start address
 */
int8_t bmi423_sig_set_dma_start_address(const uint16_t dma_start_address, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_DATA_CTRL, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS_POS_0(data, BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR, dma_start_address);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_CTRL, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get chip ID
 */
int8_t bmi423_sig_get_chip_id(uint8_t *chip_id, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == chip_id)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_CHIP_ID, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *chip_id = data[0];
        }
    }

    return result;
}

/*!
 * @brief This API is to get control generic interrupt 1
 */
int8_t bmi423_sig_get_generic_interrupt_1_ctrl(uint8_t *generic_interrupt_1_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == generic_interrupt_1_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *generic_interrupt_1_ctrl = BMI423_GET_BITS(data[0], BMI423_USR_FEATURE_IO_2_EN_GEN_INT_ANYMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control generic interrupt 1
 */
int8_t bmi423_sig_set_generic_interrupt_1_ctrl(const uint8_t generic_interrupt_1_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_GEN_INT_ANYMO, generic_interrupt_1_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get control generic interrupt 2
 */
int8_t bmi423_sig_get_generic_interrupt_2_ctrl(uint8_t *generic_interrupt_2_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == generic_interrupt_2_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *generic_interrupt_2_ctrl = BMI423_GET_BITS(data[0], BMI423_USR_FEATURE_IO_2_EN_GEN_INT_NOMO);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control generic interrupt 2
 */
int8_t bmi423_sig_set_generic_interrupt_2_ctrl(const uint8_t generic_interrupt_2_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_GEN_INT_NOMO, generic_interrupt_2_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get control generic interrupt 3
 */
int8_t bmi423_sig_get_generic_interrupt_3_ctrl(uint8_t *generic_interrupt_3_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == generic_interrupt_3_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *generic_interrupt_3_ctrl = BMI423_GET_BITS(data[0], BMI423_USR_FEATURE_IO_2_EN_GEN_INT_LOWG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control generic interrupt 3
 */
int8_t bmi423_sig_set_generic_interrupt_3_ctrl(const uint8_t generic_interrupt_3_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_GEN_INT_LOWG, generic_interrupt_3_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get control generic interrupt 4
 */
int8_t bmi423_sig_get_generic_interrupt_4_ctrl(uint8_t *generic_interrupt_4_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == generic_interrupt_4_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *generic_interrupt_4_ctrl = BMI423_GET_BITS(data[0], BMI423_USR_FEATURE_IO_2_EN_GEN_INT_HIGHG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control generic interrupt 4
 */
int8_t bmi423_sig_set_generic_interrupt_4_ctrl(const uint8_t generic_interrupt_4_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_GEN_INT_HIGHG, generic_interrupt_4_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get control single tap
 */
int8_t bmi423_sig_get_single_tap_ctrl(uint8_t *single_tap_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == single_tap_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *single_tap_ctrl = BMI423_GET_BITS(data[0], BMI423_USR_FEATURE_IO_2_EN_SINGLE_TAP);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control single tap
 */
int8_t bmi423_sig_set_single_tap_ctrl(const uint8_t single_tap_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_SINGLE_TAP, single_tap_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get control double tap
 */
int8_t bmi423_sig_get_double_tap_ctrl(uint8_t *double_tap_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == double_tap_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *double_tap_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_DOUBLE_TAP);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control double tap
 */
int8_t bmi423_sig_set_double_tap_ctrl(const uint8_t double_tap_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_DOUBLE_TAP, double_tap_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get control triple tap
 */
int8_t bmi423_sig_get_triple_tap_ctrl(uint8_t *triple_tap_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == triple_tap_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *triple_tap_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_TRIPLE_TAP);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control triple tap
 */
int8_t bmi423_sig_set_triple_tap_ctrl(const uint8_t triple_tap_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_TRIPLE_TAP, triple_tap_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get status of generic interrupt 1
 */
int8_t bmi423_sig_get_generic_interrupt_1_status(uint8_t *generic_interrupt_1_status, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == generic_interrupt_1_status)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_0, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *generic_interrupt_1_status = BMI423_GET_BITS(data[0], BMI423_USR_FEATURE_STATUS_0_STATUS_ANY_MOTION);
        }
    }

    return result;
}

/*!
 * @brief This API is to get status of generic interrupt 2
 */
int8_t bmi423_sig_get_generic_interrupt_2_status(uint8_t *generic_interrupt_2_status, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == generic_interrupt_2_status)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_0, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *generic_interrupt_2_status = BMI423_GET_BITS(data[0], BMI423_USR_FEATURE_STATUS_0_STATUS_NO_MOTION);
        }
    }

    return result;
}

/*!
 * @brief This API is to get status of generic interrupt 3
 */
int8_t bmi423_sig_get_generic_interrupt_3_status(uint8_t *generic_interrupt_3_status, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == generic_interrupt_3_status)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_0, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *generic_interrupt_3_status = BMI423_GET_BITS(data[0], BMI423_USR_FEATURE_STATUS_0_STATUS_LOW_G);
        }
    }

    return result;
}

/*!
 * @brief This API is to get status of generic interrupt 4
 */
int8_t bmi423_sig_get_generic_interrupt_4_status(uint8_t *generic_interrupt_4_status, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == generic_interrupt_4_status)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_0, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *generic_interrupt_4_status = BMI423_GET_BITS(data[0], BMI423_USR_FEATURE_STATUS_0_STATUS_HIGH_G);
        }
    }

    return result;
}

/*!
 * @brief This API is to get status of single tap
 */
int8_t bmi423_sig_get_single_tap_status(uint8_t *single_tap_status, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    if (NULL == single_tap_status)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_0, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Group the serial data to get needed detail */
            *single_tap_status = BMI423_GET_BITS(data[0], BMI423_USR_FEATURE_STATUS_0_STATUS_SINGLE_TAP);
        }
    }

    return result;
}

/*!
 * @brief This API is to get status of double tap
 */
int8_t bmi423_sig_get_double_tap_status(uint8_t *double_tap_status, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == double_tap_status)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_0, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *double_tap_status = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_DOUBLE_TAP);
        }
    }

    return result;
}

/*!
 * @brief This API is to get status of triple tap
 */
int8_t bmi423_sig_get_triple_tap_status(uint8_t *triple_tap_status, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == triple_tap_status)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_0, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *triple_tap_status = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_TRIPLE_TAP);
        }
    }

    return result;
}

/*!
 * @brief This API is to get control wrist wear wakeup
 */
int8_t bmi423_sig_get_ww_wakeup_ctrl(uint8_t *ww_wakeup_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == ww_wakeup_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *ww_wakeup_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_WW_WAKEUP);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control wrist wear wakeup
 */
int8_t bmi423_sig_set_ww_wakeup_ctrl(const uint8_t ww_wakeup_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_WW_WAKEUP, ww_wakeup_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get control wrist gesture detector
 */
int8_t bmi423_sig_get_wg_detect_ctrl(uint8_t *wg_detect_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == wg_detect_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *wg_detect_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_WG_DETECTOR);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control wrist gesture detector
 */
int8_t bmi423_sig_set_wg_detect_ctrl(const uint8_t wg_detect_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_WG_DETECTOR, wg_detect_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get control activity recognizer
 */
int8_t bmi423_sig_get_activity_recognizer_ctrl(uint8_t *activity_recognizer_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == activity_recognizer_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *activity_recognizer_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_ACTIVITY_RECOGNIZER);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control activity recognizer
 */
int8_t bmi423_sig_set_activity_recognizer_ctrl(const uint8_t activity_recognizer_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_ACTIVITY_RECOGNIZER, activity_recognizer_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get control voice activity detector
 */
int8_t bmi423_sig_get_vad_ctrl(uint8_t *vad_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint8_t data[2] = { 0 };

    /* Temporary variable to parse field value from serial data */
    uint16_t reg_value = 0;

    if (NULL == vad_ctrl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            reg_value = (uint16_t)(((uint8_t)data[1] << 8) | ((uint8_t)data[0]));

            /* Group the serial data to get needed detail */
            *vad_ctrl = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_VAD);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control voice activity detector
 */
int8_t bmi423_sig_set_vad_ctrl(const uint8_t vad_ctrl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer, used for register interaction */
    uint16_t data = 0;

    result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&data, sizeof(data), dev);
    if (BMI423_OK == result)
    {
        data = BMI423_SET_BITS(data, BMI423_USR_FEATURE_IO_2_EN_VAD, vad_ctrl);
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)&data, sizeof(data), dev);
    }

    return result;
}
