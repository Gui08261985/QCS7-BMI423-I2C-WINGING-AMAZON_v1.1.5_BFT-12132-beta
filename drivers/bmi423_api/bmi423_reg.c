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
* @file       bmi423_reg.c
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
*
*/

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#include "bmi423_defs.h"
#include "bmi423_reg.h"

/******************************************************************************/
/*********************** User function definitions ****************************/
/******************************************************************************/

/*!
 * @brief This API is to get CHIP identification code
 */
int8_t bmi423_reg_get_chip_id(uint8_t *chip_id, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == chip_id)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_CHIP_ID, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *chip_id = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_CHIP_ID_CHIP_ID);
        }
    }

    return result;
}

/*!
 * @brief This API is to get reports sensor error conditions
 */
int8_t bmi423_reg_get_err_reg(struct bmi423_err_reg *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_ERR_REG, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->fatal_err = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ERR_REG_FATAL_ERR);
            config->gyr_err = BMI423_GET_BITS(reg_value, BMI423_USR_ERR_REG_GYR_ERR);
            config->nvm_prog_err = BMI423_GET_BITS(reg_value, BMI423_USR_ERR_REG_NVM_PROG_ERR);
            config->acc_conf_err = BMI423_GET_BITS(reg_value, BMI423_USR_ERR_REG_ACC_CONF_ERR);
            config->gyr_conf_err = BMI423_GET_BITS(reg_value, BMI423_USR_ERR_REG_GYR_CONF_ERR);
            config->i3c_te0_err = BMI423_GET_BITS(reg_value, BMI423_USR_ERR_REG_I3C_TE0_ERR);
            config->i3c_te1_err = BMI423_GET_BITS(reg_value, BMI423_USR_ERR_REG_I3C_TE1_ERR);
            config->i3c_te2_err = BMI423_GET_BITS(reg_value, BMI423_USR_ERR_REG_I3C_TE2_ERR);
            config->i3c_te3_err = BMI423_GET_BITS(reg_value, BMI423_USR_ERR_REG_I3C_TE3_ERR);
            config->i3c_te4_err = BMI423_GET_BITS(reg_value, BMI423_USR_ERR_REG_I3C_TE4_ERR);
            config->i3c_te5_err = BMI423_GET_BITS(reg_value, BMI423_USR_ERR_REG_I3C_TE5_ERR);
        }
    }

    return result;
}

/*!
 * @brief This API is to set reports sensor error conditions
 */
int8_t bmi423_reg_clear_err_reg(const struct bmi423_err_reg *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_ERR_REG, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ERR_REG_I3C_TE0_ERR, config->i3c_te0_err);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ERR_REG_I3C_TE1_ERR, config->i3c_te1_err);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ERR_REG_I3C_TE2_ERR, config->i3c_te2_err);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ERR_REG_I3C_TE3_ERR, config->i3c_te3_err);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ERR_REG_I3C_TE4_ERR, config->i3c_te4_err);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ERR_REG_I3C_TE5_ERR, config->i3c_te5_err);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_ERR_REG, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get sensor status flags
 */
int8_t bmi423_reg_get_status(struct bmi423_status *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_STATUS, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->cmd_rdy = BMI423_GET_BITS(reg_value, BMI423_USR_STATUS_CMD_RDY);
            config->drdy_gyr = BMI423_GET_BITS(reg_value, BMI423_USR_STATUS_DRDY_GYR);
            config->drdy_acc = BMI423_GET_BITS(reg_value, BMI423_USR_STATUS_DRDY_ACC);
            config->por_detected = BMI423_GET_BITS(reg_value, BMI423_USR_STATUS_POR_DETECTED);
        }
    }

    return result;
}

/*!
 * @brief This API is to set sensor status flags
 */
int8_t bmi423_reg_clear_status(const struct bmi423_status *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_STATUS, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_STATUS_DRDY_GYR, config->drdy_gyr);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_STATUS_DRDY_ACC, config->drdy_acc);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_STATUS_POR_DETECTED, config->por_detected);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_STATUS, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration sample, X axis LSB
 */
int8_t bmi423_reg_get_acc_data_x_lsb(uint16_t *acc_x_15_0, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_x_15_0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_x_15_0 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_DATA_X_LSB_ACC_X_15_0);
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration sample, X axis MSB
 */
int8_t bmi423_reg_get_acc_data_x_msb(uint16_t *acc_x_31_16, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_x_31_16)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_X_MSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_x_31_16 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_DATA_X_MSB_ACC_X_31_16);
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration sample, Y axis LSB
 */
int8_t bmi423_reg_get_acc_data_y_lsb(uint16_t *acc_y_15_0, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_y_15_0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_Y_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_y_15_0 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_DATA_Y_LSB_ACC_Y_15_0);
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration sample, Y axis MSB
 */
int8_t bmi423_reg_get_acc_data_y_msb(uint16_t *acc_y_31_16, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_y_31_16)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_Y_MSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_y_31_16 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_DATA_Y_MSB_ACC_Y_31_16);
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration sample, Z axis LSB
 */
int8_t bmi423_reg_get_acc_data_z_lsb(uint16_t *acc_z_15_0, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_z_15_0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_Z_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_z_15_0 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_DATA_Z_LSB_ACC_Z_15_0);
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration sample, Z axis MSB
 */
int8_t bmi423_reg_get_acc_data_z_msb(uint16_t *acc_z_31_16, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_z_31_16)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_DATA_Z_MSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_z_31_16 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_DATA_Z_MSB_ACC_Z_31_16);
        }
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope sample, X axis LSB
 */
int8_t bmi423_reg_get_gyr_data_x_lsb(uint16_t *gyr_x_15_0, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gyr_x_15_0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_X_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gyr_x_15_0 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_DATA_X_LSB_GYR_X_15_0);
        }
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope sample, X axis MSB
 */
int8_t bmi423_reg_get_gyr_data_x_msb(uint16_t *gyr_x_31_16, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gyr_x_31_16)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_X_MSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gyr_x_31_16 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_DATA_X_MSB_GYR_X_31_16);
        }
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope sample, Y axis LSB
 */
int8_t bmi423_reg_get_gyr_data_y_lsb(uint16_t *gyr_y_15_0, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gyr_y_15_0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_Y_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gyr_y_15_0 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_DATA_Y_LSB_GYR_Y_15_0);
        }
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope sample, Y axis MSB
 */
int8_t bmi423_reg_get_gyr_data_y_msb(uint16_t *gyr_y_31_16, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gyr_y_31_16)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_Y_MSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gyr_y_31_16 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_DATA_Y_MSB_GYR_Y_31_16);
        }
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope sample, Z axis LSB
 */
int8_t bmi423_reg_get_gyr_data_z_lsb(uint16_t *gyr_z_15_0, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gyr_z_15_0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_Z_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gyr_z_15_0 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_DATA_Z_LSB_GYR_Z_15_0);
        }
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope sample, Z axis MSB
 */
int8_t bmi423_reg_get_gyr_data_z_msb(uint16_t *gyr_z_31_16, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gyr_z_31_16)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_DATA_Z_MSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gyr_z_31_16 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_DATA_Z_MSB_GYR_Z_31_16);
        }
    }

    return result;
}

/*!
 * @brief This API is to get temperature read-out register
 */
int8_t bmi423_reg_get_temp_data(uint16_t *temperature, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == temperature)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_TEMP_DATA, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *temperature = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_TEMP_DATA_TEMPERATURE);
        }
    }

    return result;
}

/*!
 * @brief This API is to get sensor time, least significant word (15:0)
 */
int8_t bmi423_reg_get_sensortime_data_lsb(uint16_t *sensortime_15_0, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == sensortime_15_0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_SENSORTIME_DATA_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *sensortime_15_0 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_SENSORTIME_DATA_LSB_SENSORTIME_15_0);
        }
    }

    return result;
}

/*!
 * @brief This API is to get sensor time, most significant word (23:16)
 */
int8_t bmi423_reg_get_sensortime_data_msb(uint8_t *sensortime_23_16, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == sensortime_23_16)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_SENSORTIME_DATA_MSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *sensortime_23_16 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_SENSORTIME_DATA_MSB_SENSORTIME_23_16);
        }
    }

    return result;
}

/*!
 * @brief This API is to get INT1 Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 */
