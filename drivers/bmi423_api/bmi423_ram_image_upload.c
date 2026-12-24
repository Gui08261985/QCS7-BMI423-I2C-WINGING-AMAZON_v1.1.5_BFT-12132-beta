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
* @file       bmi423_ram_image_upload.c
* @date       2026-09-11
* @version    V2.9.0
 *
 */

/***************************** HEADER FILES *******************************/

#include "bmi423_ram_image_upload.h"

/******************* STATIC FUNCTION DECLARATION ***************************/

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

/*!
 * @brief Loads the configuration array into the device using DMA.
 *
 * @param[in] config_array Pointer to the configuration array.
 * @param[in] config_size  Size of the configuration array.
 * @param[in] dev          Device handle.
 * @return Status of operation.
 */
static int8_t load_config_array(const uint8_t *config_array, uint16_t config_size, struct bmi423_dev *dev);

/*!
 * @brief Writes the configuration array to the device and reads back the version.
 *
 * @param[in] dev Device handle.
 * @return Status of operation.
 */
static int8_t write_config_array(const uint8_t *config_array, uint32_t config_size, struct bmi423_dev *dev);

/******************************************************************************/
/*********************** Common function definitions **************************/
/******************************************************************************/

/*
 * @brief Uploads a RAM patch and boots the feature engine.
 */
int8_t bmi423_upload_ram_patch(const uint8_t *config_array, uint32_t config_size, struct bmi423_dev *dev)
{
    /* Variable to hold function execution status */
    int8_t result;

    /* Variable to hold the feature-engine sequence data */
    uint8_t data[2] = { 0x02, 0x00 };

    /* Variable to hold the DMA transaction */
    uint16_t dma_transaction = 0;

    /* Variable to hold the feature io sync */
    uint8_t feature_io_sync = 1;

    /* Variable to hold the LSB/MSB of DMA transaction */
    uint8_t dma_data[2] = { 0 };

    /* Structure instance to hold the feature engine global control settings */
    struct bmi423_feat_eng_glob_ctrl feat_eng_glob_ctrl = { 0 };

    /* Null pointer check for device handle and configuration array */
    if ((dev == NULL) || (config_array == NULL) || (config_size == 0))
    {
        result = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Null pointer check for device handle */
        result = verify_handle(dev);

        /* Result check for verify handle */
        if (BMI423_OK == result)
        {
            /*! Load the update value into the register [REG: 0x20] */
            result = bmi423_set_regs(BMI423_REG_USR_FEATURE_IO_1, data, 2, dev);
        }

        /* Result check for feat_io_1 data write */
        if (BMI423_OK == result)
        {
            /*! NOTE: To Apply modifications made in feature engine IO registers set feature_io_sync to 1*/
            /*! Set the feature IO sync [REG: 0x22] */
            result = bmi423_reg_clear_feat_eng_sync(feature_io_sync, dev);
        }

        if (BMI423_OK == result)
        {
            /* Set the feature engine into the data-ready mode used for patch upload. */
            feat_eng_glob_ctrl.feat_eng_mode = BMI423_USR_FEAT_ENG_GLOB_CTRL_FEAT_ENG_MODE_FEAT_DATA_RDY;

            /*! Load the update value into the register [REG: 0x3A] */
            result = bmi423_reg_set_feat_eng_glob_ctrl(&feat_eng_glob_ctrl, dev);
        }

        if (BMI423_OK == result)
        {
            /* Delay before starting the DMA transaction */
            dev->delay_us(BMI423_RAM_IMAGE_UPLOAD_DELAY_US, dev->intf_ptr);

            /* Build the dma transaction to set into the feature data control register */
            dma_transaction =
                ((BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD_INIT_FEAT_DATA_WRITE << BMI423_USR_MCU_DMA_CTRL_DMA_CMD_SHIFT));

            /* Split the 16-bit DMA transaction into two 8-bit values for writing to the control register. */
            dma_data[0] = (uint8_t)(dma_transaction & 0xFF);
            dma_data[1] = (uint8_t)((dma_transaction >> 8) & 0xFF);

            /*! Load the DMA transaction into the feature data control register [REG: 0x3B] */
            result = bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_CTRL, dma_data, 2, dev);
        }

        if (BMI423_OK == result)
        {
            /* Write the configuration array */
            result = write_config_array(config_array, config_size, dev);
        }
    }

    return result;
}

