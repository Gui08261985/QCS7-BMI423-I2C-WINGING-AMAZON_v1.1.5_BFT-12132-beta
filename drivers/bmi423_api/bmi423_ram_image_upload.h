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
* @file       bmi423_ram_image_upload.h
* @date       2026-09-11
* @version    V2.9.0
*
*/

#ifndef _BMI423_RAM_IMAGE_UPLOAD_H
#define _BMI423_RAM_IMAGE_UPLOAD_H

/*! CPP guard */
#ifdef __cplusplus
extern "C" {
#endif

/***************************** HEADER FILES *******************************/

#include "bmi423_defs.h"
#include "bmi423_common.h"
#include "bmi423_reg.h"

/************************** MACRO DEFINITIONS ******************************/

/*! Address definition for the configuration array data start */
#define BMI423_CONFIG_ARRAY_DATA_START_ADDR  UINT8_C(0x00)

/*! Delay in microseconds before starting the DMA transaction */
#define BMI423_RAM_IMAGE_UPLOAD_DELAY_US     UINT16_C(100)

/**************************** FUNCTION DECLARATION ***************************/

/**
 * @brief Uploads a RAM patch to the BMI423 device.
 *
 * This function transfers a firmware patch to the RAM of the BMI423 sensor device.
 * It is typically used to update or modify the device's behavior at runtime.
 *
 * @param[in] dev Pointer to the BMI423 device structure.
 *
 * @return Status of the upload operation.
 *         - 0 on success
 *         - Negative value on failure
 */
int8_t bmi423_upload_ram_patch(const uint8_t *config_array, uint32_t config_size, struct bmi423_dev *dev);

#ifdef __cplusplus
}
#endif /* End of CPP guard */

#endif /* _BMI423_RAM_IMAGE_UPLOAD_H */