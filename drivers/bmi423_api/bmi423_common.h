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
* @file       bmi423_common.h
* @date       2026-05-22
* @version    BAI430CA_BMI423_HOST_SENSOR_DRIVER_ca_v12.1.0
*
*/

#ifndef _BMI423_COMMON_H
#define _BMI423_COMMON_H

/*! CPP guard */
#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************/
/****************************** Header files **********************************/
/******************************************************************************/
#ifdef __KERNEL__
#include <linux/types.h>
#include <linux/kernel.h>
#else
#include <stdint.h>
#include <stddef.h>
#endif

/******************************************************************************/
/*************************** Macro Definitions *******************************/
/******************************************************************************/

/*! Dummy byte for SPI/I2C communication */
#define BMI423_SPI_I2C_DUMMY_BYTE  UINT8_C(0x02)

/******************************************************************************/
/********************* Device Structure Function Pointers *********************/
/******************************************************************************/

/*!
 * @brief Pointer to be mapped to the platform specific bus read function of the
 *        user
 *
 * @param[in]     reg_addr : Address of the register which needs to be read
 * @param[out]    reg_data : Buffer to carry the data from the specified address
 * @param[in]     length   : Length of the data to be read in bytes
 * @param[in,out] intf_ptr : Pointer that can enable the linking of descriptors
 *                           for interface related callbacks
 *
 * @retval Zero for success
 * @retval Non-zero for failure
 */
typedef BMI423_INTF_RET_TYPE (*bmi423_read_fptr_t)(uint8_t reg_addr, uint8_t *reg_data, uint32_t length,
                                                   void *intf_ptr);

/*!
 * @brief Pointer to be mapped to the platform specific bus write function of
 *        the user
 *
 * @param[in]     reg_addr : Address of the register which needs to be written
 * @param[in]     reg_data : Data to be written to the specified address
 * @param[in]     length   : Number of bytes to be written to the address
 * @param[in,out] intf_ptr : Pointer that can enable the linking of descriptors
 *                           for interface related callbacks
 *
 * @retval Zero for success
 * @retval Non-zero for failure
 */
typedef BMI423_INTF_RET_TYPE (*bmi423_write_fptr_t)(uint8_t reg_addr, const uint8_t *reg_data, uint32_t length,
                                                    void *intf_ptr);

/*!
 * @brief Pointer to be mapped to the platform specific delay function of user
 *
 * @param[in]     period   : Time period in microseconds
 * @param[in,out] intf_ptr : Pointer that can enable the linking of descriptors
 *                           for interface related callbacks
 */
typedef void (*bmi423_delay_us_fptr_t)(uint32_t period, void *intf_ptr);

/******************************************************************************/
/******************************** Enumerators *********************************/
/******************************************************************************/

/*!
 * Enumerator to describe the interfaces
 */
enum bmi423_intf {
    /*! SPI interface */
    BMI423_SPI_INTF = 0,
    /*! I2C interface */
    BMI423_I2C_INTF
};

/**
 * @brief Interface types for sensor initialization
 */
typedef enum {
    INTERFACE_I2C = BMI423_I2C_INTF,
    INTERFACE_SPI = BMI423_SPI_INTF
} interface_t;

/******************************************************************************/
/************************** Primary device structure **************************/
/******************************************************************************/

/*
 * @brief Primary device handle
 */
struct bmi423_dev
{
    /*! Chip identification code for BMI423 */
    uint8_t chip_id;

    /*! SPI/I2C interface selection */
    enum bmi423_intf intf;

    /*! Platform specific function to perform platform specific read operation
     *  corresponding to the selected interface */
    bmi423_read_fptr_t bus_read;

    /*! Platform specific function to perform platform specific write operation
     *  corresponding to the selected interface */
    bmi423_write_fptr_t bus_write;

    /*! Platform specific function to perform platform specific delay operation
     *  in microseconds */
    bmi423_delay_us_fptr_t delay_us;

    /*! Pointer to enable the user to link their interface descriptors for
     *  reference during the implementation of the read and write interfaces to
     *  the hardware.
     */
    void *intf_ptr;

    /*! The underlying interface operation results */
    BMI423_INTF_RET_TYPE intf_rslt;

    /*! The number of dummy bytes expected over serial communication interface.
     *  This field can further be used for specifying the dummy bytes expected
     *  over the serial communication with the auxillary as well.
     */
    uint8_t dummy_byte;

    /*! User set read/write length */
    uint16_t read_write_len;
};

/******************************************************************************/
/******************* Common Function prototype declarations *******************/
/******************************************************************************/

/**
 * \ingroup bmi423
 * \defgroup bmi423ApiInit Initialization
 * @brief Initialize the sensor and device structure
 */

/*!
 * \ingroup bmi423ApiInit
 * \page bmi423_api_bmi423_init bmi423_init
 * \code
 * int8_t bmi423_init(struct bmi423_dev *dev);
 * \endcode
 * @details This API is the entry point for bmi423
 *          sensor.
 *
 * @param[in,out] dev  : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 *  @retval 0 -> Success
 *  @retval < 0 -> Fail
 */
int8_t bmi423_init(struct bmi423_dev *dev);

/**
 * \ingroup bmi423
 * \defgroup bmi423ApiRegs Registers
 * @brief Get / Set data from the given register address of the sensor
 */

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_get_regs bmi423_get_regs
 * \code
 * int8_t bmi423_get_regs(uint8_t addr, uint8_t *data, uint32_t len, struct bmi423_dev *dev);
 * \endcode
 * @details This API reads the data from the given register address of bmi423
 *          sensor.
 *
 * @param[in]  addr : Register address from which data is read.
 * @param[out] data : Pointer to data buffer where read data is stored.
 * @param[in]  len  : No. of bytes of data to be read.
 * @param[in]  dev  : Structure instance of bmi423_dev.
 *
 * @note For most of the registers auto address increment applies, with the
 * exception of a few special registers, which trap the address.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_get_regs(uint8_t addr, uint8_t *data, uint32_t len, struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiRegs
 * \page bmi423_api_bmi423_set_regs bmi423_set_regs
 * \code
 * int8_t bmi423_set_regs(uint8_t addr, const uint8_t *data, uint32_t len, struct bmi423_dev *dev);
 * \endcode
 * @details This API writes data to the given register address of bmi423
 *          sensor.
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
int8_t bmi423_set_regs(uint8_t addr, const uint8_t *data, uint32_t len, struct bmi423_dev *dev);

/**
 * @brief Checks the result code in the device structure and prints an error message if an error occurred.
 *
 * @param[in] dev : Pointer to the bmi423_dev structure.
 *
 * @return The result code stored in dev->intf_rslt.
 */
int8_t bmi423_check_config_error(struct bmi423_dev *dev);

/*!
 * \ingroup bmi423ApiInit
 * \page bmi423_api_bmi423_deinit bmi423_deinit
 * \code
 * int8_t bmi423_deinit(struct bmi423_dev *dev);
 * \endcode
 * @details This API deinitializes the bmi423 sensor.
 *
 * @param[in] dev  : Structure instance of bmi423_dev.
 *
 * @return Result of API execution status
 *
 * @retval = 0 -> Success
 * @retval < 0 -> Error
 * @retval > 0 -> Undefined
 */
int8_t bmi423_deinit(struct bmi423_dev *dev);

#ifdef __cplusplus
}
#endif /* End of CPP guard */

#endif /*_BMI423_COMMON_H */