int8_t bmi423_reg_get_int_status_int1(struct bmi423_int_status_int1 *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_INT_STATUS_INT1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->drdy_acc_int1 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_INT_STATUS_INT1_DRDY_ACC_INT1);
            config->drdy_gyr_int1 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_DRDY_GYR_INT1);
            config->drdy_temp_int1 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_DRDY_TEMP_INT1);
            config->fifo_wm_int1 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_FIFO_WM_INT1);
            config->fifo_full_int1 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_FIFO_FULL_INT1);
            config->lp_wup_int1 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_LP_WUP_INT1);
            config->sd_scwm_sigmo_int1 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_SD_SCWM_SIGMO_INT1);
            config->gen_int_int1 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_GEN_INT_INT1);
            config->tap_det_int1 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_TAP_DET_INT1);
            config->www_wgd_int1 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_WWW_WGD_INT1);
            config->activity_change_int1 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_ACTIVITY_CHANGE_INT1);
            config->vad_int1 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_VAD_INT1);
            config->cmd_exe_int1 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_CMD_EXE_INT1);
        }
    }

    return result;
}

/*!
 * @brief This API is to set INT1 Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 */
int8_t bmi423_reg_clear_int_status_int1(const struct bmi423_int_status_int1 *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_INT_STATUS_INT1, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value =
                BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_INT_STATUS_INT1_DRDY_ACC_INT1, config->drdy_acc_int1);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_DRDY_GYR_INT1, config->drdy_gyr_int1);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_DRDY_TEMP_INT1, config->drdy_temp_int1);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_FIFO_WM_INT1, config->fifo_wm_int1);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_FIFO_FULL_INT1, config->fifo_full_int1);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_LP_WUP_INT1, config->lp_wup_int1);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_INT_STATUS_INT1_SD_SCWM_SIGMO_INT1,
                                        config->sd_scwm_sigmo_int1);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_GEN_INT_INT1, config->gen_int_int1);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_TAP_DET_INT1, config->tap_det_int1);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_WWW_WGD_INT1, config->www_wgd_int1);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_INT_STATUS_INT1_ACTIVITY_CHANGE_INT1,
                                        config->activity_change_int1);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_VAD_INT1, config->vad_int1);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT1_CMD_EXE_INT1, config->cmd_exe_int1);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_INT_STATUS_INT1, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get INT2 Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 */
int8_t bmi423_reg_get_int_status_int2(struct bmi423_int_status_int2 *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_INT_STATUS_INT2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->drdy_acc_int2 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_INT_STATUS_INT2_DRDY_ACC_INT2);
            config->drdy_gyr_int2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_DRDY_GYR_INT2);
            config->drdy_temp_int2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_DRDY_TEMP_INT2);
            config->fifo_wm_int2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_FIFO_WM_INT2);
            config->fifo_full_int2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_FIFO_FULL_INT2);
            config->lp_wup_int2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_LP_WUP_INT2);
            config->sd_scwm_sigmo_int2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_SD_SCWM_SIGMO_INT2);
            config->gen_int_int2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_GEN_INT_INT2);
            config->tap_det_int2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_TAP_DET_INT2);
            config->www_wgd_int2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_WWW_WGD_INT2);
            config->activity_change_int2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_ACTIVITY_CHANGE_INT2);
            config->vad_int2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_VAD_INT2);
            config->cmd_exe_int2 = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_CMD_EXE_INT2);
        }
    }

    return result;
}

/*!
 * @brief This API is to set INT2 Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 */
int8_t bmi423_reg_clear_int_status_int2(const struct bmi423_int_status_int2 *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_INT_STATUS_INT2, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value =
                BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_INT_STATUS_INT2_DRDY_ACC_INT2, config->drdy_acc_int2);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_DRDY_GYR_INT2, config->drdy_gyr_int2);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_DRDY_TEMP_INT2, config->drdy_temp_int2);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_FIFO_WM_INT2, config->fifo_wm_int2);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_FIFO_FULL_INT2, config->fifo_full_int2);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_LP_WUP_INT2, config->lp_wup_int2);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_INT_STATUS_INT2_SD_SCWM_SIGMO_INT2,
                                        config->sd_scwm_sigmo_int2);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_GEN_INT_INT2, config->gen_int_int2);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_TAP_DET_INT2, config->tap_det_int2);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_WWW_WGD_INT2, config->www_wgd_int2);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_INT_STATUS_INT2_ACTIVITY_CHANGE_INT2,
                                        config->activity_change_int2);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_VAD_INT2, config->vad_int2);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_INT2_CMD_EXE_INT2, config->cmd_exe_int2);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_INT_STATUS_INT2, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get I3C IBI Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 */
int8_t bmi423_reg_get_int_status_ibi(struct bmi423_int_status_ibi *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_INT_STATUS_IBI, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->drdy_acc_ibi = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_INT_STATUS_IBI_DRDY_ACC_IBI);
            config->drdy_gyr_ibi = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_DRDY_GYR_IBI);
            config->drdy_temp_ibi = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_DRDY_TEMP_IBI);
            config->fifo_wm_ibi = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_FIFO_WM_IBI);
            config->fifo_full_ibi = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_FIFO_FULL_IBI);
            config->lp_wup_ibi = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_LP_WUP_IBI);
            config->sd_scwm_sigmo_ibi = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_SD_SCWM_SIGMO_IBI);
            config->gen_int_ibi = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_GEN_INT_IBI);
            config->tap_det_ibi = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_TAP_DET_IBI);
            config->www_wgd_ibi = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_WWW_WGD_IBI);
            config->activity_change_ibi = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_ACTIVITY_CHANGE_IBI);
            config->vad_ibi = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_VAD_IBI);
            config->cmd_exe_ibi = BMI423_GET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_CMD_EXE_IBI);
        }
    }

    return result;
}

/*!
 * @brief This API is to set I3C IBI Status Register.
 *          This register is clear-on-read or clear-on-write configurable.
 */
int8_t bmi423_reg_clear_int_status_ibi(const struct bmi423_int_status_ibi *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_INT_STATUS_IBI, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_INT_STATUS_IBI_DRDY_ACC_IBI, config->drdy_acc_ibi);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_DRDY_GYR_IBI, config->drdy_gyr_ibi);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_DRDY_TEMP_IBI, config->drdy_temp_ibi);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_FIFO_WM_IBI, config->fifo_wm_ibi);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_FIFO_FULL_IBI, config->fifo_full_ibi);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_LP_WUP_IBI, config->lp_wup_ibi);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_INT_STATUS_IBI_SD_SCWM_SIGMO_IBI,
                                        config->sd_scwm_sigmo_ibi);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_GEN_INT_IBI, config->gen_int_ibi);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_TAP_DET_IBI, config->tap_det_ibi);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_WWW_WGD_IBI, config->www_wgd_ibi);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_INT_STATUS_IBI_ACTIVITY_CHANGE_IBI,
                                        config->activity_change_ibi);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_VAD_IBI, config->vad_ibi);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_STATUS_IBI_CMD_EXE_IBI, config->cmd_exe_ibi);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_INT_STATUS_IBI, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get feature status information register 0
 */
int8_t bmi423_reg_get_feature_status_0(struct bmi423_feature_status_0 *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_0, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->status_step_detect =
                BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_STEP_DETECT);
            config->status_sc_watermark = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_SC_WATERMARK);
            config->status_sig_motion = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_SIG_MOTION);
            config->status_any_motion = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_ANY_MOTION);
            config->status_no_motion = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_NO_MOTION);
            config->status_low_g = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_LOW_G);
            config->status_high_g = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_HIGH_G);
            config->status_single_tap = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_SINGLE_TAP);
            config->status_double_tap = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_DOUBLE_TAP);
            config->status_triple_tap = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_0_STATUS_TRIPLE_TAP);
        }
    }

    return result;
}

/*!
 * @brief This API is to get feature status information register 1
 */
int8_t bmi423_reg_get_feature_status_1(struct bmi423_feature_status_1 *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->status_ww_wakeup_drop = BMI423_GET_BITS_POS_0(reg_value,
                                                                  BMI423_USR_FEATURE_STATUS_1_STATUS_WW_WAKEUP_DROP);
            config->wrist_gesture = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_1_WRIST_GESTURE);
            config->detected_activity = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_STATUS_1_DETECTED_ACTIVITY);
        }
    }

    return result;
}

/*!
 * @brief This API is to get feature status information register 2
 */
