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
* @file       bmi423_dma_common.h
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
*
*/

#ifndef _BMI423_DMA_COMMON_H
#define _BMI423_DMA_COMMON_H

/*! CPP guard */
#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#include "bmi423_common.h"

/******************************************************************************/
/******************* Common Function prototype declarations *******************/
/******************************************************************************/

/**
 * \ingroup bmi423
 * \defgroup bmi423ApiDma DMA
 * @brief Get / Set data from the given register address of the sensor using DMA.
 */

/*!
 * \ingroup bmi423ApiDma
 * \page bmi423_api_bmi423_get_dma_regs bmi423_get_dma_regs
 * \code
 * int8_t bmi423_get_dma_regs(uint16_t addr, uint8_t *data, uint32_t len, struct bmi423_dev *dev);
 * \endcode
 * @details This API reads the data from the given register address of bmi423
 *          sensor using DMA.
 *
 * @param[in]  addr : Register address from which data is read.
 * @param[out] data : Pointer to data buffer where read data is stored.
 * @param[in]  len  : No. of bytes of data to be read.
 * @param[in]  dev  : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_dma_regs(uint16_t addr, uint8_t *data, uint32_t len, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiDma
 * \page bmi423_api_bmi423_set_dma_regs bmi423_set_dma_regs
 * \code
 * int8_t bmi423_set_dma_regs(uint16_t addr, const uint8_t *data, uint32_t len, struct bmi423_dev *dev);
 * \endcode
 * @details This API writes data to the given register address of bmi423
 *          sensor using DMA.
 *
 * @param[in] addr : Register address to which the data is written.
 * @param[in] data : Pointer to data buffer in which data to be written is stored.
 * @param[in] len  : No. of bytes of data to be written.
 * @param[in] dev  : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_set_dma_regs(uint16_t addr, const uint8_t *data, uint32_t len, struct bmi423_dev *dev);

#ifdef __cplusplus
}
#endif /* End of CPP guard */

#endif /*_BMI423_DMA_COMMON_H */