/**************************** STATIC FUNCTION DEFINITIONS ***************************/

static int8_t verify_handle(const struct bmi423_dev *dev)
{
    /* Variable to hold function execution status */
    int8_t result = BMI423_E_NULL_PTR;

    /* Null pointer check for dev */
    if (NULL != dev)
    {
        /* Null pointer check for bus and delay */
        if ((NULL != dev->bus_read) && (NULL != dev->bus_write) && (NULL != dev->delay_us))
        {
            result = BMI423_OK;
        }
    }

    return result;
}

/*!
 * @brief This internal API writes config array.
 */
static int8_t load_config_array(const uint8_t *config_array, uint16_t config_size, struct bmi423_dev *dev)
{
    /* Variable to hold function execution status */
    int8_t result = BMI423_OK;

    /* Variable to hold the current byte index */
    uint16_t indx = 0;

    /* Variable to hold the remaining bytes */
    uint8_t remain = (uint8_t)((config_size - BMI423_CONFIG_ARRAY_DATA_START_ADDR) % dev->read_write_len);

    /* Variable to hold the balance bytes */
    uint16_t bal_byte = 0;

    /* Variable to hold the temporary transfer length */
    uint16_t read_write_len = 0;

    /* If the image size aligns with the transfer length, send it in uniform chunks. */
    if (!remain)
    {
        for (indx = 0; indx < config_size; indx += dev->read_write_len)
        {
            /*! Load the configuration array data into the register [REG: 0x3C]*/
            result = bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_TX, &config_array[indx], (dev->read_write_len), dev);
            if (BMI423_OK != result)
            {
                break;
            }
        }
    }
    else
    {
        /* Split the image into a full-chunk portion and a tail portion. */
        bal_byte = (uint16_t)config_size - (uint16_t)remain;

        /* Write the configuration file for the balance bytes */
        for (indx = 0; indx < bal_byte; indx += dev->read_write_len)
        {
            /*! Load the configuration array data into the register [REG: 0x3C]*/
            result = bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_TX, &config_array[indx], dev->read_write_len, dev);
            if (BMI423_OK != result)
            {
                break;
            }
        }

        /* Check the result of the previous writes */
        if (BMI423_OK == result)
        {
            /* Update length in a temporary variable */
            read_write_len = dev->read_write_len;

            /* Write the remaining bytes in bytes length */
            dev->read_write_len = remain;

            /* Write the configuration file for the remaining bytes */
            for (indx = bal_byte; indx < config_size; indx += dev->read_write_len)
            {
                /*! Load the configuration array data into the register [REG: 0x3C]*/
                result = bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_TX, &config_array[indx], dev->read_write_len, dev);
                if (BMI423_OK != result)
                {
                    break;
                }
            }

            /* Restore the user set length back from the temporary variable */
            dev->read_write_len = read_write_len;
        }
    }

    return result;
}

/*!
 * @brief Writes the configuration array to the device and reads back the version.
 */
static int8_t write_config_array(const uint8_t *config_array, uint32_t config_size, struct bmi423_dev *dev)
{
    /* Variable to hold function execution status */
    int8_t result = BMI423_OK;

    /* Variable to hold the DMA transaction */
    uint16_t dma_transaction = 0;

    /* Load the config array */
    result = load_config_array((const uint8_t *)config_array, config_size, dev);
    if (BMI423_OK == result)
    {
        /* Terminate DMA transaction */
        dma_transaction = (BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD_TERMINATE << BMI423_USR_MCU_DMA_CTRL_DMA_CMD_SHIFT);

        /*! Load the updated dma transaction data into the register [REG: 0x3B]*/
        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_CTRL,
                                 (uint8_t *)&dma_transaction,
                                 sizeof(dma_transaction),
                                 dev);
    }

    return result;
}