int8_t bmi423_reg_get_feature_status_2(uint16_t *step_count_15_0, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == step_count_15_0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *step_count_15_0 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FEATURE_STATUS_2_STEP_COUNT_15_0);
        }
    }

    return result;
}

/*!
 * @brief This API is to get feature status information register 3
 */
int8_t bmi423_reg_get_feature_status_3(uint8_t *step_count_20_16, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == step_count_20_16)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_STATUS_3, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *step_count_20_16 = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FEATURE_STATUS_3_STEP_COUNT_20_16);
        }
    }

    return result;
}

/*!
 * @brief This API is to get feature engine I/O register 0
 */
int8_t bmi423_reg_get_feature_io_0(struct bmi423_feature_io_0 *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_0, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->feat_eng_state = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FEATURE_IO_0_FEAT_ENG_STATE);
            config->cmd_response_feature = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_0_CMD_RESPONSE_FEATURE);
            config->cmd_handler = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_0_CMD_HANDLER);
            config->cmd_response = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_0_CMD_RESPONSE);
            config->cmd_status = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_0_CMD_STATUS);
            config->wrng_acc_odr = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_0_WRNG_ACC_ODR);
            config->wrng_acc_range = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_0_WRNG_ACC_RANGE);
        }
    }

    return result;
}

/*!
 * @brief This API is to get feature engine I/O register 1 (requires feature_io_sync to be written to 0b1 before written value can be read-back).
 */
int8_t bmi423_reg_get_feature_io_1(struct bmi423_feature_io_1 *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_1, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->cmd_feature_select = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_1_CMD_FEATURE_SELECT);
            config->cond_alt2usr_switch = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH);
            config->cond_usr2alt_switch = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH);
            config->dis_feat_eng_fifo_on_switch = BMI423_GET_BITS(reg_value,
                                                                  BMI423_USR_FEATURE_IO_1_DIS_FEAT_ENG_FIFO_ON_SWITCH);
        }
    }

    return result;
}

/*!
 * @brief This API is to set feature engine I/O register 1 (requires feature_io_sync to be written to 0b1 before written value can be read-back).
 */
int8_t bmi423_reg_set_feature_io_1(const struct bmi423_feature_io_1 *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_1, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_FEATURE_IO_1_CMD_FEATURE_SELECT,
                                        config->cmd_feature_select);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_FEATURE_IO_1_COND_ALT2USR_SWITCH,
                                        config->cond_alt2usr_switch);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_FEATURE_IO_1_COND_USR2ALT_SWITCH,
                                        config->cond_usr2alt_switch);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_FEATURE_IO_1_DIS_FEAT_ENG_FIFO_ON_SWITCH,
                                        config->dis_feat_eng_fifo_on_switch);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_1, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get feature configuration register (requires feature_io_sync to be written to 0b1 before written value can be read-back).
 */
int8_t bmi423_reg_get_feature_io_2(struct bmi423_feature_io_2 *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->en_step_detect = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FEATURE_IO_2_EN_STEP_DETECT);
            config->en_step_count = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_STEP_COUNT);
            config->en_sig_motion = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_SIG_MOTION);
            config->en_gen_int_anymo = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_GEN_INT_ANYMO);
            config->en_gen_int_nomo = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_GEN_INT_NOMO);
            config->en_gen_int_lowg = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_GEN_INT_LOWG);
            config->en_gen_int_highg = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_GEN_INT_HIGHG);
            config->en_single_tap = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_SINGLE_TAP);
            config->en_double_tap = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_DOUBLE_TAP);
            config->en_triple_tap = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_TRIPLE_TAP);
            config->en_ww_wakeup = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_WW_WAKEUP);
            config->en_wg_detector = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_WG_DETECTOR);
            config->en_activity_recognizer = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_ACTIVITY_RECOGNIZER);
            config->en_vad = BMI423_GET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_VAD);
        }
    }

    return result;
}

/*!
 * @brief This API is to set feature configuration register (requires feature_io_sync to be written to 0b1 before written value can be read-back).
 */
int8_t bmi423_reg_set_feature_io_2(const struct bmi423_feature_io_2 *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_IO_2, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value =
                BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_FEATURE_IO_2_EN_STEP_DETECT, config->en_step_detect);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_STEP_COUNT, config->en_step_count);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_SIG_MOTION, config->en_sig_motion);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_GEN_INT_ANYMO, config->en_gen_int_anymo);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_GEN_INT_NOMO, config->en_gen_int_nomo);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_GEN_INT_LOWG, config->en_gen_int_lowg);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_GEN_INT_HIGHG, config->en_gen_int_highg);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_SINGLE_TAP, config->en_single_tap);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_DOUBLE_TAP, config->en_double_tap);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_TRIPLE_TAP, config->en_triple_tap);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_WW_WAKEUP, config->en_ww_wakeup);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_WG_DETECTOR, config->en_wg_detector);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_FEATURE_IO_2_EN_ACTIVITY_RECOGNIZER,
                                        config->en_activity_recognizer);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_IO_2_EN_VAD, config->en_vad);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_2, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get feature engine I/O sync register
 */
int8_t bmi423_reg_get_feat_eng_sync(uint8_t *feature_io_sync, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == feature_io_sync)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FEAT_ENG_SYNC, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *feature_io_sync = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FEAT_ENG_SYNC_FEATURE_IO_SYNC);
        }
    }

    return result;
}

/*!
 * @brief This API is to set feature engine I/O sync register
 */
int8_t bmi423_reg_clear_feat_eng_sync(const uint8_t feature_io_sync, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_FEAT_ENG_SYNC, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_FEAT_ENG_SYNC_FEATURE_IO_SYNC, feature_io_sync);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_FEAT_ENG_SYNC, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get FIFO fill state in words
 */
int8_t bmi423_reg_get_fifo_fill_lvl(uint16_t *fifo_fill_lvl, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == fifo_fill_lvl)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FIFO_FILL_LVL, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *fifo_fill_lvl = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FIFO_FILL_LVL_FIFO_FILL_LVL);
        }
    }

    return result;
}

/*!
 * @brief This API is to get FIFO data output register
 */
int8_t bmi423_reg_get_fifo_data(uint16_t *fifo_data, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == fifo_data)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FIFO_DATA, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *fifo_data = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FIFO_DATA_FIFO_DATA);
        }
    }

    return result;
}

/*!
 * @brief This API is to get configuration for filters of accelerometer and gyroscrope datapath. Respective accelerometer or gyroscope settings of
 *          this register will be applied (if alternate configuration is not active) after write access to ACC_CONF or GYR_CONF.
 */
int8_t bmi423_reg_get_filter_conf(struct bmi423_filter_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->acc_filter_type = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE);
            config->acc_sat_flag_en = BMI423_GET_BITS(reg_value, BMI423_USR_FILTER_CONF_ACC_SAT_FLAG_EN);
            config->gyr_filter_type = BMI423_GET_BITS(reg_value, BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE);
            config->gyr_sat_flag_en = BMI423_GET_BITS(reg_value, BMI423_USR_FILTER_CONF_GYR_SAT_FLAG_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for filters of accelerometer and gyroscrope datapath. Respective accelerometer or gyroscope settings of
 *          this register will be applied (if alternate configuration is not active) after write access to ACC_CONF or GYR_CONF.
 */
int8_t bmi423_reg_set_filter_conf(const struct bmi423_filter_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FILTER_CONF, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value =
                BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_FILTER_CONF_ACC_FILTER_TYPE, config->acc_filter_type);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FILTER_CONF_ACC_SAT_FLAG_EN, config->acc_sat_flag_en);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FILTER_CONF_GYR_FILTER_TYPE, config->gyr_filter_type);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FILTER_CONF_GYR_SAT_FLAG_EN, config->gyr_sat_flag_en);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_FILTER_CONF, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer configuration register (OTP backed)
 *          Sets the output data rate, bandwidth, range and power mode of the accelerometer
 */
int8_t bmi423_reg_get_acc_conf(struct bmi423_acc_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->acc_odr = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_CONF_ACC_ODR);
            config->acc_range = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_RANGE);
            config->acc_bw = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_BW);
            config->acc_avg_num = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_AVG_NUM);
            config->acc_mode = BMI423_GET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer configuration register (OTP backed)
 *          Sets the output data rate, bandwidth, range and power mode of the accelerometer
 */
