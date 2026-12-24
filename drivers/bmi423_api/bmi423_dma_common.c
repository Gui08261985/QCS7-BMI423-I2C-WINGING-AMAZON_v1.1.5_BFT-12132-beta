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
* @file       bmi423_dma_common.c
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
 *
 */

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#include "bmi423_defs.h"
#include "bmi423_dma_common.h"
#include "bmi423_reg.h"

#include <stdlib.h>

/******************************************************************************/
/*********************** Common function definitions **************************/
/******************************************************************************/

/*!
 * @brief This API reads the data from the given register address of bmi423
 *        sensor using DMA.
 */
int8_t bmi423_get_dma_regs(uint16_t addr, uint8_t *data, uint32_t len, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    uint16_t dma_transaction;

    /* Initialize DMA transaction */
    dma_transaction =
        ((BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD_INIT_FEAT_DATA_READ << BMI423_USR_MCU_DMA_CTRL_DMA_CMD_SHIFT) +
         (addr & 0x3FFF));
    result =
        bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_CTRL, (uint8_t *)&dma_transaction, sizeof(dma_transaction), dev);

    if (BMI423_OK == result)
    {

        result = bmi423_get_regs(BMI423_REG_USR_FEATURE_DATA_RX, data, len, dev);
        if (BMI423_OK == result)
        {

            /* Terminate DMA transaction */
            dma_transaction =
                (BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD_TERMINATE << BMI423_USR_MCU_DMA_CTRL_DMA_CMD_SHIFT);
            result =
                bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_CTRL, (uint8_t *)&dma_transaction, sizeof(dma_transaction),
                                dev);
        }
    }

    return result;
}

/*!
 * @brief This API writes data to the given register address of bmi423 sensor
 *        using DMA.
 */
int8_t bmi423_set_dma_regs(uint16_t addr, const uint8_t *data, uint32_t len, struct bmi423_dev *dev)
{
    /* Function execution status */
    int8_t result;

    uint16_t dma_transaction;

    /* Initialize DMA transaction */
    dma_transaction =
        ((BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD_INIT_FEAT_DATA_WRITE << BMI423_USR_MCU_DMA_CTRL_DMA_CMD_SHIFT) +
         (addr & 0x3FFF));
    result =
        bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_CTRL, (uint8_t *)&dma_transaction, sizeof(dma_transaction), dev);

    if (BMI423_OK == result)
    {

        result = bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_TX, data, len, dev);
        if (BMI423_OK == result)
        {

            /* Terminate DMA transaction */
            dma_transaction =
                (BMI423_USR_FEATURE_DATA_CTRL_DATA_CMD_TERMINATE << BMI423_USR_MCU_DMA_CTRL_DMA_CMD_SHIFT);
            result =
                bmi423_set_regs(BMI423_REG_USR_FEATURE_DATA_CTRL, (uint8_t *)&dma_transaction, sizeof(dma_transaction),
                                dev);
        }
    }

    return result;
}
