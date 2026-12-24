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
* @file       bmi423_common.c
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
*
*/

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#include "bmi423_defs.h"
#include "bmi423_common.h"
#include "bmi423_reg.h"

/******************************************************************************/
/*********************** Static function declarations *************************/
/******************************************************************************/

/*!
 * @brief Internal API to verify the validity of the primary device handle which
 *        is passed as argument.
 *
 * @param[in] dev : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 * @retval BMI423_OK -> device handle is valid
 * @retval BMI423_E_NULL_PTR -> Null pointer error
 */
static int8_t verify_handle(const struct bmi423_dev *dev);

/******************************************************************************/
/*********************** Common function definitions **************************/
/******************************************************************************/

/*!
  * @brief This API is the entry point for bmi423 sensor.
  * Initializes BMI423 sensor.
  * This API reads the chip-id of the sensor which is the first step to
  * verify the sensor and also it configures the read mechanism of SPI and
  * I2C interface.
  */
int8_t bmi423_init(struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Variable to store data read from the device. */
    uint16_t data;

    /* Null pointer check */
    result = verify_handle(dev);
    if (BMI423_OK == result)
    {
        dev->chip_id = 0;

        /* Assign dummy bytes */
        dev->dummy_byte = BMI423_SPI_I2C_DUMMY_BYTE;

        /* Dummy read operation */
        result = bmi423_get_regs(BMI423_REG_USR_CHIP_ID, (uint8_t *)&data, 2, dev);
        if (BMI423_OK != result)
        {
            return result;
        }

        result = bmi423_get_regs(BMI423_REG_USR_CHIP_ID, (uint8_t *)&data, 2, dev);
        if (BMI423_OK == result)
        {
            if (data == BMI423_CHIP_ID)
            {
                dev->chip_id = data;
            }
            else
            {
                result = BMI423_E_DEV_NOT_FOUND;
            }
        }
    }

    return result;
}

/*!
 * @brief This API reads the data from the given register address of bmi423
 *        sensor.
 */
int8_t bmi423_get_regs(uint8_t addr, uint8_t *data, uint32_t len, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Temporary buffer to receive the serial data from sensor */
    uint8_t temp_buf[BMI423_MAX_BUFFER_SIZE] = { 0 };

    /* Number of bytes to be copied from temp_buf to data */
    uint32_t bytes_to_copy = len;

    result = verify_handle(dev);
    if ((BMI423_OK == result) && ((len + (uint32_t)dev->dummy_byte) > (uint32_t)BMI423_MAX_BUFFER_SIZE))
    {
        result = BMI423_E_INVALID_LENGTH;
    }

    if ((BMI423_OK == result) && (NULL == data))
    {
        result = BMI423_E_NULL_PTR;
    }

    if (BMI423_OK == result)
    {
        /* Configuring register address for SPI Interface */
        if (BMI423_SPI_INTF == dev->intf)
        {
            addr = addr | BMI423_SPI_RD_MASK;
        }

        dev->intf_rslt = dev->bus_read(addr, temp_buf, (len + dev->dummy_byte), dev->intf_ptr);
        if (BMI423_INTF_RET_SUCCESS != dev->intf_rslt)
        {
            result = BMI423_E_COM_FAIL;
        }
    }

    if (BMI423_OK == result && data != NULL)
    {
        while (bytes_to_copy--)
        {
            data[bytes_to_copy] = temp_buf[bytes_to_copy + dev->dummy_byte];
        }
    }

    return result;
}

/*!
 * @brief This API writes data to the given register address of bmi423 sensor.
 */
int8_t bmi423_set_regs(uint8_t addr, const uint8_t *data, uint32_t len, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    result = verify_handle(dev);
    if ((BMI423_OK == result) && (NULL == data))
    {
        result = BMI423_E_NULL_PTR;
    }

    if (BMI423_OK == result)
    {
        /* Configuring register address for SPI Interface */
        if (BMI423_SPI_INTF == dev->intf)
        {
            addr = (addr & BMI423_SPI_WR_MASK);
            dev->delay_us(2, dev->intf_ptr);
        }

        dev->intf_rslt = dev->bus_write(addr, data, len, dev->intf_ptr);
        if (BMI423_INTF_RET_SUCCESS != dev->intf_rslt)
        {
            result = BMI423_E_COM_FAIL;
        }
    }

    return result;
}

/*!
 * @brief API to read the error register and check for errors.
 *
 * @param[in] dev : Pointer to bmi423_dev structure.
 *
 * @return Result of API execution status.
 */
int8_t bmi423_check_config_error(struct bmi423_dev *dev)
{
    int8_t rslt = BMI423_OK;
    struct bmi423_err_reg err_reg;

    rslt = bmi423_reg_get_err_reg(&err_reg, dev);
    if (rslt != BMI423_OK)
    {
        return rslt;
    }

    if (err_reg.acc_conf_err)
    {
        return BMI423_E_ACCEL_CONFIG_ERR;
    }

    if (err_reg.gyr_conf_err)
    {
        return BMI423_E_GYRO_CONFIG_ERR;
    }

    if (err_reg.nvm_prog_err)
    {
        return BMI423_E_NVM_CONFIG_ERR;
    }

    if (err_reg.fatal_err)
    {
        return BMI423_E_FATAL_ERR;
    }

    return rslt;
}

/*!
 * @brief This API deinitializes the bmi423 sensor.
 * It performs a soft reset of the sensor to restore it to default configuration.
 */

int8_t bmi423_deinit(struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    /* Soft reset command */
    uint16_t cmd = BMI423_USR_CMD_CMD_SOFTRESET;

    result = verify_handle(dev);

    if (BMI423_OK == result)
    {
        /* Soft reset the sensor to restore it to default configuration */
        result = bmi423_reg_set_cmd(cmd, dev);
    }

    return result;
}

/******************************************************************************/
/*********************** function definitions **************************/
/******************************************************************************/
static int8_t verify_handle(const struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result = BMI423_E_NULL_PTR;

    if (NULL != dev)
    {
        if ((NULL != dev->bus_read) && (NULL != dev->bus_write) && (NULL != dev->delay_us))
        {
            result = BMI423_OK;
        }
    }

    return result;
}