int8_t bmi423_reg_set_acc_conf(const struct bmi423_acc_conf *config, struct bmi423_dev *dev)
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
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ACC_CONF_ACC_ODR, config->acc_odr);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_RANGE, config->acc_range);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_BW, config->acc_bw);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_AVG_NUM, config->acc_avg_num);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ACC_CONF_ACC_MODE, config->acc_mode);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_ACC_CONF, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope configuration register (OTP backed)
 *          Sets the output data rate, bandwidth, range and the power mode of the Gyroscope in the sensor
 */
int8_t bmi423_reg_get_gyr_conf(struct bmi423_gyr_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->gyr_odr = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_CONF_GYR_ODR);
            config->gyr_range = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_RANGE);
            config->gyr_bw = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_BW);
            config->gyr_avg_num = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_AVG_NUM);
            config->gyr_mode = BMI423_GET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set gyroscope configuration register (OTP backed)
 *          Sets the output data rate, bandwidth, range and the power mode of the Gyroscope in the sensor
 */
int8_t bmi423_reg_set_gyr_conf(const struct bmi423_gyr_conf *config, struct bmi423_dev *dev)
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
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_GYR_CONF_GYR_ODR, config->gyr_odr);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_RANGE, config->gyr_range);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_BW, config->gyr_bw);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_AVG_NUM, config->gyr_avg_num);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_GYR_CONF_GYR_MODE, config->gyr_mode);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_GYR_CONF, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get alternate configuration for filters of accelerometer and gyroscope datapath. Respective accelerometer or gyroscope
 *          settings of this register will be applied (if alternative configuration is active) after write access to ALT_ACC_CONF
 *          or ALT_GYR_CONF.
 */
int8_t bmi423_reg_get_alt_filter_conf(struct bmi423_alt_filter_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_ALT_FILTER_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->alt_acc_filter_type = BMI423_GET_BITS_POS_0(reg_value,
                                                                BMI423_USR_ALT_FILTER_CONF_ALT_ACC_FILTER_TYPE);
            config->alt_gyr_filter_type = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_FILTER_CONF_ALT_GYR_FILTER_TYPE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set alternate configuration for filters of accelerometer and gyroscope datapath. Respective accelerometer or gyroscope
 *          settings of this register will be applied (if alternative configuration is active) after write access to ALT_ACC_CONF
 *          or ALT_GYR_CONF.
 */
int8_t bmi423_reg_set_alt_filter_conf(const struct bmi423_alt_filter_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_ALT_FILTER_CONF, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_USR_ALT_FILTER_CONF_ALT_ACC_FILTER_TYPE,
                                              config->alt_acc_filter_type);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_ALT_FILTER_CONF_ALT_GYR_FILTER_TYPE,
                                        config->alt_gyr_filter_type);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_ALT_FILTER_CONF, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get alternative configuration for output data rate, bandwidth, range and power state of the accelerometer
 */
int8_t bmi423_reg_get_alt_acc_conf(struct bmi423_alt_acc_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_ALT_ACC_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->alt_acc_odr = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR);
            config->alt_acc_range = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE);
            config->alt_acc_bw = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW);
            config->alt_acc_avg_num = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM);
            config->alt_acc_mode = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set alternative configuration for output data rate, bandwidth, range and power state of the accelerometer
 */
int8_t bmi423_reg_set_alt_acc_conf(const struct bmi423_alt_acc_conf *config, struct bmi423_dev *dev)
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
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_ODR, config->alt_acc_odr);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_RANGE, config->alt_acc_range);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_BW, config->alt_acc_bw);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_AVG_NUM, config->alt_acc_avg_num);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ALT_ACC_CONF_ALT_ACC_MODE, config->alt_acc_mode);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_ALT_ACC_CONF, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get alternative configuration for output data rate, bandwidth, range and power state of the gyroscope
 */
int8_t bmi423_reg_get_alt_gyr_conf(struct bmi423_alt_gyr_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_ALT_GYR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->alt_gyr_odr = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR);
            config->alt_gyr_range = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE);
            config->alt_gyr_bw = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW);
            config->alt_gyr_avg_num = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM);
            config->alt_gyr_mode = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set alternative configuration for output data rate, bandwidth, range and power state of the gyroscope
 */
int8_t bmi423_reg_set_alt_gyr_conf(const struct bmi423_alt_gyr_conf *config, struct bmi423_dev *dev)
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
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_ODR, config->alt_gyr_odr);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_RANGE, config->alt_gyr_range);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_BW, config->alt_gyr_bw);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_AVG_NUM, config->alt_gyr_avg_num);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ALT_GYR_CONF_ALT_GYR_MODE, config->alt_gyr_mode);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_ALT_GYR_CONF, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration for alternate configuration (OTP backed)
 */
int8_t bmi423_reg_get_alt_conf(struct bmi423_alt_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_ALT_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->alt_acc_en = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ALT_CONF_ALT_ACC_EN);
            config->alt_gyr_en = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_CONF_ALT_GYR_EN);
            config->alt_rst_conf_write_en = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_CONF_ALT_RST_CONF_WRITE_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration for alternate configuration (OTP backed)
 */
int8_t bmi423_reg_set_alt_conf(const struct bmi423_alt_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_ALT_CONF, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ALT_CONF_ALT_ACC_EN, config->alt_acc_en);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_ALT_CONF_ALT_GYR_EN, config->alt_gyr_en);
            reg_value = BMI423_SET_BITS(reg_value,
                                        BMI423_USR_ALT_CONF_ALT_RST_CONF_WRITE_EN,
                                        config->alt_rst_conf_write_en);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_ALT_CONF, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get status of alternate configuration
 *          Reports the active configuration for the accelerometer and gyroscope
 */
int8_t bmi423_reg_get_alt_status(struct bmi423_alt_status *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_ALT_STATUS, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->alt_acc_active = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ALT_STATUS_ALT_ACC_ACTIVE);
            config->alt_gyr_active = BMI423_GET_BITS(reg_value, BMI423_USR_ALT_STATUS_ALT_GYR_ACTIVE);
        }
    }

    return result;
}

/*!
 * @brief This API is to get selftest status / results
 */
int8_t bmi423_reg_get_selftest_status(struct bmi423_selftest_status *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_SELFTEST_STATUS, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->acc_st_status = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_SELFTEST_STATUS_ACC_ST_STATUS);
            config->gyr_st_status = BMI423_GET_BITS(reg_value, BMI423_USR_SELFTEST_STATUS_GYR_ST_STATUS);
        }
    }

    return result;
}

/*!
 * @brief This API is to get configuration option for acknowledgement in registers with clearable fields, for example status information
 */
int8_t bmi423_reg_get_hif_config(uint8_t *cor_config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == cor_config)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_HIF_CONFIG, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *cor_config = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_HIF_CONFIG_COR_CONFIG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration option for acknowledgement in registers with clearable fields, for example status information
 */
int8_t bmi423_reg_set_hif_config(const uint8_t cor_config, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_HIF_CONFIG, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_HIF_CONFIG_COR_CONFIG, cor_config);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_HIF_CONFIG, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get FIFO watermark level
 */
int8_t bmi423_reg_get_fifo_watermark(uint16_t *fifo_watermark, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == fifo_watermark)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_FIFO_WATERMARK, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *fifo_watermark = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FIFO_WATERMARK_FIFO_WATERMARK);
        }
    }

    return result;
}

/*!
 * @brief This API is to set FIFO watermark level
 */
int8_t bmi423_reg_set_fifo_watermark(const uint16_t fifo_watermark, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_FIFO_WATERMARK, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_FIFO_WATERMARK_FIFO_WATERMARK, fifo_watermark);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_FIFO_WATERMARK, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration of the FIFO data buffer behaviour
 */
int8_t bmi423_reg_get_fifo_conf(struct bmi423_fifo_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FIFO_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->fifo_stop_on_full = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FIFO_CONF_FIFO_STOP_ON_FULL);
            config->fifo_en = BMI423_GET_BITS(reg_value, BMI423_USR_FIFO_CONF_FIFO_EN);
            config->fifo_acc_en = BMI423_GET_BITS(reg_value, BMI423_USR_FIFO_CONF_FIFO_ACC_EN);
            config->fifo_gyr_en = BMI423_GET_BITS(reg_value, BMI423_USR_FIFO_CONF_FIFO_GYR_EN);
            config->fifo_temp_en = BMI423_GET_BITS(reg_value, BMI423_USR_FIFO_CONF_FIFO_TEMP_EN);
            config->fifo_sensor_time = BMI423_GET_BITS(reg_value, BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration of the FIFO data buffer behaviour
 */
int8_t bmi423_reg_set_fifo_conf(const struct bmi423_fifo_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FIFO_CONF, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_USR_FIFO_CONF_FIFO_STOP_ON_FULL,
                                              config->fifo_stop_on_full);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FIFO_CONF_FIFO_EN, config->fifo_en);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FIFO_CONF_FIFO_ACC_EN, config->fifo_acc_en);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FIFO_CONF_FIFO_GYR_EN, config->fifo_gyr_en);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FIFO_CONF_FIFO_TEMP_EN, config->fifo_temp_en);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME, config->fifo_sensor_time);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_FIFO_CONF, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control of the FIFO data buffer
 */
int8_t bmi423_reg_set_fifo_ctrl(const uint8_t fifo_flush, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_FIFO_CTRL_FIFO_FLUSH, fifo_flush);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_regs(BMI423_REG_USR_FIFO_CTRL, (const uint8_t *)data, sizeof(data), dev);

    return result;
}

/*!
 * @brief This API is to get configures the electrical behavior of the interrupt pins
 */
int8_t bmi423_reg_get_io_int_ctrl(struct bmi423_io_int_ctrl *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->int1_lvl = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_IO_INT_CTRL_INT1_LVL);
            config->int1_od = BMI423_GET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT1_OD);
            config->int1_output_en = BMI423_GET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT1_OUTPUT_EN);
            config->int2_lvl = BMI423_GET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT2_LVL);
            config->int2_od = BMI423_GET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT2_OD);
            config->int2_output_en = BMI423_GET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT2_OUTPUT_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configures the electrical behavior of the interrupt pins
 */
int8_t bmi423_reg_set_io_int_ctrl(const struct bmi423_io_int_ctrl *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_IO_INT_CTRL, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_IO_INT_CTRL_INT1_LVL, config->int1_lvl);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT1_OD, config->int1_od);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT1_OUTPUT_EN, config->int1_output_en);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT2_LVL, config->int2_lvl);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT2_OD, config->int2_od);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_IO_INT_CTRL_INT2_OUTPUT_EN, config->int2_output_en);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_IO_INT_CTRL, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get configuration register for INT1 and INT2.
 */
int8_t bmi423_reg_get_int_conf(struct bmi423_int_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_INT_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->int1_mode = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_INT_CONF_INT1_MODE);
            config->int2_mode = BMI423_GET_BITS(reg_value, BMI423_USR_INT_CONF_INT2_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration register for INT1 and INT2.
 */
int8_t bmi423_reg_set_int_conf(const struct bmi423_int_conf *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_INT_CONF, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_INT_CONF_INT1_MODE, config->int1_mode);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_CONF_INT2_MODE, config->int2_mode);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_INT_CONF, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get interrupt Mapping Register.
 */
int8_t bmi423_reg_get_int_map_hw(struct bmi423_int_map_hw *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_INT_MAP_HW, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->acc_drdy_int_map = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_INT_MAP_HW_ACC_DRDY_INT_MAP);
            config->gyr_drdy_int_map = BMI423_GET_BITS(reg_value, BMI423_USR_INT_MAP_HW_GYR_DRDY_INT_MAP);
            config->temp_drdy_int_map = BMI423_GET_BITS(reg_value, BMI423_USR_INT_MAP_HW_TEMP_DRDY_INT_MAP);
            config->fifo_wm_int_map = BMI423_GET_BITS(reg_value, BMI423_USR_INT_MAP_HW_FIFO_WM_INT_MAP);
            config->fifo_full_int_map = BMI423_GET_BITS(reg_value, BMI423_USR_INT_MAP_HW_FIFO_FULL_INT_MAP);
            config->lp_wup_int_map = BMI423_GET_BITS(reg_value, BMI423_USR_INT_MAP_HW_LP_WUP_INT_MAP);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt Mapping Register.
 */
int8_t bmi423_reg_set_int_map_hw(const struct bmi423_int_map_hw *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_INT_MAP_HW, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_USR_INT_MAP_HW_ACC_DRDY_INT_MAP,
                                              config->acc_drdy_int_map);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_MAP_HW_GYR_DRDY_INT_MAP, config->gyr_drdy_int_map);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_MAP_HW_TEMP_DRDY_INT_MAP, config->temp_drdy_int_map);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_MAP_HW_FIFO_WM_INT_MAP, config->fifo_wm_int_map);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_MAP_HW_FIFO_FULL_INT_MAP, config->fifo_full_int_map);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_MAP_HW_LP_WUP_INT_MAP, config->lp_wup_int_map);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_INT_MAP_HW, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get interrupt Mapping Register for outputs provided by the feature engine (’feat_eng’).
 */
int8_t bmi423_reg_get_int_map_feat_eng(struct bmi423_int_map_feat_eng *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_INT_MAP_FEAT_ENG, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->sd_scwm_sigmo_map = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_SD_SCWM_SIGMO_MAP);
            config->gen_int_map = BMI423_GET_BITS(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_GEN_INT_MAP);
            config->tap_int_map = BMI423_GET_BITS(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_TAP_INT_MAP);
            config->www_wgd_int_map = BMI423_GET_BITS(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_WWW_WGD_INT_MAP);
            config->act_change_map = BMI423_GET_BITS(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_ACT_CHANGE_MAP);
            config->vad_map = BMI423_GET_BITS(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_VAD_MAP);
            config->cmd_exe_map = BMI423_GET_BITS(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_CMD_EXE_MAP);
        }
    }

    return result;
}

/*!
 * @brief This API is to set interrupt Mapping Register for outputs provided by the feature engine (’feat_eng’).
 */
int8_t bmi423_reg_set_int_map_feat_eng(const struct bmi423_int_map_feat_eng *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_INT_MAP_FEAT_ENG, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_USR_INT_MAP_FEAT_ENG_SD_SCWM_SIGMO_MAP,
                                              config->sd_scwm_sigmo_map);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_GEN_INT_MAP, config->gen_int_map);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_TAP_INT_MAP, config->tap_int_map);
            reg_value =
                BMI423_SET_BITS(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_WWW_WGD_INT_MAP, config->www_wgd_int_map);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_ACT_CHANGE_MAP, config->act_change_map);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_VAD_MAP, config->vad_map);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_INT_MAP_FEAT_ENG_CMD_EXE_MAP, config->cmd_exe_map);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_INT_MAP_FEAT_ENG, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get low Power Wake Up Enable Register
 */
int8_t bmi423_reg_get_lpwup_en(struct bmi423_lpwup_en *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_LPWUP_EN, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->lpwup_x_en = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_LPWUP_EN_LPWUP_X_EN);
            config->lpwup_y_en = BMI423_GET_BITS(reg_value, BMI423_USR_LPWUP_EN_LPWUP_Y_EN);
            config->lpwup_z_en = BMI423_GET_BITS(reg_value, BMI423_USR_LPWUP_EN_LPWUP_Z_EN);
            config->lpwup_end_en = BMI423_GET_BITS(reg_value, BMI423_USR_LPWUP_EN_LPWUP_END_EN);
        }
    }

    return result;
}

/*!
 * @brief This API is to set low Power Wake Up Enable Register
 */
int8_t bmi423_reg_set_lpwup_en(const struct bmi423_lpwup_en *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_LPWUP_EN, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_LPWUP_EN_LPWUP_X_EN, config->lpwup_x_en);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LPWUP_EN_LPWUP_Y_EN, config->lpwup_y_en);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LPWUP_EN_LPWUP_Z_EN, config->lpwup_z_en);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LPWUP_EN_LPWUP_END_EN, config->lpwup_end_en);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_LPWUP_EN, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get low Power Wake Up Configuration Register
 */
int8_t bmi423_reg_get_lpwup_cfg(struct bmi423_lpwup_cfg *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_LPWUP_CFG, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->lpwup_ths = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_LPWUP_CFG_LPWUP_THS);
            config->lpwup_dur = BMI423_GET_BITS(reg_value, BMI423_USR_LPWUP_CFG_LPWUP_DUR);
        }
    }

    return result;
}

/*!
 * @brief This API is to set low Power Wake Up Configuration Register
 */
int8_t bmi423_reg_set_lpwup_cfg(const struct bmi423_lpwup_cfg *config, struct bmi423_dev *dev)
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
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_LPWUP_CFG_LPWUP_THS, config->lpwup_ths);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LPWUP_CFG_LPWUP_DUR, config->lpwup_dur);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_LPWUP_CFG, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get low Power Wake Up Status Register
 */
int8_t bmi423_reg_get_lpwup_status(struct bmi423_lpwup_status *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_LPWUP_STATUS, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->lpwup_x = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_LPWUP_STATUS_LPWUP_X);
            config->lpwup_y = BMI423_GET_BITS(reg_value, BMI423_USR_LPWUP_STATUS_LPWUP_Y);
            config->lpwup_z = BMI423_GET_BITS(reg_value, BMI423_USR_LPWUP_STATUS_LPWUP_Z);
            config->lpwup_end = BMI423_GET_BITS(reg_value, BMI423_USR_LPWUP_STATUS_LPWUP_END);
        }
    }

    return result;
}

/*!
 * @brief This API is to set low Power Wake Up Status Register
 */
int8_t bmi423_reg_clear_lpwup_status(const struct bmi423_lpwup_status *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_LPWUP_STATUS, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_LPWUP_STATUS_LPWUP_X, config->lpwup_x);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LPWUP_STATUS_LPWUP_Y, config->lpwup_y);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LPWUP_STATUS_LPWUP_Z, config->lpwup_z);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LPWUP_STATUS_LPWUP_END, config->lpwup_end);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_LPWUP_STATUS, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get global feature engine ('feat_eng') control register
 */
int8_t bmi423_reg_get_feat_eng_glob_ctrl(struct bmi423_feat_eng_glob_ctrl *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FEAT_ENG_GLOB_CTRL, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */

            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->feat_eng_mode = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FEAT_ENG_GLOB_CTRL_FEAT_ENG_MODE);
            config->wake_on_trig = BMI423_GET_BITS(reg_value, BMI423_USR_FEAT_ENG_GLOB_CTRL_WAKE_ON_TRIG);
        }
    }

    return result;
}

/*!
 * @brief This API is to set global feature engine ('feat_eng') control register
 */
int8_t bmi423_reg_set_feat_eng_glob_ctrl(const struct bmi423_feat_eng_glob_ctrl *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FEAT_ENG_GLOB_CTRL, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value,
                                              BMI423_USR_FEAT_ENG_GLOB_CTRL_FEAT_ENG_MODE,
                                              config->feat_eng_mode);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEAT_ENG_GLOB_CTRL_WAKE_ON_TRIG, config->wake_on_trig);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_FEAT_ENG_GLOB_CTRL, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to set control data exchange with the feature engine.
 */
int8_t bmi423_reg_set_feature_data_ctrl(const struct bmi423_feature_data_ctrl *config, struct bmi423_dev *dev)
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
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_FEATURE_DATA_CTRL_DATA_ADDR, config->data_addr);
        reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD, config->data_cmd);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_CTRL, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get feature engine ('feat_eng') Status Register.
 */
int8_t bmi423_reg_get_feat_eng_status(struct bmi423_feat_eng_status *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_FEAT_ENG_STATUS, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->feat_eng_halt = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_FEAT_ENG_STATUS_FEAT_ENG_HALT);
            config->feat_eng_rdy = BMI423_GET_BITS(reg_value, BMI423_USR_FEAT_ENG_STATUS_FEAT_ENG_RDY);
            config->feature_data_ready = BMI423_GET_BITS(reg_value, BMI423_USR_FEAT_ENG_STATUS_FEATURE_DATA_READY);
            config->feature_data_active = BMI423_GET_BITS(reg_value, BMI423_USR_FEAT_ENG_STATUS_FEATURE_DATA_ACTIVE);
            config->data_oob_err = BMI423_GET_BITS(reg_value, BMI423_USR_FEAT_ENG_STATUS_DATA_OOB_ERR);
        }
    }

    return result;
}

/*!
 * @brief This API is to get configuration register for the serial interface.
 */
int8_t bmi423_reg_get_io_if_conf(uint8_t *spi_mode, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == spi_mode)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_IF_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *spi_mode = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_IO_IF_CONF_SPI_MODE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration register for the serial interface.
 */
int8_t bmi423_reg_set_io_if_conf(const uint8_t spi_mode, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_IO_IF_CONF, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_IO_IF_CONF_SPI_MODE, spi_mode);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_IO_IF_CONF, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration register for the electrical characteristics of the pads
 */
int8_t bmi423_reg_get_io_pad_strength(struct bmi423_io_pad_strength *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_IO_PAD_STRENGTH, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->drv_str = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_IO_PAD_STRENGTH_DRV_STR);
            config->i2c_boost = BMI423_GET_BITS(reg_value, BMI423_USR_IO_PAD_STRENGTH_I2C_BOOST);
            config->if_proto_force = BMI423_GET_BITS(reg_value, BMI423_USR_IO_PAD_STRENGTH_IF_PROTO_FORCE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration register for the electrical characteristics of the pads
 */
int8_t bmi423_reg_set_io_pad_strength(const struct bmi423_io_pad_strength *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_IO_PAD_STRENGTH, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_IO_PAD_STRENGTH_DRV_STR, config->drv_str);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_IO_PAD_STRENGTH_I2C_BOOST, config->i2c_boost);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_IO_PAD_STRENGTH_IF_PROTO_FORCE, config->if_proto_force);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_IO_PAD_STRENGTH, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get ODR Deviation Trim Register
 */
int8_t bmi423_reg_get_io_odr_deviation(uint8_t *odr_deviation, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == odr_deviation)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_IO_ODR_DEVIATION, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *odr_deviation = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_IO_ODR_DEVIATION_ODR_DEVIATION);
        }
    }

    return result;
}

/*!
 * @brief This API is to get reports sensor error conditions
 */
int8_t bmi423_reg_get_leg_err_reg(struct bmi423_leg_err_reg *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_LEG_ERR_REG, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->leg_fatal_err = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_LEG_ERR_REG_LEG_FATAL_ERR);
            config->leg_gyr_err = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_GYR_ERR);
            config->leg_nvm_prog_err = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_NVM_PROG_ERR);
            config->leg_acc_conf_err = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_ACC_CONF_ERR);
            config->leg_gyr_conf_err = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_GYR_CONF_ERR);
            config->leg_i3c_te0_err = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_I3C_TE0_ERR);
            config->leg_i3c_te1_err = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_I3C_TE1_ERR);
            config->leg_i3c_te2_err = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_I3C_TE2_ERR);
            config->leg_i3c_te3_err = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_I3C_TE3_ERR);
            config->leg_i3c_te4_err = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_I3C_TE4_ERR);
            config->leg_i3c_te5_err = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_I3C_TE5_ERR);
        }
    }

    return result;
}

/*!
 * @brief This API is to set reports sensor error conditions
 */
int8_t bmi423_reg_clear_leg_err_reg(const struct bmi423_leg_err_reg *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_LEG_ERR_REG, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_I3C_TE0_ERR, config->leg_i3c_te0_err);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_I3C_TE1_ERR, config->leg_i3c_te1_err);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_I3C_TE2_ERR, config->leg_i3c_te2_err);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_I3C_TE3_ERR, config->leg_i3c_te3_err);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_I3C_TE4_ERR, config->leg_i3c_te4_err);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LEG_ERR_REG_LEG_I3C_TE5_ERR, config->leg_i3c_te5_err);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_LEG_ERR_REG, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get sensor status flags  for 16bit representation
 */
int8_t bmi423_reg_get_leg_status(struct bmi423_leg_status *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_LEG_STATUS, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->leg_cmd_rdy = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_STATUS_LEG_CMD_RDY);
            config->leg_drdy_gyr = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_STATUS_LEG_DRDY_GYR);
            config->leg_drdy_acc = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_STATUS_LEG_DRDY_ACC);
            config->leg_por_detected = BMI423_GET_BITS(reg_value, BMI423_USR_LEG_STATUS_LEG_POR_DETECTED);
        }
    }

    return result;
}

/*!
 * @brief This API is to set sensor status flags  for 16bit representation
 */
int8_t bmi423_reg_clear_leg_status(const struct bmi423_leg_status *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_LEG_STATUS, (uint8_t *)&reg_value, sizeof(reg_value), dev);
        if (BMI423_OK == result)
        {
            /* Bring up the register value to be set, as per the input details */
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LEG_STATUS_LEG_DRDY_GYR, config->leg_drdy_gyr);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LEG_STATUS_LEG_DRDY_ACC, config->leg_drdy_acc);
            reg_value = BMI423_SET_BITS(reg_value, BMI423_USR_LEG_STATUS_LEG_POR_DETECTED, config->leg_por_detected);

            data[1] = (uint8_t)(reg_value >> 8);
            data[0] = (uint8_t)reg_value;
            result = bmi423_set_regs(BMI423_REG_USR_LEG_STATUS, (const uint8_t *)data, sizeof(data), dev);
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration sample, X axis for 16bit representation
 */
int8_t bmi423_reg_get_leg_acc_data_x(uint16_t *leg_acc_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == leg_acc_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_ACC_DATA_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *leg_acc_x = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_LEG_ACC_DATA_X_LEG_ACC_X);
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration sample, Y axis for 16bit representation
 */
int8_t bmi423_reg_get_leg_acc_data_y(uint16_t *leg_acc_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == leg_acc_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_ACC_DATA_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *leg_acc_y = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_LEG_ACC_DATA_Y_LEG_ACC_Y);
        }
    }

    return result;
}

/*!
 * @brief This API is to get acceleration sample, Z axis for 16bit representation
 */
int8_t bmi423_reg_get_leg_acc_data_z(uint16_t *leg_acc_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == leg_acc_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_ACC_DATA_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *leg_acc_z = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_LEG_ACC_DATA_Z_LEG_ACC_Z);
        }
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope sample, X axis for 16bit representation
 */
int8_t bmi423_reg_get_leg_gyr_data_x(uint16_t *leg_gyr_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == leg_gyr_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_GYR_DATA_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *leg_gyr_x = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_LEG_GYR_DATA_X_LEG_GYR_X);
        }
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope sample, Y axis for 16bit representation
 */
int8_t bmi423_reg_get_leg_gyr_data_y(uint16_t *leg_gyr_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == leg_gyr_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_GYR_DATA_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *leg_gyr_y = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_LEG_GYR_DATA_Y_LEG_GYR_Y);
        }
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope sample, Z axis for 16bit representation
 */
int8_t bmi423_reg_get_leg_gyr_data_z(uint16_t *leg_gyr_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == leg_gyr_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_GYR_DATA_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *leg_gyr_z = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_LEG_GYR_DATA_Z_LEG_GYR_Z);
        }
    }

    return result;
}

/*!
 * @brief This API is to get temperature read-out register for 16bit representation
 */
int8_t bmi423_reg_get_leg_temp_data(uint16_t *leg_temperature, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == leg_temperature)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_TEMP_DATA, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *leg_temperature = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_LEG_TEMP_DATA_LEG_TEMPERATURE);
        }
    }

    return result;
}

/*!
 * @brief This API is to get sensor time, least significant word (15:0) for 16bit representation
 */
int8_t bmi423_reg_get_leg_sensortime_data_lsb(uint16_t *leg_sensortime_15_0, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == leg_sensortime_15_0)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_SENSORTIME_DATA_LSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *leg_sensortime_15_0 = BMI423_GET_BITS_POS_0(reg_value,
                                                         BMI423_USR_LEG_SENSORTIME_DATA_LSB_LEG_SENSORTIME_15_0);
        }
    }

    return result;
}

/*!
 * @brief This API is to get sensor time, most significant word (23:16) for 16bit representation
 */
int8_t bmi423_reg_get_leg_sensortime_data_msb(uint8_t *leg_sensortime_23_16, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == leg_sensortime_23_16)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEG_SENSORTIME_DATA_MSB, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *leg_sensortime_23_16 = BMI423_GET_BITS_POS_0(reg_value,
                                                          BMI423_USR_LEG_SENSORTIME_DATA_MSB_LEG_SENSORTIME_23_16);
        }
    }

    return result;
}

/*!
 * @brief This API is to get saturation flags for each sensor and axis
 */
int8_t bmi423_reg_get_sat_flags(struct bmi423_sat_flags *config, struct bmi423_dev *dev)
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
        result = bmi423_get_regs(BMI423_REG_USR_SAT_FLAGS, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            config->satf_acc_x = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_SAT_FLAGS_SATF_ACC_X);
            config->satf_acc_y = BMI423_GET_BITS(reg_value, BMI423_USR_SAT_FLAGS_SATF_ACC_Y);
            config->satf_acc_z = BMI423_GET_BITS(reg_value, BMI423_USR_SAT_FLAGS_SATF_ACC_Z);
            config->satf_gyr_x = BMI423_GET_BITS(reg_value, BMI423_USR_SAT_FLAGS_SATF_GYR_X);
            config->satf_gyr_y = BMI423_GET_BITS(reg_value, BMI423_USR_SAT_FLAGS_SATF_GYR_Y);
            config->satf_gyr_z = BMI423_GET_BITS(reg_value, BMI423_USR_SAT_FLAGS_SATF_GYR_Z);
        }
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope sensitivity re-scale register - Axis X. Persistent value after NVM programming.
 */
int8_t bmi423_reg_get_gyr_gain_x(int8_t *gyr_gain_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gyr_gain_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gyr_gain_x = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_GAIN_X_GYR_GAIN_X);
        }
    }

    return result;
}

/*!
 * @brief This API is to set gyroscope sensitivity re-scale register - Axis X. Persistent value after NVM programming.
 */
int8_t bmi423_reg_set_gyr_gain_x(const int8_t gyr_gain_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_X, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_GYR_GAIN_X_GYR_GAIN_X, gyr_gain_x);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_GYR_GAIN_X, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope sensitivity re-scale register - Axis Y. Persistent value after NVM programming.
 */
int8_t bmi423_reg_get_gyr_gain_y(int8_t *gyr_gain_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gyr_gain_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gyr_gain_y = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_GAIN_Y_GYR_GAIN_Y);
        }
    }

    return result;
}

/*!
 * @brief This API is to set gyroscope sensitivity re-scale register - Axis Y. Persistent value after NVM programming.
 */
int8_t bmi423_reg_set_gyr_gain_y(const int8_t gyr_gain_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_Y, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_GYR_GAIN_Y_GYR_GAIN_Y, gyr_gain_y);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_GYR_GAIN_Y, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope sensitivity re-scale register - Axis Z. Persistent value after NVM programming.
 */
int8_t bmi423_reg_get_gyr_gain_z(int8_t *gyr_gain_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gyr_gain_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gyr_gain_z = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_GAIN_Z_GYR_GAIN_Z);
        }
    }

    return result;
}

/*!
 * @brief This API is to set gyroscope sensitivity re-scale register - Axis Z. Persistent value after NVM programming.
 */
int8_t bmi423_reg_set_gyr_gain_z(const int8_t gyr_gain_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_GYR_GAIN_Z, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_GYR_GAIN_Z_GYR_GAIN_Z, gyr_gain_z);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_GYR_GAIN_Z, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer sensitivity re-scale register - Axis X
 */
int8_t bmi423_reg_get_acc_gain_x(int8_t *acc_gain_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_gain_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_gain_x = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_GAIN_X_ACC_GAIN_X);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer sensitivity re-scale register - Axis X
 */
int8_t bmi423_reg_set_acc_gain_x(const int8_t acc_gain_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_X, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ACC_GAIN_X_ACC_GAIN_X, acc_gain_x);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_ACC_GAIN_X, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer sensitivity re-scale register - Axis Y
 */
int8_t bmi423_reg_get_acc_gain_y(int8_t *acc_gain_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_gain_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_gain_y = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_GAIN_Y_ACC_GAIN_Y);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer sensitivity re-scale register - Axis Y
 */
int8_t bmi423_reg_set_acc_gain_y(const int8_t acc_gain_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_Y, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ACC_GAIN_Y_ACC_GAIN_Y, acc_gain_y);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_ACC_GAIN_Y, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer sensitivity re-scale register - Axis Z
 */
int8_t bmi423_reg_get_acc_gain_z(int8_t *acc_gain_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_gain_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_gain_z = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_GAIN_Z_ACC_GAIN_Z);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer sensitivity re-scale register - Axis Z
 */
int8_t bmi423_reg_set_acc_gain_z(const int8_t acc_gain_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_ACC_GAIN_Z, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ACC_GAIN_Z_ACC_GAIN_Z, acc_gain_z);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_ACC_GAIN_Z, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope offset compensation register - Axis X. Persistent value after NVM programming.
 */
int8_t bmi423_reg_get_gyr_offs_x(int8_t *gyr_offs_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gyr_offs_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gyr_offs_x = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_OFFS_X_GYR_OFFS_X);
        }
    }

    return result;
}

/*!
 * @brief This API is to set gyroscope offset compensation register - Axis X. Persistent value after NVM programming.
 */
int8_t bmi423_reg_set_gyr_offs_x(const int8_t gyr_offs_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_X, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_GYR_OFFS_X_GYR_OFFS_X, gyr_offs_x);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_GYR_OFFS_X, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope offset compensation register - Axis Y. Persistent value after NVM programming.
 */
int8_t bmi423_reg_get_gyr_offs_y(int8_t *gyr_offs_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gyr_offs_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gyr_offs_y = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_OFFS_Y_GYR_OFFS_Y);
        }
    }

    return result;
}

/*!
 * @brief This API is to set gyroscope offset compensation register - Axis Y. Persistent value after NVM programming.
 */
int8_t bmi423_reg_set_gyr_offs_y(const int8_t gyr_offs_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_Y, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_GYR_OFFS_Y_GYR_OFFS_Y, gyr_offs_y);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_GYR_OFFS_Y, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get gyroscope offset compensation register - Axis Z. Persistent value after NVM programming.
 */
int8_t bmi423_reg_get_gyr_offs_z(int8_t *gyr_offs_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == gyr_offs_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *gyr_offs_z = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_GYR_OFFS_Z_GYR_OFFS_Z);
        }
    }

    return result;
}

/*!
 * @brief This API is to set gyroscope offset compensation register - Axis Z. Persistent value after NVM programming.
 */
int8_t bmi423_reg_set_gyr_offs_z(const int8_t gyr_offs_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_GYR_OFFS_Z, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_GYR_OFFS_Z_GYR_OFFS_Z, gyr_offs_z);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_GYR_OFFS_Z, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset compensation register for 32G range - Axis X. Persistent value after NVM programming.
 */
int8_t bmi423_reg_get_acc_offs_32g_x(int8_t *acc_offs_32g_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_offs_32g_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_offs_32g_x = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_OFFS_32G_X_ACC_OFFS_32G_X);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset compensation register for 32G range - Axis X. Persistent value after NVM programming.
 */
int8_t bmi423_reg_set_acc_offs_32g_x(const int8_t acc_offs_32g_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_X, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ACC_OFFS_32G_X_ACC_OFFS_32G_X, acc_offs_32g_x);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_32G_X, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset compensation register for 32G range - Axis Y. Persistent value after NVM programming.
 */
int8_t bmi423_reg_get_acc_offs_32g_y(int8_t *acc_offs_32g_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_offs_32g_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_offs_32g_y = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_OFFS_32G_Y_ACC_OFFS_32G_Y);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset compensation register for 32G range - Axis Y. Persistent value after NVM programming.
 */
int8_t bmi423_reg_set_acc_offs_32g_y(const int8_t acc_offs_32g_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_Y, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ACC_OFFS_32G_Y_ACC_OFFS_32G_Y, acc_offs_32g_y);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_32G_Y, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset compensation register for 32G range - Axis Z. Persistent value after NVM programming.
 */
int8_t bmi423_reg_get_acc_offs_32g_z(int8_t *acc_offs_32g_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_offs_32g_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_offs_32g_z = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_OFFS_32G_Z_ACC_OFFS_32G_Z);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset compensation register for 32G range - Axis Z. Persistent value after NVM programming.
 */
int8_t bmi423_reg_set_acc_offs_32g_z(const int8_t acc_offs_32g_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_32G_Z, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ACC_OFFS_32G_Z_ACC_OFFS_32G_Z, acc_offs_32g_z);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_32G_Z, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset compensation register for 8G range - Axis X. Persistent value after NVM programming.
 */
int8_t bmi423_reg_get_acc_offs_8g_x(int8_t *acc_offs_8g_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_offs_8g_x)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_X, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_offs_8g_x = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_OFFS_8G_X_ACC_OFFS_8G_X);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset compensation register for 8G range - Axis X. Persistent value after NVM programming.
 */
int8_t bmi423_reg_set_acc_offs_8g_x(const int8_t acc_offs_8g_x, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_X, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ACC_OFFS_8G_X_ACC_OFFS_8G_X, acc_offs_8g_x);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_8G_X, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset compensation register for 8G range - Axis Y. Persistent value after NVM programming.
 */
int8_t bmi423_reg_get_acc_offs_8g_y(int8_t *acc_offs_8g_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_offs_8g_y)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_Y, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_offs_8g_y = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_OFFS_8G_Y_ACC_OFFS_8G_Y);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset compensation register for 8G range - Axis Y. Persistent value after NVM programming.
 */
int8_t bmi423_reg_set_acc_offs_8g_y(const int8_t acc_offs_8g_y, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_Y, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ACC_OFFS_8G_Y_ACC_OFFS_8G_Y, acc_offs_8g_y);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_8G_Y, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get accelerometer offset compensation register for 8G range - Axis Z. Persistent value after NVM programming.
 */
int8_t bmi423_reg_get_acc_offs_8g_z(int8_t *acc_offs_8g_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == acc_offs_8g_z)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_Z, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *acc_offs_8g_z = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_ACC_OFFS_8G_Z_ACC_OFFS_8G_Z);
        }
    }

    return result;
}

/*!
 * @brief This API is to set accelerometer offset compensation register for 8G range - Axis Z. Persistent value after NVM programming.
 */
int8_t bmi423_reg_set_acc_offs_8g_z(const int8_t acc_offs_8g_z, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_ACC_OFFS_8G_Z, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_ACC_OFFS_8G_Z_ACC_OFFS_8G_Z, acc_offs_8g_z);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_ACC_OFFS_8G_Z, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get configuration register for output data bit-width
 */
int8_t bmi423_reg_get_legacy_conf(uint8_t *legacy_range_conf, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == legacy_range_conf)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_LEGACY_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *legacy_range_conf = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_LEGACY_CONF_LEGACY_RANGE_CONF);
        }
    }

    return result;
}

/*!
 * @brief This API is to set configuration register for output data bit-width
 */
int8_t bmi423_reg_set_legacy_conf(const uint8_t legacy_range_conf, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_LEGACY_CONF, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_LEGACY_CONF_LEGACY_RANGE_CONF, legacy_range_conf);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_LEGACY_CONF, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to get power mode configuration register
 */
int8_t bmi423_reg_get_pwr_conf(uint8_t *adv_power_save, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to carry the register value */
    uint16_t reg_value = 0;

    if (NULL == adv_power_save)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        result = bmi423_get_regs(BMI423_REG_USR_PWR_CONF, (uint8_t *)data, sizeof(data), dev);
        if (BMI423_OK == result)
        {
            /* Parse needed details from received serial data */
            reg_value = ((uint16_t)data[1] << 8) | ((uint16_t)data[0]);
            *adv_power_save = BMI423_GET_BITS_POS_0(reg_value, BMI423_USR_PWR_CONF_ADV_POWER_SAVE);
        }
    }

    return result;
}

/*!
 * @brief This API is to set power mode configuration register
 */
int8_t bmi423_reg_set_pwr_conf(const uint8_t adv_power_save, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Perform read-modify-write operation */
    result = bmi423_get_regs(BMI423_REG_USR_PWR_CONF, (uint8_t *)&reg_value, sizeof(reg_value), dev);
    if (BMI423_OK == result)
    {
        /* Bring up the register value to be set, as per the input details */
        reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_PWR_CONF_ADV_POWER_SAVE, adv_power_save);

        data[1] = (uint8_t)(reg_value >> 8);
        data[0] = (uint8_t)reg_value;
        result = bmi423_set_regs(BMI423_REG_USR_PWR_CONF, (const uint8_t *)data, sizeof(data), dev);
    }

    return result;
}

/*!
 * @brief This API is to set command Register
 */
int8_t bmi423_reg_set_cmd(const uint16_t cmd, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to hold the serialized data to be send to sensor */
    uint8_t data[2] = { 0 };

    /* Temporary variable to store the register value to be set */
    uint16_t reg_value = 0;

    /* Bring up the register value to be set, as per the input details */
    reg_value = BMI423_SET_BITS_POS_0(reg_value, BMI423_USR_CMD_CMD, cmd);

    data[1] = (uint8_t)(reg_value >> 8);
    data[0] = (uint8_t)reg_value;
    result = bmi423_set_regs(BMI423_REG_USR_CMD, (const uint8_t *)data, sizeof(data), dev);

    return result;
}
