/*******************************************************************************
 * Copyright (c) 2026, Bosch Sensortec GmbH
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *     1. Redistributions of source code must retain the above copyright
 *      notice, this list of conditions and the following disclaimer.
 *     2. Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the distribution.
 *     3. Neither the name of Bosch Sensortec GmbH nor the
 *       names of its contributors may be used to endorse or promote products
 *       derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *******************************************************************************/
/**
 * @cond COPYRIGHT
 * @copyright Copyright (c) 2022-2025 Qualcomm Technologies International, Ltd. \n
 *      All Rights Reserved. \n
 *      Confidential and Proprietary - Qualcomm Technologies International, Ltd.
 * @endcond           
*/

/**
 * @file bmi423_driver.c
 * @details The IMU driver supports bmi423, which are 3D digital accelerometers and 3D digital gyroscopes. \n 
 *      This file contains multiple functions to create and configure the bmi423 sensor. \n
 *      Create bmi423 sensor : \n
 * @code 
 *      sensor_id_t  bmi423 =  sensor_bmi423(); 
 * @endcode
 *      When we create the sensor, the output data rate interval is set to 100 Hz as a default value. \n 
 *      We can change it to a different value defined in bmi423_driver.h by using API sensor_configure() to set the configuration. \n
 *      Set the configuration, e.g., set date rate interval to 208Hz.
 * @code
 *      sensor_configure(bmi423, (int)SENSOR_CONFIG_BMI423_INTERVAL, BMI423_ODR_IN_HZ_200);
 * @endcode
 *      we can use the same function to set other configuration like I2C/SPI, Motion mode. \n 
 *      Data can be read from the sensor in interrupt mode or in periodic mode like : 
 * @code
 *      sensor_configure(bmi423, SENSOR_CONFIG_PERIOD_US, 250000); // In periodic mode 
        sensor_configure(bmi423, SENSOR_CONFIG_INTERRUPT_PIO, BMI423_INTERRUPT_PIO); // In interrupt mode
 * @endcode
 *      The configuration can be read by using API sensor_get_config(). \n 
 *      Read the configuration, e.g, read the value of dps : 
 * @code
 *      uint32_t gyro_dsp;
 *      sensor_get_configuration(bmi423, SENSOR_CONFIG_BMI423_GYRO_DPS, &gyro_dsp);
 * @endcode
*/

/* Standard */
#include <stdint.h>
#include <math.h>
#include <string.h>

/* BSP */
#include <hw/sensor.h> 

/* Core */
#include <panic/panic.h>
#include <pmalloc/pmalloc.h>
#include <debug_log/debug_log.h>

/* Framework */
#include <sensor_hub.h>
#include "sensor_private.h"

#include "bmi423_driver.h"
#include "bmi423_driver_version.h"

/* Local */
#include "bmi423_api/bmi423_defs.h"
#include "bmi423_api/bmi423_common.h"
#include "bmi423_api/bmi423_dma_common.h"
#include "bmi423_api/bmi423_reg.h"
#include "bmi423_api/bmi423_sig_group.h"
#include "bmi423_api/bmi423_dma_reg.h"
#include "bmi423_api/bmi423_sig.h"
#include "bmi423_api/bmi423_fifo.h"
#include "bmi423_api/bmi423_head_motion_reg.h"
#include "bmi423_api/bmi423_ram_image_upload.h"

#ifdef DAHRS_STANDALONE_SIM
#include "dahrs_stub.h"
#endif

#if BMI423_ENABLE_HEARTBEAT
#include <time/time.h>
#endif

#define BMI423_MAX_READ_WRITE_LENGTH (64)
#if BMI423_ENABLE_HEARTBEAT
#define BMI423_US_PER_SEC            (1000000U)
#endif
extern const uint8_t bmi423_ram_patch_config_array_hearable[];
extern const uint32_t bmi423_ram_patch_config_array_hearable_size;

static void sensor_bmi423_int_handler(sensor_id_t sensor_id, __attribute__((unused)) uint8_t pio);

/**
 * @brief Sensor driver data structure
*/

typedef struct
{
    unsigned interrupt_pio:7;                                   /*!< PIO to be used for interrupt */
    unsigned use_interrupt:1;                                   /*!< Set to 1 if interrupt mode enabled */
    unsigned spi_cs_pio:7;                                      /*!< PIO to be used for SPI chip-select */
    unsigned spi_cs_pio_valid:1;                                /*!< Set to 1 if SPI chip-select PIO set */
    uint8_t id;                                                 /*!< ID of sensor, read from WHO_AM_I register */
    uint16_t interval;                                          /*!< Current output data rate interval */
    unsigned is_spi:1;                                          /*!< Bus is used in SPI mode or not  */
    unsigned int_ctrl:2;                                        /*!< Set to 1 to use INT1 and to 2 to use INT2 */
    unsigned use_level_triggered_gpio_int :1;                   /*!< Set to 1 to use the level triggered gpio interrupt */
    uint16_t duration;                                          /*!< Wake up duration */
    uint16_t threshold;                                         /*!< Wake up threshold */
    unsigned fifo_mode:1;                                       /*!< To indicate if we are using FIFO mode or not */
    bool enable_no_motion;                                      /*!< Set to true to enable no motion */
    bool enable_any_motion;
    bool gyro_enabled;
    bool triggered_hmc;
#if BMI423_ENABLE_HEAD_ORIENTATION
    bool enable_head_orientation;
#endif
#if BMI423_ENABLE_STEP_COUNTER
    bool enable_step_counter;
#endif
#if BMI423_ENABLE_TAP
    bool enable_tap;
#endif
    sensor_id_t sensor_id;                                      /*!< Sensor identifier */
    sensor_power_mode_t power_mode;                             /*!< To indicate if sensor is in low power mode */
#if BMI423_ENABLE_HEAD_ORIENTATION
    bool head_orientation_calibrated;                           /*!< To indicate if head orientation is calibrated */
#endif
#if BMI423_SUPPORT_ALGORITHM
    struct algo_transfer_data algo_operate_sensor;              /*!< To store the data algo needs to transfer */
#endif
    uint8_t algo_transfer_data_direction;                       /*!< To indicate read or write direction for algo data transfer */
    struct bmi423_dev dev;                                        /*!< bmi423 dev */
    bool is_feature_enabled;
    uint32_t fifo_time_last;                                    /*!< Last 24-bit FIFO sensor time */
    uint64_t fifo_time_carry;                                   /*!< Accumulated 24-bit wrap offset, in sensor time ticks */
#if BMI423_ENABLE_HEARTBEAT
    uint32_t heartbeat_timeout_us;                              /*!< Heartbeat timeout in microseconds */
#endif
    cache_non_fifo_data_t cache_data;
    struct bmi423_hmc_output hmc_data;                        /*!< Head motion compensation data */
} sensor_bmi423_t;

#if BMI423_ENABLE_HEARTBEAT
static void bmi423_heartbeat_timeout_handler(void *context);

static uint32_t bmi423_heartbeat_timeout_from_odr(uint32_t odr_hz)
{
    if (odr_hz == 0) {
        return 0;
    }

    uint32_t period_us = BMI423_US_PER_SEC / odr_hz;
    if (period_us == 0) {
        period_us = 1;
    }

    return period_us * BMI423_HEARTBEAT_FACTOR;
}

static void bmi423_heartbeat_stop(sensor_bmi423_t *s)
{
    (void)time_cancel_event(bmi423_heartbeat_timeout_handler, s);
}

static void bmi423_heartbeat_arm(sensor_bmi423_t *s)
{
    if (!s || !s->use_interrupt || (s->heartbeat_timeout_us == 0)) {
        return;
    }
    if (!sensor_is_on(s->sensor_id)) {
        return;
    }

    (void)time_cancel_event(bmi423_heartbeat_timeout_handler, s);
    time_event_in(s->heartbeat_timeout_us, bmi423_heartbeat_timeout_handler, s);
}

static void bmi423_heartbeat_timeout_handler(void *context)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)context;
    if (!s) {
        return;
    }

    if (!s->use_interrupt || !sensor_is_on(s->sensor_id) || (s->heartbeat_timeout_us == 0)) {
        return;
    }

    BMI423_LOG_WARN("heartbeat timeout, sensor %u interrupt not received in %u us", s->sensor_id, s->heartbeat_timeout_us);

    /* Interrupt has been high for too long, trigger a forced read path to clear status. */
    if (sensor_get_interrupt_level(s->interrupt_pio)) {
        BMI423_LOG_WARN("heartbeat timeout, sensor %u interrupt stuck high", s->sensor_id);
        if (s->use_level_triggered_gpio_int) {
            (void)sensor_enable_interrupt(s->interrupt_pio);
        }
        sensor_read(s->sensor_id, 0);
    }

    /* Keep heartbeat alive while interrupt mode is enabled. */
    time_event_in(s->heartbeat_timeout_us, bmi423_heartbeat_timeout_handler, s);
}
#endif

/**
 * @brief Write data to BMI423 sensor registers
 * 
 * This function writes one or more bytes of data to consecutive BMI423 registers
 * starting from the specified register address. It handles memory allocation for
 * the transfer buffer, prepends the register address to the data, performs the
 * sensor transfer operation, and includes debug logging for single-byte writes.
 * 
 * @param reg_addr The starting register address to write to
 * @param reg_data Pointer to the data buffer containing values to write
 * @param len Number of bytes to write (length of reg_data)
 * @param intf_ptr Pointer to sensor interface structure containing sensor_id
 */
static int8_t bmi423_internal_set_regs(uint8_t reg_addr, const uint8_t *reg_data, uint32_t len, void *intf_ptr)
{
    sensor_id_t sensor_id = ((sensor_bmi423_t *)intf_ptr)->sensor_id;
    uint16_t write_length = len + sizeof(uint8_t);
    sensor_status_t status = SENSOR_STATUS_FAILED;
    uint8_t *tx_data = (uint8_t*)pmalloc(sizeof(uint8_t) * write_length);
    tx_data[0] = reg_addr;
    memcpy((void *)&tx_data[1], (void *)reg_data, len);
    status = sensor_transfer(sensor_id, tx_data, write_length, NULL, 0);
    if (len == 2) {
        BMI423_LOG_DEBUG("<write reg> ret: %d write 0x%02x%02x to addr 0x%02x", status, tx_data[2], tx_data[1], tx_data[0]);
    }
    pfree(tx_data);
    return status;
}
/**
 * @brief Reads data from BMI423 sensor registers via I2C/SPI interface
 * 
 * This function performs a register read operation on the BMI423 sensor by first
 * writing the register address, then reading the specified number of bytes from
 * that register. It uses the sensor transfer function to handle the low-level
 * communication protocol.
 * 
 * @param reg_addr The register address to read from (8-bit address)
 * @param reg_data Pointer to buffer where the read data will be stored
 * @param len Number of bytes to read from the register
 * @param intf_ptr Pointer to sensor interface structure containing sensor ID and configuration
 * 
 * @return int8_t Returns sensor_status_t cast to int8_t:
 *                - 0 on successful read operation
 *                - Non-zero error code on failure
 * 
 * @note When reading a single byte (len == 1), debug logging is enabled to show
 *       the register address, read value, and operation status
 * @note The function expects intf_ptr to point to a valid sensor_bmi423_t structure
 */
static int8_t bmi423_internal_get_regs(uint8_t reg_addr, uint8_t *reg_data, uint32_t len, void *intf_ptr)
{
    sensor_id_t sensor_id = ((sensor_bmi423_t *)intf_ptr)->sensor_id;
    uint16_t write_length = sizeof(uint8_t);
    uint8_t tx_data = reg_addr;
    sensor_status_t status = sensor_transfer(sensor_id, &tx_data, write_length, reg_data, len);
    if (len == 2) {
        BMI423_LOG_DEBUG("<read reg> ret: %d read 0x%02x%02x from 0x%02x", status, reg_data[1], reg_data[0], tx_data);
    }
    return status;
}

/**
 * @brief Time delay function for BMI423 sensor operations
 * 
 * @details This function provides a microsecond-precision delay mechanism
 *          specifically designed for BMI423 sensor timing requirements.
 *          The interface pointer parameter is unused but maintained for
 *          API compatibility with the BMI423 driver interface.
 * 
 * @param period Delay duration in microseconds (us)
 * @param intf_ptr Interface pointer (unused, maintained for API compatibility)
 * 
 * @return None
 * 
 * @note The intf_ptr parameter is intentionally unused and suppressed
 *       to avoid compiler warnings while maintaining function signature
 *       compatibility with the BMI423 driver API.
 */
static void bmi423_delay_us(uint32_t period, __attribute__((unused)) void *intf_ptr)
{
    /* Suppress unused parameter warning */
    (void)intf_ptr;
   
    time_wait(period);
}

/**
 * @brief Initialize the BMI423 sensor interface structure
 * 
 * Sets up the BMI423 device interface configuration including communication
 * protocol (SPI/I2C), function pointers for register access, delay function,
 * and maximum read/write buffer length.
 * 
 * @param s Pointer to the BMI423 sensor structure to initialize
 *
 */
static void bmi423_intf_init(sensor_bmi423_t *s)
{
    s->dev.intf_ptr = (void *)s;
    s->dev.intf = s->is_spi ? BMI423_SPI_INTF : BMI423_I2C_INTF;
    s->dev.bus_read = bmi423_internal_get_regs;
    s->dev.bus_write = bmi423_internal_set_regs;
    s->dev.delay_us = bmi423_delay_us;
    s->dev.read_write_len = BMI423_MAX_READ_WRITE_LENGTH;
}
/**
 * @brief Configures interrupt enable/disable functionality for the bmi423 sensor
 * 
 * @param s Pointer to the sensor instance or configuration structure
 * @param int_enable Flag to enable (non-zero) or disable (zero) interrupts
 * @return int8_t Status code - typically 0 for success, negative value for error
 */
static int8_t bmi423_set_sensor_interrupt_config(sensor_bmi423_t *s, bool int_enable)
{
    int8_t rslt = BMI423_OK;
    struct bmi423_io_int_ctrl int_config = { 0 };
    struct bmi423_int_conf int_latch_config = {0};
    rslt = bmi423_reg_get_io_int_ctrl(&int_config, &s->dev);
    rslt |= bmi423_reg_get_int_conf(&int_latch_config, &s->dev);
    if (rslt < BMI423_OK) {
        BMI423_LOG_INFO("Failed to get interrupt config");
        return rslt;
    }

    int_config.int1_lvl = BMI423_USR_IO_INT_CTRL_INT1_LVL_ACTIVE_HIGH;
    int_config.int1_od = BMI423_USR_IO_INT_CTRL_INT1_OD_PUSH_PULL;
    int_config.int1_output_en = int_enable ? BMI423_ENABLE : BMI423_DISABLE;

    rslt = bmi423_reg_set_io_int_ctrl(&int_config, &s->dev);

    if (s->use_level_triggered_gpio_int) {
        int_latch_config.int1_mode = BMI423_USR_INT_CONF_INT1_MODE_LATCHED;
    } else {
        int_latch_config.int1_mode = BMI423_USR_INT_CONF_INT1_MODE_PULSED_LONG;
    }
    rslt = bmi423_reg_set_int_conf(&int_latch_config, &s->dev);

    return rslt;
}
/**
 * @brief Map or unmap the interrupt for the BMI423 sensor
 * 
 * @param s Pointer to the sensor instance or configuration structure
 * @param mapping Boolean flag to enable (TRUE) or disable (FALSE) interrupt mapping
 * @return int8_t Status code - typically 0 for success, negative value for error
 */
static int8_t bmi423_map_interrupt(sensor_bmi423_t *s, bool mapping)
{
    struct bmi423_int_map_hw int_map_hw = { 0 };
    int8_t rslt = BMI423_OK;
    if (!mapping) {
        if (s->fifo_mode) {
            int_map_hw.fifo_wm_int_map = BMI423_USR_INT_MAP_HW_FIFO_WM_INT_MAP_UNMAPPED;
        } else {
            int_map_hw.acc_drdy_int_map = BMI423_USR_INT_MAP_HW_ACC_DRDY_INT_MAP_UNMAPPED;
            int_map_hw.gyr_drdy_int_map = BMI423_USR_INT_MAP_HW_GYR_DRDY_INT_MAP_UNMAPPED;
        }
    } else {
        if (s->fifo_mode) {
            int_map_hw.fifo_wm_int_map = BMI423_USR_INT_MAP_HW_FIFO_WM_INT_MAP_INT1;
        } else {
            int_map_hw.acc_drdy_int_map = BMI423_USR_INT_MAP_HW_ACC_DRDY_INT_MAP_INT1;
            int_map_hw.gyr_drdy_int_map = BMI423_USR_INT_MAP_HW_GYR_DRDY_INT_MAP_INT1;
        }
    }

    rslt = bmi423_reg_set_int_map_hw(&int_map_hw, &s->dev);

    return rslt;
}

int8_t bmi423_set_semi_calib_vector(const struct bmi423_semi_calib_vector_input *semi_calib_vector,
                                    struct bmi423_dev *bmi423)
{
    /* Function execution status */
    int8_t rslt = BMI423_OK;

    /* Variable to hold the semi-automatic calibration vector values */
    uint16_t semi_vector_x0_lsb = 0, semi_vector_x0_msb = 0;
    uint16_t semi_vector_x1_lsb = 0, semi_vector_x1_msb = 0;
    uint16_t semi_vector_x2_lsb = 0, semi_vector_x2_msb = 0;

    /* Null pointer check */
    if ((semi_calib_vector == NULL) || (bmi423 == NULL))
    {
        rslt = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Split each 32-bit component into LSB and MSB 16-bit halves */
        semi_vector_x0_lsb = (uint16_t)((uint32_t)semi_calib_vector->vector_x0 & 0xFFFF);
        semi_vector_x0_msb = (uint16_t)(((uint32_t)semi_calib_vector->vector_x0 >> 16) & 0xFFFF);
        semi_vector_x1_lsb = (uint16_t)((uint32_t)semi_calib_vector->vector_x1 & 0xFFFF);
        semi_vector_x1_msb = (uint16_t)(((uint32_t)semi_calib_vector->vector_x1 >> 16) & 0xFFFF);
        semi_vector_x2_lsb = (uint16_t)((uint32_t)semi_calib_vector->vector_x2 & 0xFFFF);
        semi_vector_x2_msb = (uint16_t)(((uint32_t)semi_calib_vector->vector_x2 >> 16) & 0xFFFF);

        /*! Load the updated semi-automatic calibration vector values [HEAD_MOTION_REG: 0X3C TO 0X41] */
        rslt = bmi423_head_motion_reg_set_hmc_in_x_lsb(semi_vector_x0_lsb, bmi423);
        rslt |= bmi423_head_motion_reg_set_hmc_in_x_msb(semi_vector_x0_msb, bmi423);

        rslt |= bmi423_head_motion_reg_set_hmc_in_y_lsb(semi_vector_x1_lsb, bmi423);
        rslt |= bmi423_head_motion_reg_set_hmc_in_y_msb(semi_vector_x1_msb, bmi423);
        rslt |= bmi423_head_motion_reg_set_hmc_in_z_lsb(semi_vector_x2_lsb, bmi423);
        rslt |= bmi423_head_motion_reg_set_hmc_in_z_msb(semi_vector_x2_msb, bmi423);
    }

    return rslt;
}

int8_t bmi423_set_hmc_input(const struct bmi423_hmc_input *hmc_input, struct bmi423_dev *bmi423)
{
    /* Function execution status */
    int8_t rslt = BMI423_OK;

    /* Variable to hold HMC input values */
    uint16_t hmc_input_x_lsb = 0, hmc_input_x_msb = 0;
    uint16_t hmc_input_y_lsb = 0, hmc_input_y_msb = 0;
    uint16_t hmc_input_z_lsb = 0, hmc_input_z_msb = 0;
    uint16_t hmc_input_w_lsb = 0, hmc_input_w_msb = 0;

    /* Null pointer check */
    if ((hmc_input == NULL) || (bmi423 == NULL))
    {
        rslt = BMI423_E_NULL_PTR;
    }
    else
    {
        /* Split each 32-bit component into LSB and MSB 16-bit halves */
        hmc_input_x_lsb = (uint16_t)((uint32_t)hmc_input->hmc_input_x & 0xFFFF);
        hmc_input_x_msb = (uint16_t)(((uint32_t)hmc_input->hmc_input_x >> 16) & 0xFFFF);
        hmc_input_y_lsb = (uint16_t)((uint32_t)hmc_input->hmc_input_y & 0xFFFF);
        hmc_input_y_msb = (uint16_t)(((uint32_t)hmc_input->hmc_input_y >> 16) & 0xFFFF);
        hmc_input_z_lsb = (uint16_t)((uint32_t)hmc_input->hmc_input_z & 0xFFFF);
        hmc_input_z_msb = (uint16_t)(((uint32_t)hmc_input->hmc_input_z >> 16) & 0xFFFF);
        hmc_input_w_lsb = (uint16_t)((uint32_t)hmc_input->hmc_input_w & 0xFFFF);
        hmc_input_w_msb = (uint16_t)(((uint32_t)hmc_input->hmc_input_w >> 16) & 0xFFFF);

        /*! Load the updated HMC input values [HEAD_MOTION_REG: 0X3C TO 0X43] */
        rslt = bmi423_head_motion_reg_set_hmc_in_x_lsb(hmc_input_x_lsb, bmi423);
        rslt |= bmi423_head_motion_reg_set_hmc_in_x_msb(hmc_input_x_msb, bmi423);
        rslt |= bmi423_head_motion_reg_set_hmc_in_y_lsb(hmc_input_y_lsb, bmi423);
        rslt |= bmi423_head_motion_reg_set_hmc_in_y_msb(hmc_input_y_msb, bmi423);
        rslt |= bmi423_head_motion_reg_set_hmc_in_z_lsb(hmc_input_z_lsb, bmi423);
        rslt |= bmi423_head_motion_reg_set_hmc_in_z_msb(hmc_input_z_msb, bmi423);
        rslt |= bmi423_head_motion_reg_set_hmc_in_w_lsb(hmc_input_w_lsb, bmi423);
        rslt |= bmi423_head_motion_reg_set_hmc_in_w_msb(hmc_input_w_msb, bmi423);
    }

    return rslt;
}

int8_t bmi423_get_hmc_output(struct bmi423_hmc_output *hmc_output, struct bmi423_dev *bmi423)
{
    /* Function execution status */
    int8_t rslt = BMI423_OK;

    /* Variable to hold HMC output values */
    uint16_t hmc_output_x_lsb = 0, hmc_output_x_msb = 0;
    uint16_t hmc_output_y_lsb = 0, hmc_output_y_msb = 0;
    uint16_t hmc_output_z_lsb = 0, hmc_output_z_msb = 0;
    uint16_t hmc_output_w_lsb = 0, hmc_output_w_msb = 0;

    /* Null pointer check */
    if ((hmc_output == NULL) || (bmi423 == NULL))
    {
        rslt = BMI423_E_NULL_PTR;
    }
    else
    {
        /*! Read the current HMC output values [HEAD_MOTION_REG: 0XA8 TO 0XAF] */
        rslt = bmi423_head_motion_reg_get_hmc_out_x_lsb(&hmc_output_x_lsb, bmi423);
        rslt |= bmi423_head_motion_reg_get_hmc_out_x_msb(&hmc_output_x_msb, bmi423);
        rslt |= bmi423_head_motion_reg_get_hmc_out_y_lsb(&hmc_output_y_lsb, bmi423);
        rslt |= bmi423_head_motion_reg_get_hmc_out_y_msb(&hmc_output_y_msb, bmi423);
        rslt |= bmi423_head_motion_reg_get_hmc_out_z_lsb(&hmc_output_z_lsb, bmi423);
        rslt |= bmi423_head_motion_reg_get_hmc_out_z_msb(&hmc_output_z_msb, bmi423);
        rslt |= bmi423_head_motion_reg_get_hmc_out_w_lsb(&hmc_output_w_lsb, bmi423);
        rslt |= bmi423_head_motion_reg_get_hmc_out_w_msb(&hmc_output_w_msb, bmi423);

        if (rslt != BMI423_OK) {
            return rslt;
        }

        /* Compute the 32-bit HMC output values */
        hmc_output->hmc_output_x = (int32_t)(((uint32_t)hmc_output_x_msb << 16) | hmc_output_x_lsb);
        hmc_output->hmc_output_y = (int32_t)(((uint32_t)hmc_output_y_msb << 16) | hmc_output_y_lsb);
        hmc_output->hmc_output_z = (int32_t)(((uint32_t)hmc_output_z_msb << 16) | hmc_output_z_lsb);
        hmc_output->hmc_output_w = (int32_t)(((uint32_t)hmc_output_w_msb << 16) | hmc_output_w_lsb);
    }

    return rslt;
}

/**
 * @brief Configure host interrupt for BMI423 sensor
 * 
 * This function sets up the interrupt configuration for the BMI423 sensor,
 * registering an interrupt handler and enabling PIO timestamp functionality.
 * The interrupt can be configured as either level-triggered or edge-triggered
 * based on the sensor's configuration.
 * 
 * @param s Pointer to the BMI423 sensor structure containing configuration
 *          and hardware interface information
 * 
 * @return int8_t BMI423_OK on success, BMI2_E_COM_FAIL on failure
 * 
 * @note This function will panic if PIO timestamp enable fails
 * @note The function asserts that the interrupt level is initially low
 */
static int8_t bmi423_config_host_interrupt(sensor_bmi423_t *s)
{
    int8_t rslt = BMI423_OK;
    bool success = FALSE;
    BMI423_LOG_INFO("set host interrupt config");
    assert(!sensor_get_interrupt_level(s->interrupt_pio));

    if (s->use_level_triggered_gpio_int) {
        success = sensor_register_interrupt(s->sensor_id, s->interrupt_pio, SENSOR_INTERRUPT_HIGH,
            sensor_bmi423_int_handler);
    } else {
        success = sensor_register_interrupt(s->sensor_id, s->interrupt_pio, SENSOR_INTERRUPT_RISING,
            sensor_bmi423_int_handler);
    }
    if (!sensor_enable_pio_timestamp(s->interrupt_pio, SENSOR_INTERRUPT_RISING)) {
        panic_diatribe(PANIC_SENSOR_DRIVER_FAILED, s->sensor_id);
    }
    rslt = success ? BMI423_OK : BMI423_E_COM_FAIL;
    return rslt;
}

/**
 * @brief Deconfigure host interrupt for BMI423 sensor
 * 
 * This function disables the PIO timestamp functionality and unregisters
 * the interrupt handler for the BMI423 sensor. It performs cleanup operations
 * to properly tear down the interrupt configuration.
 * 
 * @param s Pointer to the BMI423 sensor structure containing interrupt configuration
 * 
 * @return int8_t Status code:
 *         - BMI423_OK: Success - interrupt successfully deconfigured
 *         - BMI2_E_COM_FAIL: Communication failure - either PIO timestamp disable
 *           or interrupt unregistration failed
 * 
 * @note This function should be called during sensor shutdown or reconfiguration
 *       to ensure proper cleanup of interrupt resources
 */
static int8_t bmi423_deconfig_host_interrupt(sensor_bmi423_t  *s)
{
    int8_t rslt = BMI423_OK;
    bool success = FALSE;
    success = sensor_disable_pio_timestamp(s->interrupt_pio);
    if (!success) {
        return BMI423_E_COM_FAIL;
    }

    success = sensor_unregister_interrupt(s->sensor_id, s->interrupt_pio, sensor_bmi423_int_handler);

    if (!success) {
        return BMI423_E_COM_FAIL;
    }

    return rslt;
}

/**
 * @brief Deconfigure interrupt settings for BMI423 sensor
 * 
 * This function disables interrupt configuration for the BMI423 sensor by
 * first deconfiguring the host interrupt and then disabling the sensor
 * interrupt configuration. The function only performs these operations
 * if the sensor is currently active.
 * 
 * @param s Pointer to the BMI423 sensor structure containing sensor configuration
 * 
 * @return int8_t Status code indicating success or failure
 *         - BMI423_OK: Operation completed successfully
 *         - Error code: If any step in the deconfiguration process fails
 */
static int8_t bmi423_deconfig_interrupt(sensor_bmi423_t *s)
{
    int8_t rslt = BMI423_OK;
    if (sensor_is_on(s->sensor_id)) {
        rslt = bmi423_deconfig_host_interrupt(s);
        if (rslt < BMI423_OK) {
            return rslt;
        }
        rslt = bmi423_set_sensor_interrupt_config(s, FALSE);
        if (rslt < BMI423_OK) {
            return rslt;
        }
    }
    return rslt;
}

/**
 * @brief Interrupt handler for BMI423 sensor events
 * 
 * This function is called when an interrupt is triggered on the configured PIO pin
 * for the BMI423 sensor. It handles the interrupt by capturing the timestamp and
 * triggering a sensor read if the interrupt line is active high.
 * 
 * @param sensor_id The unique identifier of the sensor that triggered the interrupt
 * @param pio The PIO pin number that generated the interrupt (unused parameter)
 * 
 * @note This function is designed to be registered as a callback for PIO interrupt events
 * @note The pio parameter is marked as unused but may be required by the interrupt API
 */
static void sensor_bmi423_int_handler(sensor_id_t sensor_id, __attribute__((unused)) uint8_t pio)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);
    if (s)
    {
        uint32_t ts = sensor_get_pio_timestamp(s->interrupt_pio);
        sensor_set_timestamp(sensor_id, ts);
        BMI423_LOG_VERBOSE("interrupt handler, PIO %u, level %u, ts %u", s->interrupt_pio, sensor_get_interrupt_level(s->interrupt_pio), ts);

        /* If interrupt PIO is high trigger immediate read of sensor */
        if (sensor_get_interrupt_level(s->interrupt_pio))
        {
            if (s->use_level_triggered_gpio_int)
            {
                /* Disable interrupt until sensor has been read */
                (void)sensor_disable_interrupt(s->interrupt_pio);
            }
            sensor_read(sensor_id, 0);
        }
    }
}
/**
 * @brief Configure interrupt settings for BMI423 sensor
 * 
 * This function configures both host interrupt and sensor-specific interrupt
 * settings for the BMI423 sensor if the sensor is currently enabled.
 *
 * @param s Pointer to the BMI423 sensor structure containing sensor configuration
 *          and state information
 *
 * @return int8_t Status code indicating success or failure
 *         - BMI423_OK (0) on success
 *         - Negative error code on failure from host interrupt configuration
 *         - Negative error code on failure from sensor interrupt configuration
 */

static int8_t bmi423_config_interrupt(sensor_bmi423_t *s)
{
    int8_t rslt = BMI423_OK;
    if (sensor_is_on(s->sensor_id)) {
        rslt = bmi423_config_host_interrupt(s);
        if (rslt < BMI423_OK) {
            return rslt;
        }
        rslt = bmi423_set_sensor_interrupt_config(s, TRUE);
        if (rslt < BMI423_OK) {
            return rslt;
        }
    }
    return rslt;
}

/**
 * @brief Configure the output data rate (ODR) for BMI423 accelerometer and gyroscope sensors
 * 
 * This function sets the ODR for both accelerometer and gyroscope sensors while also
 * configuring other sensor parameters to default values. The accelerometer is configured
 * with 8G range and normal averaging mode, while the gyroscope is set to 2000 DPS range
 * with power optimization mode.
 * 
 * @param s Pointer to the BMI423 sensor structure containing device information
 * @param odr Output data rate value to be set for both accelerometer and gyroscope
 * 
 * @return int8_t Returns BMI423_OK on success, or appropriate BMI423 error code on failure
 */
static int8_t bmi423_set_sensor_odr_config(sensor_bmi423_t *s, uint8_t odr)
{
    int8_t rslt = BMI423_OK;
    struct bmi423_acc_conf accel_conf;
    struct bmi423_gyr_conf gyro_conf;
    rslt = bmi423_reg_get_acc_conf(&accel_conf, &s->dev);
    rslt |= bmi423_reg_get_gyr_conf(&gyro_conf, &s->dev);

    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Failed to get sensor config");
        return rslt;
    }

    accel_conf.acc_odr = odr;
    accel_conf.acc_range = BMI423_USR_ACC_CONF_ACC_RANGE_G8;
    accel_conf.acc_bw = BMI423_USR_ACC_CONF_ACC_BW_AUTO;
    accel_conf.acc_avg_num = BMI423_USR_ACC_CONF_ACC_AVG_NUM_AVG1;
    rslt = bmi423_reg_set_acc_conf(&accel_conf, &s->dev);

    gyro_conf.gyr_odr = odr;
    gyro_conf.gyr_range = BMI423_USR_GYR_CONF_GYR_RANGE_DPS4K;
    gyro_conf.gyr_bw = BMI423_USR_GYR_CONF_GYR_BW_AUTO;
    gyro_conf.gyr_avg_num = BMI423_USR_GYR_CONF_GYR_AVG_NUM_AVG1;

    rslt |= bmi423_reg_set_gyr_conf(&gyro_conf, &s->dev);

    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Failed to set sensor config");
        return rslt;
    }

    return rslt;
}

/**
 * @brief Enable or disable BMI423 sensors (accelerometer, gyroscope, and optionally head orientation)
 * 
 * This function enables or disables a predefined set of BMI423 sensors based on the enable parameter.
 * The sensor list includes accelerometer and gyroscope by default.
 * 
 * @param s Pointer to the BMI423 sensor structure containing device information
 * @param enable Boolean flag to enable (TRUE) or disable (FALSE) the sensors
 * 
 * @return int8_t Returns BMI423_OK (0) on success, or BMI423 error code on failure
 */
static int8_t bmi423_enable_disable_sensor(sensor_bmi423_t *s, bool enable, uint8_t sensor_type)
{

    int8_t rslt = BMI423_OK;
    struct bmi423_acc_conf accel_conf;
    struct bmi423_gyr_conf gyro_conf;
    rslt = bmi423_reg_get_acc_conf(&accel_conf, &s->dev);
    rslt |= bmi423_reg_get_gyr_conf(&gyro_conf, &s->dev);

    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Failed to get sensor config");
        return rslt;
    }

    if (sensor_type & BMI423_ACCEL) {
        accel_conf.acc_mode = enable ? BMI423_USR_ACC_CONF_ACC_MODE_HPM : BMI423_USR_ACC_CONF_ACC_MODE_OFF;
        rslt = bmi423_reg_set_acc_conf(&accel_conf, &s->dev);
    }
    if (sensor_type & BMI423_GYRO) {
        gyro_conf.gyr_mode = enable ? BMI423_USR_GYR_CONF_GYR_MODE_HPM : BMI423_USR_GYR_CONF_GYR_MODE_OFF;
        rslt |= bmi423_reg_set_gyr_conf(&gyro_conf, &s->dev);
    }

    return rslt;
}
/**
 * @brief Convert a floating-point value to fixed-point Q10 format
 * 
 * @param value Floating-point value to convert
 * @return uint32_t Fixed-point representation in Q10 format
 */
static uint32_t float_to_fixed_q10(float value)
{
    return (uint32_t)roundf(value * (1 << 10));
}

/**
 * @brief Set the power mode for the BMI423 sensor
 * 
 * @param s Pointer to the BMI423 sensor structure
 * @param power_mode Desired power mode to set
 * @return int8_t Returns BMI423_OK (0) on success, or BMI423 error code on failure
 */
static int8_t bmi423_set_power_mode(sensor_bmi423_t *s, sensor_power_mode_t power_mode)
{
    int8_t ret = BMI423_OK;
    s->power_mode = power_mode;
    switch(power_mode) {
    case SENSOR_POWER_SAVE:
        BMI423_LOG_INFO("Set power mode to SENSOR_POWER_SAVE");
        ret |= bmi423_map_interrupt(s, FALSE);
        return ret;
    case SENSOR_POWER_NOMINAL:
        BMI423_LOG_INFO("Set power mode to SENSOR_POWER_NOMINAL");
        ret |= bmi423_map_interrupt(s, TRUE);
        return ret;
    default:
        return BMI423_E_INVALID_INPUT;
    }
}

/**
 * @brief Match the given ODR (Output Data Rate) in Hz to the register value
 * 
 * @param odr_hz Desired ODR in Hz
 * @return uint8_t Register value corresponding to the closest supported ODR
 */
static uint8_t bmi423_match_odr(uint32_t odr_hz)
{

        
    if (odr_hz <= BMI423_ODR_IN_HZ_25) {
        return BMI423_USR_ACC_CONF_ACC_ODR_HZ25;
    } else if (odr_hz <= BMI423_ODR_IN_HZ_50) {
        return BMI423_USR_ACC_CONF_ACC_ODR_HZ50;
    } else if (odr_hz <= BMI423_ODR_IN_HZ_100) {
        return BMI423_USR_ACC_CONF_ACC_ODR_HZ100;
    } else if (odr_hz <= BMI423_ODR_IN_HZ_200) {
        return BMI423_USR_ACC_CONF_ACC_ODR_HZ200;
    } else if (odr_hz <= BMI423_ODR_IN_HZ_400) {
        return BMI423_USR_ACC_CONF_ACC_ODR_HZ400;
    } else {
        return BMI423_USR_ACC_CONF_ACC_ODR_HZ400;
    }
}

static int8_t bmi423_map_generic_interrupt(sensor_bmi423_t *s, bool mapping)
{

    struct bmi423_int_map_feat_eng int_map_feat_eng = { 0 };
    int8_t rslt = BMI423_OK;
    rslt = bmi423_reg_get_int_map_feat_eng(&int_map_feat_eng, &s->dev);
    if (mapping) {
        int_map_feat_eng.gen_int_map = BMI423_USR_INT_MAP_FEAT_ENG_GEN_INT_MAP_INT1;
    } else {
        int_map_feat_eng.gen_int_map = BMI423_USR_INT_MAP_FEAT_ENG_GEN_INT_MAP_UNMAPPED;
    }
    rslt |= bmi423_reg_set_int_map_feat_eng(&int_map_feat_eng, &s->dev);
    return rslt;
}

#if BMI423_ENABLE_TAP
static int8_t bmi423_map_tap_detector_interrupt(sensor_bmi423_t *s, bool mapping)
{
    struct bmi423_int_map_feat_eng int_map_feat_eng = {0};
    int8_t rslt = BMI423_OK;
    rslt = bmi423_reg_get_int_map_feat_eng(&int_map_feat_eng, &s->dev);
    if (mapping) {
        int_map_feat_eng.tap_int_map = BMI423_USR_INT_MAP_FEAT_ENG_TAP_INT_MAP_INT1;
    } else {
        int_map_feat_eng.tap_int_map = BMI423_USR_INT_MAP_FEAT_ENG_TAP_INT_MAP_UNMAPPED;
    }
    rslt |= bmi423_reg_set_int_map_feat_eng(&int_map_feat_eng, &s->dev);
    return rslt;
}
#endif

static int8_t bmi423_enable_disable_feature(sensor_bmi423_t *s, bmi423_feature_type_t feature_select, bool target)
{
    struct bmi423_head_motion_feature_io_2 feat_io_2 = { 0 };
    int8_t rslt = BMI423_OK;
    uint8_t feature_io_sync = 1;

    rslt = bmi423_head_motion_reg_get_feature_io_2(&feat_io_2, &s->dev);
    switch(feature_select)
    {
    case BMI423_NO_MOTION_FEATURE:
        feat_io_2.en_gen_int_nomo = target;
        break;
    case BMI423_ANY_MOTION_FEATURE:
        feat_io_2.en_gen_int_anymo = target;
        break;
    case BMI423_HEAD_ORIENTATION_FEATURE:
        feat_io_2.en_gyr_off_calib = target;
        feat_io_2.en_head_orientation = target;
        break;
    case BMI423_STEP_COUNTER_FEATURE:
        feat_io_2.en_step_count = target;
        feat_io_2.en_step_detect = target;
        break;
    case BMI423_TAP_FEATURE:
        feat_io_2.en_single_tap = target;
        feat_io_2.en_double_tap = target;
        feat_io_2.en_triple_tap = target;
        break;
    default:
        BMI423_LOG_ERROR("Invalid feature select %d", feature_select);
        break;
    }

    rslt |= bmi423_head_motion_reg_set_feature_io_2(&feat_io_2, &s->dev);

    rslt |= bmi423_reg_clear_feat_eng_sync(feature_io_sync, &s->dev);
    
    bmi423_delay_us(5 * 1000, &s->dev);

    if (rslt == BMI423_OK) {
        s->is_feature_enabled = target;
    }

    return rslt;
}

static int8_t bmi423_set_any_motion_param(sensor_bmi423_t *s)
{
    int8_t rslt = BMI423_OK;
    struct bmi423_feature_odr_1 feat_odr = { 0 };
    struct bmi423_gen_int_anymo_3 anymo_conf = { 0 };
    rslt = bmi423_reg_get_feature_odr_1(&feat_odr, &s->dev);
    feat_odr.rate_anymo = BMI423_ANY_MOTION_SAMPLE_RATE;
    rslt |= bmi423_reg_set_feature_odr_1(&feat_odr, &s->dev);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Set Any Motion Rate Failed! %d", rslt);
    }

    rslt = bmi423_reg_get_gen_int_anymo_3(&anymo_conf, &s->dev);
    anymo_conf.duration_anymo = BMI423_ANY_MOTION_DURATION;
    anymo_conf.wait_time_anymo = BMI423_ANY_MOTION_WAIT_TIME;
    rslt |= bmi423_reg_set_gen_int_anymo_3(&anymo_conf, &s->dev);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Set Any Motion Configuration Failed! %d", rslt);
    }
    return rslt;
}

#if BMI423_ENABLE_STEP_COUNTER
static int8_t bmi423_set_hearable_step_counter_config(sensor_bmi423_t *s)
{
    uint16_t config_param[18] = { 0 };
    int8_t rslt;

    config_param[0] = 0x8000;
    config_param[1] = 0x0133;
    config_param[2] = 0xf1ec;
    config_param[3] = 0x0085;
    config_param[4] = 0xd99a;
    config_param[5] = 0xf334;
    config_param[6] = 0xe666;
    config_param[7] = 0x2017;
    config_param[8] = 0x0c0d;
    config_param[9] = 0xf3c3;
    config_param[10] = 0xa04a;
    config_param[11] = 0x0117;
    config_param[12] = 0x055f;
    config_param[13] = 0x0abe;
    config_param[14] = 0x055f;
    config_param[15] = 0xe897;
    config_param[16] = 0x41ef;
    config_param[17] = 0x0e0e;

    rslt = bmi423_set_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_1,
                               (const uint8_t *)config_param,
                               sizeof(config_param),
                               &s->dev);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Set Hearable Step Counter Configuration Failed! %d", rslt);
        return rslt;
    }

    rslt = bmi423_get_dma_regs(BMI423_REG_STEP_COUNTER_STEP_COUNTER_1,
                               (uint8_t *)config_param,
                               sizeof(config_param),
                               &s->dev);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Read Back Step Counter Configuration Failed! %d", rslt);
    }

    return rslt;
}

static int8_t bmi423_set_step_counter_param(sensor_bmi423_t *s)
{
    int8_t rslt;
    struct bmi423_feature_odr_2 feature_odr_2 = { 0 };

    rslt = bmi423_set_hearable_step_counter_config(s);
    if (rslt != BMI423_OK) {
        return rslt;
    }

    rslt = bmi423_reg_get_feature_odr_2(&feature_odr_2, &s->dev);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Get Step Counter Rate Failed! %d", rslt);
        return rslt;
    }

    feature_odr_2.sc_sample_rate = BMI423_STEP_COUNTER_SAMPLE_RATE;

    rslt = bmi423_reg_set_feature_odr_2(&feature_odr_2, &s->dev);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Set Step Counter Rate Failed! %d", rslt);
    }

    return rslt;
}
#endif

#if BMI423_ENABLE_HEAD_ORIENTATION
static int8_t bmi423_set_head_orientation_param(sensor_bmi423_t *s)
{
    int8_t rslt = BMI423_OK;
    uint8_t sample_rate = BMI423_FEATURE_ODR_FEATURE_ODR_3_HEAD_MOTION_SAMPLE_RATE_HZ100;
    rslt = bmi423_head_motion_reg_get_feature_odr_3(&sample_rate, &s->dev);
    switch (BMI423_HEAD_ORIENTATION_SAMPLE_RATE) {
    case 50:
        sample_rate = BMI423_FEATURE_ODR_FEATURE_ODR_3_HEAD_MOTION_SAMPLE_RATE_HZ50;
        break;
    case 100:
        sample_rate = BMI423_FEATURE_ODR_FEATURE_ODR_3_HEAD_MOTION_SAMPLE_RATE_HZ100;
        break;
    case 200:
        sample_rate = BMI423_FEATURE_ODR_FEATURE_ODR_3_HEAD_MOTION_SAMPLE_RATE_HZ200;
        break;
    default:
        sample_rate = BMI423_FEATURE_ODR_FEATURE_ODR_3_HEAD_MOTION_SAMPLE_RATE_HZ100;
    }
    rslt |= bmi423_head_motion_reg_set_feature_odr_3(sample_rate, &s->dev);
    return rslt;
}

static void bmi423_send_hmc_calib_event(sensor_bmi423_t *s)
{
    sensor_bmi423_hmc_calib_t *msg = pnew(sensor_bmi423_hmc_calib_t);
    msg->event = BMI423_HMC_CALIB_EVT_DO_NOD;
    (void)sensor_send_event(s->sensor_id, SENSOR_BMI423_HMC_CALIB, msg);
}

/**
 * @brief Trigger the head orientation calibration process for the BMI423 sensor
 * 
 * @param s Pointer to the BMI423 sensor structure containing device information
 * @return int8_t Returns BMI423_OK (0) on success, or BMI423 error code on failure
 */
static int8_t bmi423_trigger_head_orientation_calibration(sensor_bmi423_t *s, bmi423_head_orientation_calibration_mode_t mode)
{
    int8_t rslt = BMI423_OK;
    uint8_t prev_calib_status = 0XFF;
    uint8_t calib_retry_count = 0;
    uint8_t calib_started = 0;
    uint8_t calib_failed = 0;
    uint8_t calib_max_retry_times = 0;
    uint8_t generic_int4_ctrl;
    uint8_t feature_io_sync = 1;
    struct bmi423_hmc_calib_params hmc_calib_param;
    struct bmi423_semi_calib_vector_input semi_calib_vector;
    struct bmi423_hmc_input hmc_input;

    rslt |= bmi423_map_interrupt(s, FALSE);


    rslt |= bmi423_sig_get_generic_interrupt_4_ctrl(&generic_int4_ctrl, &s->dev);
    generic_int4_ctrl = BMI423_ENABLE;
    rslt |= bmi423_sig_set_generic_interrupt_4_ctrl(generic_int4_ctrl, &s->dev);
    bmi423_delay_us(1000, s);
    rslt |= bmi423_reg_clear_feat_eng_sync(feature_io_sync, &s->dev);

    BMI423_LOG_INFO("BMI423 Enable Generic Interrupt 4 Success");

    rslt = bmi423_head_motion_reg_get_hmc_calib_params(&hmc_calib_param, &s->dev);

    switch(mode) {
    case BMI423_HEAD_ORIENTATION_AUTOMATE_CALIBRATION:
        hmc_calib_param.mode = BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_MODE_DYNAMIC_CALIBRATION;
        calib_max_retry_times = 3;
        BMI423_LOG_INFO("Trigger head orientation automate calibration");
        break;
    case BMI423_HEAD_ORIENTATION_SEMI_AUTOMATE_CALIBRATION:
        hmc_calib_param.mode = BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_MODE_SEMI_AUTOMATIC_CALIBRATION;
        calib_max_retry_times = 0; /* we don't expect calibration failed under semi-automate calibration */
        BMI423_LOG_INFO("Trigger head orientation semi-automate calibration");
        semi_calib_vector.vector_x0 = BMI423_SEMI_CALIBRATION_VECTOR_X_0;
        semi_calib_vector.vector_x1 = BMI423_SEMI_CALIBRATION_VECTOR_X_1;
        semi_calib_vector.vector_x2 = BMI423_SEMI_CALIBRATION_VECTOR_X_2;
        rslt |= bmi423_set_semi_calib_vector(&semi_calib_vector, &s->dev);
        break;
    case BMI423_HEAD_ORIENTATION_MANUAL_CALIBRATION:
        hmc_calib_param.mode = BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_MODE_FEED_HMC_CORRECTION_INPUT;
        calib_max_retry_times = 0; /* we don't expect calibration failed under manual calibration */
        BMI423_LOG_INFO("Trigger head orientation manual calibration");
        /* HMC will be stored in sensor when powered on. */
        if (!s->triggered_hmc) {
            hmc_input.hmc_input_x = s->hmc_data.hmc_output_x;
            hmc_input.hmc_input_y = s->hmc_data.hmc_output_y;
            hmc_input.hmc_input_z = s->hmc_data.hmc_output_z;
            hmc_input.hmc_input_w = s->hmc_data.hmc_output_w;
            rslt |= bmi423_set_hmc_input(&hmc_input, &s->dev);
        }
        break;
    default:
        BMI423_LOG_ERROR("Invalid head orientation calibration mode: %u", mode);
        rslt = BMI423_E_INVALID_MODE;
        goto exit;
    }
    hmc_calib_param.calib_trigger = BMI423_ENABLE;
    rslt |= bmi423_head_motion_reg_set_hmc_calib_params(&hmc_calib_param, &s->dev);
    //start_tick = xTaskGetTickCount();
    for (;;)
    {

        bmi423_delay_us(5 * 1000, &s->dev);
        rslt |= bmi423_head_motion_reg_get_hmc_calib_params(&hmc_calib_param, &s->dev);
        if (rslt != BMI423_OK) {
            goto exit;
        }

        if (prev_calib_status == hmc_calib_param.calib_status)
        {
            continue;
        }

        prev_calib_status = hmc_calib_param.calib_status;

        /* Calibration Status Changed */
        switch (hmc_calib_param.calib_status)
        {
            case BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_STATUS_CALIB_NOT_DONE:
                BMI423_LOG_ERROR("HMC calibration not completed: output status: %u", hmc_calib_param.calib_status);

                if (calib_started)
                {
                    /*
                     * Note : Status reverted to NOT_DONE after having started.
                     *        Firmware automatically cleared calib_trigger once the HMC logic runs.
                     *        Re-trigger calibration as per firmware specification.
                     */

                    if (calib_retry_count >= calib_max_retry_times)
                    {
                        BMI423_LOG_ERROR("HMC calibration is not fully completed in all %u retries. Exiting.",
                               calib_retry_count);
                        calib_failed = BMI423_CALIB_FAILED;
                        break;
                    }

                    calib_retry_count++;
                    calib_started = 0;

                    rslt |= bmi423_head_motion_reg_get_hmc_calib_params(&hmc_calib_param, &s->dev);
  

                    hmc_calib_param.calib_trigger = BMI423_ENABLE;

                    rslt |= bmi423_head_motion_reg_set_hmc_calib_params(&hmc_calib_param, &s->dev);

                    prev_calib_status = 0xFF; /* Reset guard to detect next transition */
                    BMI423_LOG_INFO("HMC calibration re-triggered");
                }

                break;

            case BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_STATUS_CALIB_STARTED:
                calib_started = BMI423_CALIB_STARTED;
                BMI423_LOG_INFO("HMC calibration started: output status: %u", hmc_calib_param.calib_status);
                break;

            case BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_STATUS_CALIB_STATIC_COMPLETED:
                BMI423_LOG_INFO("HMC calibration Static Completed: output status: %u", hmc_calib_param.calib_status);
                BMI423_LOG_INFO("Do a nod movement");
                bmi423_send_hmc_calib_event(s);
                break;

            case BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_STATUS_CALIB_FULL_COMPLETED:
                BMI423_LOG_INFO("HMC calibration Full Completed: output status: %u", hmc_calib_param.calib_status);
                break;

            default:
                break;
        }

        if (calib_failed ||
            (hmc_calib_param.calib_status == BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_STATUS_CALIB_FULL_COMPLETED))
        {
            if (hmc_calib_param.calib_status == BMI423_HMC_INPUT_CFG_HMC_CALIB_PARAMS_CALIB_STATUS_CALIB_FULL_COMPLETED)
            {
                BMI423_LOG_INFO("HMC calibration Full Completed: output status: %u", hmc_calib_param.calib_status);
            }

            break;
        }
    }

    if (calib_failed) {
        rslt = BMI423_E_INVALID_MODE;
        BMI423_LOG_ERROR("HMC calibration failed!");
    } else {
        BMI423_LOG_INFO("HMC calibration successful!");
    }

exit:
    rslt |= bmi423_map_interrupt(s, TRUE);
    return rslt;
}

static int8_t sensor_bmi423_read_hmc_params(sensor_id_t sensor_id)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);

    if (!s) {
        return BMI423_E_NULL_PTR;
    }

    if (bmi423_get_hmc_output(&s->hmc_data, &s->dev) != BMI423_OK) {
        return BMI423_E_COM_FAIL;
    }
    return BMI423_OK;
}

void sensor_bmi423_set_hmc_params(sensor_id_t sensor_id, struct bmi423_hmc_output *hmc_data)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);
    if (!s) {
        return;
    }

    s->hmc_data = *hmc_data;
}

void sensor_bmi423_get_hmc_params(sensor_id_t sensor_id, struct bmi423_hmc_output *hmc_data)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);
    if (!s) {
        return;
    }

    *hmc_data = s->hmc_data;
}

#endif

static int8_t bmi423_set_no_motion_param(sensor_bmi423_t *s)
{
    int8_t rslt = BMI423_OK;
    struct bmi423_feature_odr_1 feat_odr = { 0 };
    struct bmi423_gen_int_nomo_3 nomot_conf = { 0 };

    rslt = bmi423_reg_get_feature_odr_1(&feat_odr, &s->dev);
    feat_odr.rate_nomo = BMI423_NO_MOTION_SAMPLE_RATE;
    rslt |= bmi423_reg_set_feature_odr_1(&feat_odr, &s->dev);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Set No Motion Rate Failed! %d", rslt);
    }

    rslt = bmi423_reg_get_gen_int_nomo_3(&nomot_conf, &s->dev);
    nomot_conf.duration_nomo = BMI423_NO_MOTION_DURATION;
    nomot_conf.wait_time_nomo = BMI423_NO_MOTION_WAIT_TIME;
    rslt |= bmi423_reg_set_gen_int_nomo_3(&nomot_conf, &s->dev);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Set No Motion Configuration Failed! %d", rslt);
    }

    return rslt;
}

static int8_t bmi423_set_fifo_config(sensor_bmi423_t *s, bool enable)
{
    int8_t rslt = BMI423_OK;
    struct bmi423_fifo_conf fifo_conf = { 0 };
    fifo_conf.fifo_stop_on_full = BMI423_USR_FIFO_CONF_FIFO_STOP_ON_FULL_DISABLE;
    fifo_conf.fifo_en =
        enable ? BMI423_USR_FIFO_CONF_FIFO_EN_ENABLE : BMI423_USR_FIFO_CONF_FIFO_EN_DISABLE;

    fifo_conf.fifo_acc_en = BMI423_USR_FIFO_CONF_FIFO_ACC_EN_ENABLE;
#if BMI423_USING_UNIFY_FRAME_LENGTH
    fifo_conf.fifo_gyr_en = BMI423_USR_FIFO_CONF_FIFO_GYR_EN_ENABLE;
#else
    if (s->gyro_enabled) {
        fifo_conf.fifo_gyr_en = BMI423_USR_FIFO_CONF_FIFO_GYR_EN_ENABLE;
    }
#endif

    fifo_conf.fifo_sensor_time = BMI423_USR_FIFO_CONF_FIFO_SENSOR_TIME_EACH_FRAME;
    rslt = bmi423_reg_set_fifo_conf(&fifo_conf, &s->dev);

    return rslt;
}

static int8_t bmi423_set_wm(sensor_bmi423_t *s)
{
    int8_t rslt = BMI423_OK;
    uint16_t fifo_wm = 0;

    uint8_t frame_count = BMI423_EXPECTED_FIFO_FRAMES;
#if BMI423_USING_UNIFY_FRAME_LENGTH
    uint8_t frame_length = BMI423_FRAME_LENGTH;
#else
    uint8_t frame_length = s->gyro_enabled ? BMI423_FRAME_LENGTH : BMI423_FRAME_LENGTH_WITHOUT_GYRO;
#endif

    fifo_wm = (frame_count * frame_length) / 2; /* bytes -> word */


    rslt = bmi423_reg_set_fifo_watermark(fifo_wm, &s->dev);

    return rslt;
}


int8_t bmi423_combine_imu_time_data(struct bmi423_imu_time_data *imu_time_data, const uint8_t *data)
{
    /* Function execution status */
    int8_t result = BMI423_OK;

    if (NULL == imu_time_data)
    {
        result = BMI423_E_NULL_PTR;
    }
    else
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
        imu_time_data->temp_data = (int16_t)(data[24] | ((int16_t)data[25] << 8));
    }

    return result;
}

#if BMI423_DUMP_REGISTER
static void bmi423_dump_register(sensor_bmi423_t *s)
{
    int8_t ret = BMI423_OK;
    uint8_t reg_map[] = {
        BMI423_REG_USR_CHIP_ID,              //0x00
        BMI423_REG_USR_ERR_REG,              //0x07
        BMI423_REG_USR_STATUS,               //0x08
        BMI423_REG_USR_ACC_DATA_X_LSB,       //0x09
        BMI423_REG_USR_ACC_DATA_X_MSB,       //0x0a
        BMI423_REG_USR_ACC_DATA_Y_LSB,       //0x0b
        BMI423_REG_USR_ACC_DATA_Y_MSB,       //0x0c
        BMI423_REG_USR_ACC_DATA_Z_LSB,       //0x0d
        BMI423_REG_USR_ACC_DATA_Z_MSB,       //0x0e
        BMI423_REG_USR_GYR_DATA_X_LSB,       //0x0f
        BMI423_REG_USR_GYR_DATA_X_MSB,       //0x10
        BMI423_REG_USR_GYR_DATA_Y_LSB,       //0x11
        BMI423_REG_USR_GYR_DATA_Y_MSB,       //0x12
        BMI423_REG_USR_GYR_DATA_Z_LSB,       //0x13
        BMI423_REG_USR_GYR_DATA_Z_MSB,       //0x14
        BMI423_REG_USR_TEMP_DATA,            //0x15
        BMI423_REG_USR_SENSORTIME_DATA_LSB,  //0x16
        BMI423_REG_USR_SENSORTIME_DATA_MSB,  //0x17
        BMI423_REG_USR_FEATURE_STATUS_0,     //0x1b
        BMI423_REG_USR_FEATURE_STATUS_1,     //0x1c
        BMI423_REG_USR_FEATURE_IO_0,         //0x1f
        BMI423_REG_USR_FEATURE_IO_1,         //0x20
        BMI423_REG_USR_FEATURE_IO_2,         //0x21
        BMI423_REG_USR_FIFO_FILL_LVL,        //0x23
        BMI423_REG_USR_ACC_CONF,             //0x26
        BMI423_REG_USR_GYR_CONF,             //0x27
        BMI423_REG_USR_ALT_ACC_CONF,         //0x2a
        BMI423_REG_USR_ALT_GYR_CONF,         //0x2b
        BMI423_REG_USR_ALT_CONF,             //0x2c
        BMI423_REG_USR_ALT_STATUS,           //0x2d
        BMI423_REG_USR_FIFO_WATERMARK,       //0x30
        BMI423_REG_USR_FIFO_CONF,            //0x31
        BMI423_REG_USR_IO_INT_CTRL,          //0x33
        BMI423_REG_USR_INT_CONF,             //0x34
        BMI423_REG_USR_INT_MAP_HW,           //0x35
        BMI423_REG_USR_FEAT_ENG_GLOB_CTRL,   //0x3a
        BMI423_REG_USR_FEAT_ENG_STATUS,      //0x3f
        BMI423_REG_USR_IO_IF_CONF,           //0x49
        BMI423_REG_USR_LEG_ERR_REG,          //0x54
        BMI423_REG_USR_LEG_STATUS,           //0x55
        BMI423_REG_USR_LEGACY_CONF,          //0x7b
        BMI423_REG_USR_PWR_CONF,             //0x7c
    };
    uint8_t dma_reg_map[] = {};
    uint8_t data[2];
    for (uint8_t i = 0; i < sizeof(reg_map) / sizeof(reg_map[0]); i++) {
        ret = bmi423_get_regs(reg_map[i], data, 2, &s->dev);
        BMI423_LOG_INFO("#DUMP REG# @0x%02x <0x%02x%02x> ret %d", reg_map[i], data[1], data[0], ret);
    }
    for (uint8_t i = 0; i < sizeof(dma_reg_map) / sizeof(dma_reg_map[0]); i++) {
        ret = bmi423_get_dma_regs(dma_reg_map[i], data, 2, &s->dev);
        BMI423_LOG_INFO("#DUMP REG# dma @0x%02x <0x%02x%02x> ret %d", dma_reg_map[i], data[1], data[0], ret);
    }
}
#endif

static bool bmi423_enable_configured_features(sensor_bmi423_t *s)
{
    int8_t rslt;

    if (s->enable_no_motion) {
        rslt = bmi423_enable_disable_feature(s, BMI423_NO_MOTION_FEATURE, BMI423_ENABLE);
        if (rslt != BMI423_OK) {
            BMI423_LOG_ERROR("Enable No Motion Failed %d", rslt);
            return FALSE;
        }
        BMI423_LOG_INFO("BMI423 Enable No Motion Success");
    }

    if (s->enable_any_motion) {
        rslt = bmi423_enable_disable_feature(s, BMI423_ANY_MOTION_FEATURE, BMI423_ENABLE);
        if (rslt != BMI423_OK) {
            BMI423_LOG_ERROR("Enable Any Motion Failed %d", rslt);
            return FALSE;
        }
        BMI423_LOG_INFO("BMI423 Enable Any Motion Success");
    }
#if BMI423_ENABLE_STEP_COUNTER
    if (s->enable_step_counter) {
        rslt = bmi423_enable_disable_feature(s, BMI423_STEP_COUNTER_FEATURE, BMI423_ENABLE);
        if (rslt != BMI423_OK) {
            BMI423_LOG_ERROR("Enable Step Counter Failed %d", rslt);
            return FALSE;
        }
        BMI423_LOG_INFO("BMI423 Enable Step Counter Success");
    }
#endif

#if BMI423_ENABLE_TAP
    if (s->enable_tap) {
        rslt = bmi423_map_tap_detector_interrupt(s, TRUE);
        if (rslt != BMI423_OK) {
            BMI423_LOG_ERROR("Map tap interrupt failed %d", rslt);
            return FALSE;
        }
        rslt = bmi423_enable_disable_feature(s, BMI423_TAP_FEATURE, BMI423_ENABLE);
        if (rslt != BMI423_OK) {
            BMI423_LOG_ERROR("Configure tap feature failed %d", rslt);
            return FALSE;
        }
        BMI423_LOG_INFO("BMI423 Enable Tap Feature ret %d", rslt);
    }
#endif

#if BMI423_ENABLE_HEAD_ORIENTATION
    if (s->enable_head_orientation) {
        rslt = bmi423_enable_disable_feature(s, BMI423_HEAD_ORIENTATION_FEATURE, BMI423_ENABLE);
        if (rslt != BMI423_OK) {
            BMI423_LOG_ERROR("Enable Head Orientation Failed %d", rslt);
            return FALSE;
        }
        BMI423_LOG_INFO("BMI423 Enable Head Orientation Success");
    }
#endif

    return TRUE;
}

/**
 * @brief Called by framework when bus is powered on.  
 *      Initialises sensor to required ODR interval, optionally enable interrupt 
 * @param bus_id Bus ID
 * @param sensor_id Sensor ID 
 * @return SENSOR_STATUS_SUCCESS if the sensor powered on properly, SENSOR_STATUS_HW_ERROR if it was not 
 */
static sensor_status_t sensor_bmi423_on(bus_id_t bus_id, sensor_id_t sensor_id)
{
    BMI423_LOG_INFO("sensor %d", sensor_id);
    BMI423_LOG_INFO("BMI423 SENSOR INITIAL version %d.%d.%d", BMI423_DRIVER_MAJOR, BMI423_DRIVER_MINOR, BMI423_DRIVER_REV);

    int8_t rslt = BMI423_OK;
    uint8_t patch_version[2] = {0, 0};
    uint8_t feat_engine[2] = { 0x00, 0x00 };


    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);

    if (s->fifo_mode) {
        feat_engine[1] = 0x20; /* max FIFO size 1K */
    } else {
        feat_engine[1] = 0x00; /* disable FIFO */
    }

    /* Check which type of bus is used */
    s->is_spi = bus_get_type(bus_id) == BUS_TYPE_SPI ? 1 : 0;

    s->fifo_time_last = 0;
    s->fifo_time_carry = 0;
    
    bmi423_intf_init(s);
    
    BMI423_LOG_INFO("STEP 1: Initialization Sensor");

    rslt = bmi423_init(&s->dev);

    BMI423_LOG_INFO("STEP 2: Soft Reset Sensor");

    rslt |= bmi423_reg_set_cmd(BMI423_USR_CMD_CMD_SOFTRESET, &s->dev);

    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("BMI423 soft reset failed or init failed: %d", rslt);
        return SENSOR_STATUS_FAILED;
    }
    
    bmi423_delay_us(5 * 1000, s); // wait for 5ms after soft reset
    
    BMI423_LOG_INFO("STEP 3: Uploading RAM patch...");
    rslt = bmi423_set_regs(BMI423_REG_USR_FEAT_ENG_GLOB_CTRL, feat_engine, 2, &s->dev);
    rslt |= bmi423_upload_ram_patch(bmi423_ram_patch_config_array_hearable,
                                   bmi423_ram_patch_config_array_hearable_size,
                                   &s->dev);
    
    feat_engine[0] = 0x03;
    rslt |= bmi423_set_regs(BMI423_REG_USR_FEAT_ENG_GLOB_CTRL, feat_engine, 2, &s->dev);
    bmi423_delay_us(10 * 1000, s);
    
    rslt |= bmi423_get_dma_regs(RAM_PATCH_VERSION_REGISTER, patch_version, sizeof(patch_version), &s->dev);

    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("BMI423 RAM Patch Load Failed %d", rslt);
        return SENSOR_STATUS_FAILED;
    }

    if ((patch_version[1] == RAM_PATCH_VERSION_H) && (patch_version[0] == RAM_PATCH_VERSION_L)) {
        BMI423_LOG_INFO("Check ram patch version pass");
    } else {
        BMI423_LOG_ERROR("Check ram patch version failed");
        rslt = SENSOR_STATUS_FAILED;
    }

    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("BMI423 RAM patch upload failed: %d", rslt);
        return SENSOR_STATUS_FAILED;
    }

    BMI423_LOG_INFO("Initialization successful, now configuring sensor");

    BMI423_LOG_INFO("STEP 4: Set ODR %d", s->interval);

    // always on

    s->interval = s->interval == 0 ? BMI423_SAMPLE_RATE : s->interval;
#if BMI423_ENABLE_HEARTBEAT
    s->heartbeat_timeout_us = bmi423_heartbeat_timeout_from_odr(s->interval);
#endif
    uint8_t odr = bmi423_match_odr(s->interval);



    rslt = bmi423_set_sensor_odr_config(s, odr);

    rslt |= bmi423_enable_disable_sensor(s, TRUE, BMI423_ACCEL | BMI423_GYRO);

    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Set ODR failed");
        return SENSOR_STATUS_FAILED;
    }

    s->gyro_enabled = TRUE;

    BMI423_LOG_INFO("STEP 5: Config interrupt");
    rslt = bmi423_config_interrupt(s);

    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("BMI423 config interrupt failed");
        return SENSOR_STATUS_FAILED;
    }

    BMI423_LOG_INFO("STEP 6: No Motion Any Motion Params Configuration");

    rslt = bmi423_set_no_motion_param(s);
    rslt |= bmi423_set_any_motion_param(s);
    rslt |= bmi423_set_step_counter_param(s);
#if BMI423_ENABLE_HEAD_ORIENTATION
    uint8_t gyro_offset_calib_setting_reg_addr = 0x6f;
    uint8_t buf[2] = {0, 0};
    struct bmi423_hmc_calib_params cali_config;
    rslt |= bmi423_get_dma_regs(gyro_offset_calib_setting_reg_addr, buf, sizeof(buf), &s->dev);
    buf[0] = BST_SET_VAL_BIT(buf[0], 0); /* restore gyro calibrator offset from the output */
    rslt |= bmi423_set_dma_regs(gyro_offset_calib_setting_reg_addr, buf, sizeof(buf), &s->dev);
    rslt |= bmi423_head_motion_reg_get_hmc_calib_params(&cali_config, &s->dev);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Get HMC calibration params failed: %d", rslt);
        return SENSOR_STATUS_FAILED;
    }
    cali_config.initial_head_corr_en = 0;
    rslt = bmi423_head_motion_reg_set_hmc_calib_params(&cali_config, &s->dev);
    rslt |= bmi423_set_head_orientation_param(s);
#endif
    rslt |= bmi423_map_generic_interrupt(s, FALSE);

    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Set motion params failed");
        return SENSOR_STATUS_FAILED;
    }
    if (!bmi423_enable_configured_features(s)) {
        return SENSOR_STATUS_FAILED;
    }

#if 0 /* Only for testing head orientation calibration feature locally */
    for (int i = 0; i < 4; i++) {
        BMI423_LOG_INFO("Wait i %d", i);
        bmi423_delay_us(1 * 1000 * 1000, s); // wait for 1s to stabilize sensor
    }
    BMI423_LOG_INFO("Trigger head orientation calibration");
    rslt = bmi423_trigger_head_orientation_calibration(s, BMI423_HEAD_ORIENTATION_AUTOMATE_CALIBRATION);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Trigger head orientation calibration failed %d", rslt);
    } else {
        BMI423_LOG_INFO("Head orientation calibration completed");
        s->triggered_hmc = TRUE;
    }
#endif

#if BMI423_DEBUG_HEAD_GESTURE
    struct bmi423_hmc_output hmc_data;
    hmc_data.hmc_output_x = BMI423_MANUAL_CALIBRATION_VECTOR_X;
    hmc_data.hmc_output_y = BMI423_MANUAL_CALIBRATION_VECTOR_Y;
    hmc_data.hmc_output_z = BMI423_MANUAL_CALIBRATION_VECTOR_Z;
    hmc_data.hmc_output_w = BMI423_MANUAL_CALIBRATION_VECTOR_W;
    sensor_bmi423_set_hmc_params(sensor_id, &hmc_data);
    rslt = bmi423_trigger_head_orientation_calibration(s, BMI423_HEAD_ORIENTATION_MANUAL_CALIBRATION);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Inject fake calibrator params failed");
    } else {
        s->triggered_hmc = TRUE;
    }
#endif
    rslt = bmi423_map_interrupt(s, TRUE);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Map interrupt failed");
        return SENSOR_STATUS_FAILED;
    }

    if (s->fifo_mode) {
        rslt = bmi423_set_fifo_config(s, TRUE);
        rslt |= bmi423_set_wm(s);
    }

#if BMI423_ENABLE_HEAD_ORIENTATION
    rslt = sensor_bmi423_read_hmc_params(sensor_id);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Read HMC params failed %d", rslt);
        return SENSOR_STATUS_FAILED;
    }
#endif


#if BMI423_ENABLE_HEARTBEAT
    bmi423_heartbeat_arm(s);
#endif
#if BMI423_DUMP_REGISTER
    bmi423_dump_register(s);
#endif
    return SENSOR_STATUS_SUCCESS;

}

/**
 * @brief Called by framework when bus is about to be powered off.  
 *      Puts sensor into power down mode 
 * @param bus_id  Bus ID
 * @param sensor_id Sensor ID
 * @return SENSOR_STATUS_SUCCESS if sensor powered off correctly
 */
static sensor_status_t sensor_bmi423_off(__attribute__((unused)) bus_id_t bus_id, sensor_id_t sensor_id)
{
    BMI423_LOG_INFO("off bmi423");
    int8_t rslt = BMI423_OK;
    
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);

#if BMI423_ENABLE_HEARTBEAT
    bmi423_heartbeat_stop(s);
#endif
    /* Deconfigure PIO for interrupts on edges */
    if (s->use_interrupt) {
        rslt = bmi423_map_interrupt(s, FALSE);
        rslt |= bmi423_map_generic_interrupt(s, FALSE);
        BMI423_LOG_INFO("deconfig interrupt BMI423");
        rslt = bmi423_deconfig_interrupt(s);
        if (rslt != BMI423_OK) {
            BMI423_LOG_ERROR("deconfig interrupt failed");
            return SENSOR_STATUS_FAILED;
        }
    }
    BMI423_LOG_INFO("Disable sensor");
    rslt = bmi423_enable_disable_sensor(s, FALSE, BMI423_ACCEL | BMI423_GYRO);
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Disable sensor failed");
        return SENSOR_STATUS_FAILED;
    }

    BMI423_LOG_INFO("Disable Feature");
    if (s->enable_no_motion) {
        rslt = bmi423_enable_disable_feature(s, BMI423_NO_MOTION_FEATURE, BMI423_DISABLE);
        s->enable_no_motion = FALSE;
    }
    if (s->enable_any_motion) {
        rslt |= bmi423_enable_disable_feature(s, BMI423_ANY_MOTION_FEATURE, BMI423_DISABLE);
        s->enable_any_motion = FALSE;
    }
#if BMI423_ENABLE_HEAD_ORIENTATION
    rslt |= bmi423_enable_disable_feature(s, BMI423_HEAD_ORIENTATION_FEATURE, BMI423_DISABLE);
#endif
    if (s->fifo_mode) {
        rslt |= bmi423_set_fifo_config(s, FALSE);
        rslt |= bmi423_flush_fifo(&s->dev);
        s->fifo_mode = FALSE;
    }
    if (rslt != BMI423_OK) {
        BMI423_LOG_ERROR("Disable Feature Failed");
        return SENSOR_STATUS_FAILED;
    }

    return SENSOR_STATUS_SUCCESS;
}
#if BMI423_SUPPORT_ALGORITHM
static bool bmi423_handle_algo_bus_operation(sensor_bmi423_t *s, int key, uint32_t *value)
{
    int8_t rslt = BMI423_OK;
    struct algo_transfer_data *bus_data = (struct algo_transfer_data *)value;

    if (bus_data->len > 2) {
        BMI423_LOG_INFO("bmi423 driver cannot handle algo read > 2 bytes. real %d", bus_data->len);
        return FALSE;
    }

    if (key == SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_WRITE) {
        rslt = bmi423_set_regs(bus_data->reg_addr, bus_data->buf, bus_data->len, &s->dev);
        BMI423_LOG_VERBOSE("bmi423 algo write reg 0x%02x <0x%02x 0x%02x> len %d rslt: %d", bus_data->reg_addr, bus_data->buf[0], bus_data->buf[1],  bus_data->len, rslt);
    } else {
        rslt = bmi423_get_regs(bus_data->reg_addr, bus_data->buf, bus_data->len, &s->dev);
        BMI423_LOG_VERBOSE("bmi423 algo read reg 0x%02x <0x%02x 0x%02x> len %d rslt: %d", bus_data->reg_addr, bus_data->buf[0], bus_data->buf[1],  bus_data->len, rslt);
    }

    memcpy((void *)&s->algo_operate_sensor, (void *)bus_data, sizeof(*bus_data));

    return rslt == BMI423_OK;
}
#endif
static bool bmi423_handle_odr_request(sensor_id_t sensor_id, uint32_t value)
{
    int8_t ret = BMI423_OK;
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);
    BMI423_LOG_INFO("Set ODR interval to %u", value);
        
    if (value == BMI423_ODR_IN_HZ_OFF) {
        ret = bmi423_map_interrupt(s, FALSE);

        s->interval = 0;
#if BMI423_ENABLE_HEARTBEAT
        s->heartbeat_timeout_us = 0;
        bmi423_heartbeat_stop(s);
#endif
        return (ret == BMI423_OK);
    }
    
#if BMI423_ENABLE_HEAD_ORIENTATION
    s->interval = BMI423_SAMPLE_RATE;
#else
    s->interval = value;
    value = bmi423_match_odr(value);
#endif

#if BMI423_ENABLE_HEARTBEAT
    s->heartbeat_timeout_us = bmi423_heartbeat_timeout_from_odr(s->interval);
#endif

    if (sensor_is_on(sensor_id)) {
        ret = bmi423_set_sensor_odr_config(s, value);
        BMI423_RETURN_ON_FAIL_BOOL(ret, "bmi423_set_sensor_odr_config failed");
        ret = bmi423_map_interrupt(s, TRUE);
        BMI423_RETURN_ON_FAIL_BOOL(ret, "bmi423_map_interrupt failed");
#if BMI423_ENABLE_HEARTBEAT
        bmi423_heartbeat_arm(s);
#endif
    }
    return TRUE;
}

static bool bmi423_handle_feature_config(sensor_bmi423_t *s,
                                         sensor_id_t sensor_id,
                                         sensor_config_key_t key,
                                         uint32_t value,
                                         bool *handled)
{
    int8_t ret = BMI423_OK;

    *handled = TRUE;
    switch ((int)key)
    {
        case SENSOR_CONFIG_POWER_MODE:
            ret = bmi423_set_power_mode(s, (sensor_power_mode_t)value);
            return (ret == BMI423_OK);
        case SENSOR_CONFIG_BMI423_MOTION_DETECT_MODE:
            s->enable_any_motion = value;
            ret = bmi423_enable_disable_feature(s, BMI423_ANY_MOTION_FEATURE, value);
            return (ret == BMI423_OK);
        case SENSOR_CONFIG_BMI423_NO_MOTION_MODE:
            s->enable_no_motion = value;
            ret = bmi423_enable_disable_feature(s, BMI423_NO_MOTION_FEATURE, value);
            return (ret == BMI423_OK);
#if BMI423_DUMP_REGISTER
        case SENSOR_CONFIG_BMI423_DUMP_REGISTER:
            bmi423_dump_register(s);
            return TRUE;
#endif
#if BMI423_ENABLE_HEAD_ORIENTATION
        case SENSOR_BMI423_ENABLE_DISABLE_HEAD_ORIENTATION:
            if (value == TRUE) {
                if (!s->gyro_enabled) {
                    BMI423_LOG_INFO("Gyro is not enabled, first enable Gyro");
                    ret = bmi423_enable_disable_sensor(s, TRUE, BMI423_GYRO);
                    BMI423_RETURN_ON_FAIL_BOOL(ret, "bmi423_enable_disable_sensor failed");
                }
                ret = bmi423_enable_disable_feature(s, BMI423_HEAD_ORIENTATION_FEATURE, value);
                if (s->triggered_hmc) {
                    ret |= bmi423_trigger_head_orientation_calibration(s, BMI423_HEAD_ORIENTATION_MANUAL_CALIBRATION);
                }
                return (ret == BMI423_OK);
            } else {
                ret = bmi423_enable_disable_feature(s, BMI423_HEAD_ORIENTATION_FEATURE, value);
                return (ret == BMI423_OK);
            }            
        case SENSOR_BMI423_HEAD_ORIENTATION_CALIBRATE:
            ret = bmi423_trigger_head_orientation_calibration(s, (bmi423_head_orientation_calibration_mode_t)value);
            if (ret == BMI423_OK) {
                ret = sensor_bmi423_read_hmc_params(sensor_id);
                s->triggered_hmc = TRUE;
            }
            return (ret == BMI423_OK);
#endif
        case SENSOR_BMI423_ENABLE_DISABLE_GYRO:
            ret = bmi423_enable_disable_sensor(s, value, BMI423_GYRO);
            if (ret == BMI423_OK) {
                s->gyro_enabled = value;
            }
#if !BMI423_USING_UNIFY_FRAME_LENGTH
            if (s->fifo_mode) {
                ret |= bmi423_set_fifo_config(s, TRUE);
                ret |= bmi423_set_wm(s);
            }
#endif
            return (ret == BMI423_OK);
#if BMI423_ENABLE_STEP_COUNTER
        case SENSOR_BMI423_STEP_COUNTER_ENABLE:
            ret = bmi423_enable_disable_feature(s, BMI423_STEP_COUNTER_FEATURE, value);
            return (ret == BMI423_OK);
#endif
#if BMI423_ENABLE_TAP
        case SENSOR_BMI423_TAP_ENABLE:
            ret = bmi423_enable_disable_feature(s, BMI423_TAP_FEATURE, value);
            if (ret == BMI423_OK) {
                ret = bmi423_map_tap_detector_interrupt(s, value);
            }
            if (ret == BMI423_OK) {
                s->enable_tap = value;
            }
            return (ret == BMI423_OK);
#endif
        case SENSOR_CONFIG_BMI423_DATA_BULK_MODE:
            s->fifo_mode = true;
            return TRUE;
#if BMI423_SUPPORT_ALGORITHM
        case SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_WRITE:
        case SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_READ:
            return bmi423_handle_algo_bus_operation(s, (int)key, &value);
#endif
        default:
            *handled = FALSE;
            return FALSE;
    }
}

/**
 * @brief Called by framework to read a configuration key
 * @param sensor_id  Sensor ID 
 * @param key Configuration Key
 * @param value Configuration value
 * @return TRUE if configuration was read successfully. FALSE if it was not
 */
static bool sensor_bmi423_get_config(__attribute__((unused)) sensor_id_t sensor_id, sensor_config_key_t key, uint32_t *value)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);
    assert(s);
    uint32_t data_raw_buffer_size = BMI423_MAX_ELEMENTS_TO_READ * BMI423_FRAME_LENGTH + 2; /* 2 is the maximum dummy bytes */

    if (s == NULL) {
        return FALSE;
    }

    switch ((int)key)
    {
        /* Provide I2C address of sensor */
        case SENSOR_CONFIG_I2C_ADDR:
            *value = BMI423_I2C_ADDRESS;
            return TRUE;

        /* Provide SPI chip-select PIO */
        case SENSOR_CONFIG_SPI_CS_PIO:
            if (s->spi_cs_pio_valid)
            {
                *value = s->spi_cs_pio;
                return TRUE;
            }
            else    
                return FALSE;

        /* Provide SPI mode */
        case SENSOR_CONFIG_SPI_MODE:
            *value = 0;
            return TRUE;

        /* Provide I2C clock speed */
        case SENSOR_CONFIG_I2C_RATE_KHZ:
            *value = BMI423_I2C_SPEED_KHZ;
            return TRUE;

        /* Provide SPI clock speed */
        case SENSOR_CONFIG_SPI_RATE_KHZ:
            *value = 5000;
            return TRUE;

        /* Provide FIFO element type this driver will generate */
        case SENSOR_CONFIG_FIFO_ELEMENT_TYPE:
            *value = (s->fifo_mode) ? SENSOR_FIFO_TYPE_TS_XYZx2_TEMP_INT32 : SENSOR_FIFO_TYPE_TS_XYZx3_QUATERNION_INT32_TEMP;
            return TRUE;

        /* Number of entries to store in a buffer. */
        case SENSOR_CONFIG_FIFO_MAX_ELEMENTS:
            *value = (s->fifo_mode) ? BMI423_SENSOR_CONFIG_FIFO_MAX_ELEMENTS :7;
            return TRUE;

        /* Size of buffer required for data reads */
        case SENSOR_CONFIG_RAW_BUFFER_SIZE:
            *value = (s->fifo_mode) ? data_raw_buffer_size : 40;
            return TRUE;

        /* Current ODR interval */
        case SENSOR_CONFIG_BMI423_INTERVAL:
        case SENSOR_CONFIG_DATA_RATE:
            *value = s->interval;
            return TRUE;

        /* Degrees per second configured. */
        case SENSOR_CONFIG_GYRO_DPS:
            *value = BMI423_GYRO_RANGE;
            return TRUE;

        /* angular rate sensitivity in  mdps/LSB */
        case SENSOR_CONFIG_GYRO_SCALE:
        
            *value = float_to_fixed_q10(TO_MDPS((BMI423_GYRO_RANGE * 2.0f)) / (1 << BMI423_SIGNIFICANT_BITS_GYRO));
            return TRUE;

        /* Acceleration full scale value configured. */
        case SENSOR_CONFIG_BMI423_ACCEL_G:
            *value = BMI423_ACC_RANGE;
            return TRUE;
#if BMI423_SUPPORT_ALGORITHM
        case SENSOR_CONFIG_BMI423_ALGO_GET_SENSOR_VALUE:
            memcpy((void *)value, (void *)&s->algo_operate_sensor, sizeof(s->algo_operate_sensor));
            return TRUE;
#endif
        /* Key not known */
        default:
            return FALSE;
    }
}

/**
 * @brief Called by framework to write a configuration key
 * @param sensor_id Sensor ID
 * @param key Configuration key
 * @param value Configuration value
 * @return TRUE if configuration was set successfully. FALSE if it was not 
 */
static bool sensor_bmi423_set_config(sensor_id_t sensor_id, sensor_config_key_t key, uint32_t value)
{
    if (key != SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_WRITE && key != SENSOR_CONFIG_BMI423_ALGO_BUS_OPERATION_READ) {
        BMI423_LOG_INFO("sensor_bmi423_set_config key %u, value %u", key, value);
    }
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);
    bool handled;
    bool handled_result = bmi423_handle_feature_config(s, sensor_id, key, value, &handled);
    if (handled) {
        return handled_result;
    }

    int8_t ret = BMI423_OK;
    switch ((int)key)
    {
        case SENSOR_CONFIG_PERIOD_US:
        {
            if (s->use_interrupt)
            {
                s->use_interrupt = FALSE;
#if BMI423_ENABLE_HEARTBEAT
                bmi423_heartbeat_stop(s);
#endif
                ret = bmi423_map_interrupt(s, FALSE);
                BMI423_RETURN_ON_FAIL_BOOL(ret, "bmi423_map_interrupt failed");
                (void)bmi423_deconfig_interrupt(s);
            }
        }
        return FALSE;  /* Continue with common processing */

        /* Enable interrupt mode on specified PIO */
        case SENSOR_CONFIG_INTERRUPT_PIO:
        {
            /* Turn off periodic reading */
            ret = sensor_configure(sensor_id, SENSOR_CONFIG_PERIOD_US, 0);
            
            /* Enable interrupt immediately */
            s->interrupt_pio = value;
            s->use_interrupt = TRUE;
            ret |= bmi423_config_interrupt(s);
#if BMI423_ENABLE_HEARTBEAT
            s->heartbeat_timeout_us = bmi423_heartbeat_timeout_from_odr(s->interval);
            bmi423_heartbeat_arm(s);
#endif
        }
        return (ret == BMI423_OK);

        /* Configure interrupt pin control */
        case SENSOR_CONFIG_BMI423_INT_PIN_CONTROL:
        {
            assert(value == 1 || value == 2);
            //s->int_ctrl = value;
        }
        return TRUE;

        /* Configure the sensor to use level triggered gpio interrupt */
        case SENSOR_CONFIG_BMI423_LEVEL_TRIGGERED_INT:
        {
            s->use_level_triggered_gpio_int  = value;
        }
        return TRUE;

        case SENSOR_CONFIG_SPI_CS_PIO:
        {
            /* Store PIO to be used for SPI chip-select */
            s->spi_cs_pio = value;
            s->spi_cs_pio_valid = TRUE;
        }
        return TRUE;

        /* Set output data rate interval */
        case SENSOR_CONFIG_BMI423_INTERVAL:
        case SENSOR_CONFIG_DATA_RATE:

        return bmi423_handle_odr_request(sensor_id, value);   

        /* Key not known */
        default:
            return FALSE;
    }
}

static uint8_t interrupt_status[4] = {0, 0, 0, 0};  /* dummy_byte(max 2) + 2 status bytes */
static uint8_t feature_status[4] = {0, 0, 0, 0}; /* dummy_byte (max 2) + 2 feature status bytes */
static uint8_t temp_data[4] = {0, 0, 0, 0}; /* dummy_byte (max 2) + 2 temp data bytes */
#if BMI423_ENABLE_STEP_COUNTER
static uint8_t step_counter_buffer[4 + 2] = {0}; /* dummy_byte (max 2) + 4 step counter bytes */
#endif
#if BMI423_ENABLE_HEAD_ORIENTATION
static bmi423_head_orientation_data_t orientation_data =
                                                        { .x = 0,
                                                        .y = 0,
                                                        .z = 0,
                                                        .w = 0 };
static uint8_t orientation_buffer[16 + 2] = {0};
static uint8_t gyro_calibrator_offset_buffer[14 + 2] = {0};
#endif

/**
 * @brief Called by framework to queue up I2C/SPI transfer
 * @param sensor_id Sensor ID
 * @param raw_data_ptr Raw data pointer where data will be store
 * @param variant UNUSED
 * @return TRUE if data was read successfully. FALSE if it was not
 */
static bool sensor_bmi423_read_setup(sensor_id_t sensor_id, uint8_t *raw_data_ptr, __attribute__((unused)) uint16_t variant)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);

    static const uint8_t int_status_reg = BMI423_REG_USR_INT_STATUS_INT1;
    static const uint8_t data_reg = BMI423_REG_USR_ACC_DATA_X_LSB;
    static const uint8_t feature_status_reg = BMI423_REG_USR_FEATURE_STATUS_0;
    static const uint8_t temp_data_reg = BMI423_REG_USR_TEMP_DATA;

#if BMI423_ENABLE_HEAD_ORIENTATION
    static const uint8_t dma_rx_reg = BMI423_REG_USR_FEATURE_DATA_RX;
    static const uint8_t dma_terminate_val[3] = {BMI423_REG_USR_FEATURE_DATA_CTRL, 0x0, 0x0};
    static const uint8_t head_ori_quat_dma_start_val[3] = {BMI423_REG_USR_FEATURE_DATA_CTRL,
                                    BMI423_HEAD_MOTION_REG_HEAD_MOTION_HO_OUT_X_LSB, 0x40};
    static const uint8_t gyro_calibrator_offset_val[3] = {BMI423_REG_USR_FEATURE_DATA_CTRL, 
                                    BMI423_HEAD_MOTION_REG_GYR_SC_RESULT_GYR_SC_OFFS_X_MSB, 0x40};
#endif
#if BMI423_ENABLE_STEP_COUNTER
    static const uint8_t step_counter_reg = BMI423_REG_USR_FEATURE_STATUS_2;
#endif

    static const uint8_t fifo_data_reg = BMI423_REG_USR_FIFO_DATA;

#if BMI423_ENABLE_HEARTBEAT
    /* Feed heartbeat as soon as read path is entered. */
    bmi423_heartbeat_arm(s);

#endif
    /* Write register address and then read 14 bytes */
    if (sensor_transfer_begin(sensor_id))
    {
        sensor_add_transfer(sensor_id, &int_status_reg, sizeof(int_status_reg), interrupt_status, s->dev.dummy_byte + 2);
        sensor_add_transfer(sensor_id, &feature_status_reg,
                sizeof(feature_status_reg), feature_status, s->dev.dummy_byte + 2);
#if BMI423_ENABLE_HEAD_ORIENTATION
        sensor_add_transfer(sensor_id, head_ori_quat_dma_start_val, sizeof(head_ori_quat_dma_start_val), NULL, 0);
        sensor_add_transfer(sensor_id, &dma_rx_reg, sizeof(dma_rx_reg), orientation_buffer, sizeof(orientation_buffer));
        sensor_add_transfer(sensor_id, dma_terminate_val, sizeof(dma_terminate_val), NULL, 0);

        sensor_add_transfer(sensor_id, gyro_calibrator_offset_val, sizeof(gyro_calibrator_offset_val), NULL, 0);
        sensor_add_transfer(sensor_id, &dma_rx_reg, sizeof(dma_rx_reg), gyro_calibrator_offset_buffer, sizeof(gyro_calibrator_offset_buffer));
        sensor_add_transfer(sensor_id, dma_terminate_val, sizeof(dma_terminate_val), NULL, 0);
#endif

#if BMI423_ENABLE_STEP_COUNTER
        sensor_add_transfer(sensor_id, &step_counter_reg, sizeof(step_counter_reg), step_counter_buffer, s->dev.dummy_byte + 4);
#endif
        if (!s->fifo_mode)
        {
            sensor_add_transfer(sensor_id, &data_reg, sizeof(data_reg), raw_data_ptr, s->dev.dummy_byte + 30);

        } else {
            uint16_t read_frames = BMI423_EXPECTED_FIFO_FRAMES + BMI423_FIFO_REDUNDANT_FRAMES;
            uint16_t frame_length = BMI423_FRAME_LENGTH;
#if !BMI423_USING_UNIFY_FRAME_LENGTH
            frame_length = s->gyro_enabled ? BMI423_FRAME_LENGTH : BMI423_FRAME_LENGTH_WITHOUT_GYRO;
#endif
            uint16_t read_bytes = read_frames * frame_length;
            sensor_add_transfer(sensor_id, &temp_data_reg, sizeof(temp_data_reg), temp_data, s->dev.dummy_byte + 2);
            sensor_add_transfer(sensor_id, &fifo_data_reg,
                    sizeof(fifo_data_reg), raw_data_ptr, s->dev.dummy_byte + read_bytes);
        }
        sensor_transfer_end(sensor_id);
        return TRUE;
    }
    else
        return FALSE;
}

static void sensor_bmi423_combine_raw_data(const uint8_t *ff_buf, int32_t *raw_data)
{
    *raw_data =
      (int32_t)((int32_t)((uint32_t)(((uint32_t)ff_buf[2] << 16) | ((uint16_t)ff_buf[1] << 8) | ff_buf[0]) << 8) >> 8);
}

static void sensor_bmi423_parse_ff_sensor_time(const uint8_t *buf, uint32_t *ts_dev)
{
    *ts_dev = ((buf[2] << 16) | (buf[1] << 8) | (buf[0]));
}

#if BMI423_ENABLE_HEAD_ORIENTATION
static void sensor_bmi423_parse_gyro_calibrator_offset(const uint8_t *buffer, int32_t offset[3])
{
    for (int i = 0; i < 3; i++) {
        int16_t gyr_sc_offs = (int16_t)((uint16_t)buffer[2 * i] |
            ((uint16_t)buffer[1 + 2 * i] << 8));
        uint16_t gyr_sc_offs_lsb = (uint16_t)buffer[8 + 2 * i] |
            ((uint16_t)buffer[9 + 2 * i] << 8);
        offset[i] = (int32_t)gyr_sc_offs * (1 << 13) + (int32_t)gyr_sc_offs_lsb;
    }
}
#endif

static void  sensor_bmi423_process_fifo_data(sensor_id_t  sensor_id,
        const uint8_t *raw_data_ptr, sensor_fifo_t *f, fifo_item_t *fi_ptr)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);
    const uint8_t *fifo_buffer = raw_data_ptr + s->dev.dummy_byte;
    uint16_t fifo_idx = 0;
    uint16_t fifo_buffer_len = (BMI423_EXPECTED_FIFO_FRAMES + BMI423_FIFO_REDUNDANT_FRAMES) * 
                                                                                            BMI423_FRAME_LENGTH;
    int32_t raw_data = 0;
    uint32_t sensor_time = 0;
    int16_t temp_raw_data = 0;
    uint8_t fifo_sensor_time_offset = BMI423_FIFO_HEADER_LEN;
    uint8_t fifo_accel_offset = fifo_sensor_time_offset + BMI423_FIFO_SENSOR_TIME_LEN;
    uint8_t fifo_gyro_offset = fifo_accel_offset + BMI423_FIFO_ACCEL_LEN;
    /* First process all non-fifo data */
    cache_non_fifo_data_t next_cache = s->cache_data;
    uint8_t frame_count = 0;
    uint16_t valid_frame_count = 0;
    uint16_t frame_length = BMI423_FRAME_LENGTH;
#if !BMI423_USING_UNIFY_FRAME_LENGTH
    frame_length = s->gyro_enabled ? BMI423_FRAME_LENGTH : BMI423_FRAME_LENGTH_WITHOUT_GYRO;
#endif
#if BMI423_ENABLE_HEAD_ORIENTATION
    sensor_time_t ho_ts = sensor_get_timestamp(sensor_id);
    customer_time_map_t map_ts;
    bool wall_clock_valid = customer_get_time_map(&map_ts);
    int32_t offset_ts = map_ts.wallclock_ref_us - map_ts.local_ref_us;
    ho_ts += offset_ts;
    memcpy(&orientation_data, &orientation_buffer[s->dev.dummy_byte], sizeof(orientation_data));

    next_cache.orientation_data = orientation_data;
    next_cache.ho_ts = ho_ts;
    next_cache.ho_valid = wall_clock_valid;
    sensor_bmi423_parse_gyro_calibrator_offset(&gyro_calibrator_offset_buffer[s->dev.dummy_byte],
                                               next_cache.gyro_calibrator_offset);
#if BMI423_SHOW_DATA_LOG
    BMI423_LOG_INFO("Head orientation %d %d %d %d", orientation_data.x, orientation_data.y, orientation_data.z, orientation_data.w);
    BMI423_LOG_INFO("HMC correction %d %d %d %d", s->hmc_data.hmc_output_x, s->hmc_data.hmc_output_y, s->hmc_data.hmc_output_z, s->hmc_data.hmc_output_w);
#endif
#endif

#if BMI423_ENABLE_STEP_COUNTER
    uint32_t step_count = 0;
    uint32_t low_part = step_counter_buffer[s->dev.dummy_byte] | ((uint32_t)step_counter_buffer[s->dev.dummy_byte + 1] << 8);
    uint32_t high_part = (step_counter_buffer[s->dev.dummy_byte + 2] & 0x1F);
    step_count = low_part | (high_part << 16);
    next_cache.step_count = step_count;
#endif

    s->cache_data = next_cache;

    temp_raw_data = (int16_t)(temp_data[s->dev.dummy_byte] | ((int16_t)temp_data[s->dev.dummy_byte + 1] << 8));
    float temperature_value = (float)((((float)((int16_t)temp_raw_data)) / 256.0f) + 23.0f);

    while (valid_frame_count < BMI423_MAX_ELEMENTS_TO_READ &&
           fifo_idx + frame_length <= fifo_buffer_len)
    {
        if ((0x00 == fifo_buffer[fifo_idx]) && (0x80 == fifo_buffer[fifo_idx + 1])) {
            break;
        }
        valid_frame_count++;
        fifo_idx += frame_length;
    }
    fifo_idx = 0;

    for (uint16_t i = 0; i < valid_frame_count; i++)
    {
        memset((void *)&fi_ptr->ts_xyz2_temp_int32, 0, sizeof(fi_ptr->ts_xyz2_temp_int32));
        fi_ptr->ts_xyz2_temp_int32.last_frame = (i == valid_frame_count - 1);

        sensor_bmi423_parse_ff_sensor_time(&fifo_buffer[fifo_idx] + BMI423_FIFO_HEADER_LEN, &sensor_time);
        if (sensor_time < s->fifo_time_last) {
            s->fifo_time_carry += (1UL << 24);
        }
        s->fifo_time_last = sensor_time;
        /* 39.0625 us/tick = 625/16; result wraps naturally at 32 bits */
        fi_ptr->ts_xyz2_temp_int32.ts =
            (uint32_t)(((s->fifo_time_carry + sensor_time) * 625U) / 16U);

        /* acc update */
        if (BST_GET_VAL_BIT(fifo_buffer[fifo_idx], 0) == 1) {
            sensor_bmi423_combine_raw_data(&fifo_buffer[fifo_idx] + fifo_accel_offset, &raw_data);
            fi_ptr->ts_xyz2_temp_int32.x[1] = raw_data;
            sensor_bmi423_combine_raw_data(&fifo_buffer[fifo_idx] + fifo_accel_offset + 3, &raw_data);
            fi_ptr->ts_xyz2_temp_int32.y[1] = raw_data;
            sensor_bmi423_combine_raw_data(&fifo_buffer[fifo_idx] + fifo_accel_offset + 6, &raw_data);
            fi_ptr->ts_xyz2_temp_int32.z[1] = raw_data;
        }

        /* gyro update */
        if (BST_GET_VAL_BIT(fifo_buffer[fifo_idx], 1) == 1) {
            sensor_bmi423_combine_raw_data(&fifo_buffer[fifo_idx] + fifo_gyro_offset, &raw_data);
            fi_ptr->ts_xyz2_temp_int32.x[0] = raw_data;
            sensor_bmi423_combine_raw_data(&fifo_buffer[fifo_idx] + fifo_gyro_offset + 3, &raw_data);
            fi_ptr->ts_xyz2_temp_int32.y[0] = raw_data;
            sensor_bmi423_combine_raw_data(&fifo_buffer[fifo_idx] + fifo_gyro_offset + 6, &raw_data);
            fi_ptr->ts_xyz2_temp_int32.z[0] = raw_data;
        }

        /* data not in FIFO */
        fi_ptr->ts_xyz2_temp_int32.temp = (int16_t)roundf(temperature_value * (1 << 8));

        DEBUG_LOG_INFO("bmi423, ts %u, ax %d, ay %d, az %d, gx %d, gy %d, gz %d temp %d",
                        fi_ptr->ts_xyz2_temp_int32.ts,
                        fi_ptr->ts_xyz2_temp_int32.x[1],
                        fi_ptr->ts_xyz2_temp_int32.y[1],
                        fi_ptr->ts_xyz2_temp_int32.z[1],
                        fi_ptr->ts_xyz2_temp_int32.x[0],
                        fi_ptr->ts_xyz2_temp_int32.y[0],
                        fi_ptr->ts_xyz2_temp_int32.z[0],
                        (int16_t)roundf(temperature_value));

        frame_count++;

        fifo_idx += frame_length;

        if (!sensor_fifo_is_full(f))
        {
            sensor_fifo_advance_index(f);
            fi_ptr = sensor_fifo_index_ptr(f);
        }
        else
        {
            DEBUG_LOG_WARN("BMI423 software FIFO full, sensor %u FIFO full", sensor_id);
        }
    }

    BMI423_LOG_INFO("frame_count %d", frame_count);
}

//static uint8_t disable_feature_reg[3] = {0x21, 0x0, 0x0};
//static uint8_t sync_conf_reg[3] = {0x22, 0x01, 0x00};
static uint8_t unmap_generic_int[3] = {0x36, 0x0, 0x0};

/**
 * @brief  Process the data read from the sensor
 * @param sensor_id Sensor ID
 * @param raw_data_ptr Raw data 
 * @param f Pointer to the FIFO 
 * @param fi_ptr Pointer to the FIFO item 
 */
static void sensor_bmi423_process_data(sensor_id_t  sensor_id, const uint8_t *raw_data_ptr, sensor_fifo_t *f, fifo_item_t *fi_ptr)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);
    struct bmi423_imu_time_data imu_time_data = {0};
    sensor_status_t status;
    sensor_time_t ts = sensor_get_timestamp(sensor_id);
    bool target_feature_trigger = FALSE;
#if BMI423_ENABLE_STEP_COUNTER
    uint32_t step_count = 0;
#endif
    if (fi_ptr)
    {
#if BMI423_ENABLE_HEAD_ORIENTATION
        memcpy(&orientation_data, &orientation_buffer[s->dev.dummy_byte], sizeof(orientation_data));
#if BMI423_SHOW_DATA_LOG
        BMI423_LOG_INFO("Head orientation %d %d %d %d", orientation_data.x, orientation_data.y, orientation_data.z, orientation_data.w);
        BMI423_LOG_INFO("HMC correction %d %d %d %d", s->hmc_data.hmc_output_x, s->hmc_data.hmc_output_y, s->hmc_data.hmc_output_z, s->hmc_data.hmc_output_w);
#endif
#endif

        if (BST_GET_VAL_BIT(interrupt_status[3], 1) == 1) {
            if (s->enable_any_motion && BST_GET_VAL_BIT(feature_status[2], 3) == 1) {
                BMI423_LOG_INFO("Any Motion Interrupt Trigger!!!");
                sensor_bmi423_motion_t *msg = pnew(sensor_bmi423_motion_t);
                msg->trigger_motion = BMI423_TRIGGER_ANY_MOTION_EVENT;
                (void)sensor_send_event(sensor_id, SENSOR_BMI423_MOTION, msg);
                target_feature_trigger = TRUE;
                s->enable_any_motion = FALSE;
            }
            if (s->enable_no_motion && BST_GET_VAL_BIT(feature_status[2], 4) == 1) {
                BMI423_LOG_INFO("No Motion Interrupt Trigger!!!");
                sensor_bmi423_motion_t *msg = pnew(sensor_bmi423_motion_t);
                msg->trigger_motion = BMI423_TRIGGER_NO_MOTION_EVENT;
                target_feature_trigger = TRUE;
                (void)sensor_send_event(sensor_id, SENSOR_BMI423_MOTION, msg);
                s->enable_no_motion = FALSE;
            }
            //sensor_transfer(sensor_id, disable_feature_reg, sizeof(disable_feature_reg), NULL, 0);
            //sensor_transfer(sensor_id, sync_conf_reg, sizeof(sync_conf_reg), NULL, 0);
            if (target_feature_trigger) {
                status = sensor_transfer(sensor_id, unmap_generic_int, sizeof(unmap_generic_int), NULL, 0);
                if (status != SENSOR_STATUS_SUCCESS) {
                    BMI423_LOG_ERROR("Unmap generic interrupt failed");
                }
            }
        }

#if BMI423_ENABLE_TAP
        uint16_t feature_status_val = feature_status[2] | (feature_status[3] << 8);
        uint16_t int_status_val = interrupt_status[2] | (interrupt_status[3] << 8);
        if (s->enable_tap && BST_GET_VAL_BIT(int_status_val, 10) != 0) {
            sensor_bmi423_tap_t *msg = pnew(sensor_bmi423_tap_t);
            if (BST_GET_VAL_BIT(feature_status_val, 7) == 1) {
                BMI423_LOG_INFO("Single Tap Interrupt Trigger!!!");         
                msg->trigger_tap = BMI423_TRIGGER_SINGLE_TAP_EVENT;
            } else if (BST_GET_VAL_BIT(feature_status_val, 8) == 1) {
                BMI423_LOG_INFO("Double Tap Interrupt Trigger!!!");
                msg->trigger_tap = BMI423_TRIGGER_DOUBLE_TAP_EVENT;
            } else {
                BMI423_LOG_INFO("Triple Tap Interrupt Trigger!!!");
                msg->trigger_tap = BMI423_TRIGGER_TRIPLE_TAP_EVENT;
            }
            
            unsigned tap_type = msg->trigger_tap;
            BMI423_LOG_INFO("BMI423_TAP sid=%u pio_ts=%u int=0x%04x feat=0x%04x type=%u",
                            (unsigned)sensor_id, (unsigned)ts,
                            (unsigned)int_status_val, (unsigned)feature_status_val,
                            tap_type);
            
            bool sent = sensor_send_event(sensor_id, SENSOR_BMI423_TAP, msg);

            BMI423_LOG_INFO("BMI423_SEND sid=%u pio_ts=%u type=%u accepted=%u",
                            (unsigned)sensor_id, (unsigned)ts, tap_type,
                            (unsigned)sent);

        }
#endif

        const uint8_t *valid_data_buf = raw_data_ptr + s->dev.dummy_byte;
        (void)bmi423_combine_imu_time_data(&imu_time_data, valid_data_buf);
        
        #if BMI423_SHOW_DATA_LOG
        BMI423_LOG_INFO("BMI423_ACC sid=%u pio_ts=%u st_raw=%u ax_raw=%d ay_raw=%d az_raw=%d",
                        (unsigned)sensor_id, (unsigned)ts,
                        (unsigned)imu_time_data.sensor_time,
                        (int)imu_time_data.accel_data_x,
                        (int)imu_time_data.accel_data_y,
                        (int)imu_time_data.accel_data_z);
        #endif


        float temperature_value = (float)((((float)((int16_t)imu_time_data.temp_data)) / 256.0f) + 23.0f);

        fi_ptr->ts_xyz3_quaternion_temp_int32.temp = (int16_t)roundf(temperature_value * (1 << 8));

        /* Extract 16 bits of X,Y & Z for accelerometer and gyro */
        fi_ptr->ts_xyz3_quaternion_temp_int32.x[1] = imu_time_data.accel_data_x;
        fi_ptr->ts_xyz3_quaternion_temp_int32.y[1] = imu_time_data.accel_data_y;
        fi_ptr->ts_xyz3_quaternion_temp_int32.z[1] = imu_time_data.accel_data_z;
        fi_ptr->ts_xyz3_quaternion_temp_int32.x[0] = imu_time_data.rate_data_x;
        fi_ptr->ts_xyz3_quaternion_temp_int32.y[0] = imu_time_data.rate_data_y;
        fi_ptr->ts_xyz3_quaternion_temp_int32.z[0] = imu_time_data.rate_data_z;

#if BMI423_ENABLE_HEAD_ORIENTATION
        customer_time_map_t map_ts;
        bool wall_clock_valid = customer_get_time_map(&map_ts);
        int32_t offset_ts = wall_clock_valid ? (map_ts.wallclock_ref_us - map_ts.local_ref_us) : 0;
        int32_t gyro_calibrator_offset[3];
        sensor_bmi423_parse_gyro_calibrator_offset(&gyro_calibrator_offset_buffer[s->dev.dummy_byte],
                                                   gyro_calibrator_offset);
        fi_ptr->ts_xyz3_quaternion_temp_int32.x[2] = gyro_calibrator_offset[0];
        fi_ptr->ts_xyz3_quaternion_temp_int32.y[2] = gyro_calibrator_offset[1];
        fi_ptr->ts_xyz3_quaternion_temp_int32.z[2] = gyro_calibrator_offset[2];
        fi_ptr->ts_xyz3_quaternion_temp_int32.quant_w = orientation_data.w;
        fi_ptr->ts_xyz3_quaternion_temp_int32.quant_x = orientation_data.x;
        fi_ptr->ts_xyz3_quaternion_temp_int32.quant_y = orientation_data.y;
        fi_ptr->ts_xyz3_quaternion_temp_int32.quant_z = orientation_data.z;
        fi_ptr->ts_xyz3_quaternion_temp_int32.ho_ts = ts + offset_ts;
        fi_ptr->ts_xyz3_quaternion_temp_int32.ho_valid = wall_clock_valid;

        if (!wall_clock_valid) {
            fi_ptr->ts_xyz3_quaternion_temp_int32.quant_w = 0;
            fi_ptr->ts_xyz3_quaternion_temp_int32.quant_x = 0;
            fi_ptr->ts_xyz3_quaternion_temp_int32.quant_y = 0;
            fi_ptr->ts_xyz3_quaternion_temp_int32.quant_z = 0;
            fi_ptr->ts_xyz3_quaternion_temp_int32.ho_ts   = 0;
        }

#else
        fi_ptr->ts_xyz3_quaternion_temp_int32.quant_w = 0;
        fi_ptr->ts_xyz3_quaternion_temp_int32.quant_x = 0;
        fi_ptr->ts_xyz3_quaternion_temp_int32.quant_y = 0;
        fi_ptr->ts_xyz3_quaternion_temp_int32.quant_z = 0;
#endif
        /* Set timestamp of when interrupt PIO went (high or when read was schedule for SW driven timing) */
        fi_ptr->ts_xyz3_quaternion_temp_int32.ts = ts;

#if BMI423_ENABLE_STEP_COUNTER
        uint32_t low_part = step_counter_buffer[s->dev.dummy_byte] | ((uint32_t)step_counter_buffer[s->dev.dummy_byte + 1] << 8);
        uint32_t high_part = (step_counter_buffer[s->dev.dummy_byte + 2] & 0x1F);
        step_count = low_part | (high_part << 16);
        fi_ptr->ts_xyz3_quaternion_temp_int32.step_count = step_count;
#endif
    
#if BMI423_SHOW_DATA_LOG
        BMI423_LOG_VERBOSE("bmi423, ts %u, ax %d, ay %d, az %d, gx %d, gy %d, gz %d temp %d",
                        fi_ptr->ts_xyz3_quaternion_temp_int32.ts,
                        fi_ptr->ts_xyz3_quaternion_temp_int32.x[1],
                        fi_ptr->ts_xyz3_quaternion_temp_int32.y[1],
                        fi_ptr->ts_xyz3_quaternion_temp_int32.z[1],
                        fi_ptr->ts_xyz3_quaternion_temp_int32.x[0],
                        fi_ptr->ts_xyz3_quaternion_temp_int32.y[0],
                        fi_ptr->ts_xyz3_quaternion_temp_int32.z[0],
                        (int16_t)roundf(temperature_value));
#if BMI423_ENABLE_HEAD_ORIENTATION
    DEBUG_LOG_INFO("bmi423, gyro calibrator: %d %d %d", gyro_calibrator_offset[0], gyro_calibrator_offset[1], gyro_calibrator_offset[2]);
#endif
#if BMI423_ENABLE_STEP_COUNTER
        BMI423_LOG_INFO("Step counter %u", step_count);
#endif

#endif

        if (!sensor_fifo_is_full(f))
        {
            sensor_fifo_advance_index(f);
            //fi_ptr = sensor_fifo_index_ptr(f);
        }
        else
        {
            /* FIFO is full, drop oldest data to make room for new data */
            BMI423_LOG_WARN("sensor %u FIFO full, dropping oldest data", sensor_id);
        }
    }
}

/**
 * @brief Called by framework to process raw data
 * @param sensor_id Sensor ID
 * @param raw_data_ptr Raw data read from sensor
 * @param f Pointer to the FIFO where data will be store 
 * @return TRUE if data added to the FIFO successfully, FALSE if it's not
 */
static uint16_t sensor_bmi423_read_complete_ex(sensor_id_t sensor_id, const uint8_t *raw_data_ptr)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);

    sensor_fifo_t *f = sensor_get_fifo(sensor_id);
    fifo_item_t *fi_ptr = sensor_fifo_index_ptr(f);

    if (sensor_fifo_is_full(f))
    {
        //BMI423_LOG_WARN("sensor %u FIFO full", s->id);
    }

    if (!s->fifo_mode)
    {
        sensor_bmi423_process_data(sensor_id, raw_data_ptr, f, fi_ptr);
    }
    else
    {
       sensor_bmi423_process_fifo_data(sensor_id, raw_data_ptr, f, fi_ptr);
    }

    if (s->use_level_triggered_gpio_int)
    {
        /* Re-enable interrupt as we've read from the sensor */
        (void)sensor_enable_interrupt(s->interrupt_pio);
    }

    return 1;  
}

/**
 * @brief Called by framework to get sensor status
 * @param sensor_id  Sensor ID 
 * @param key Sensor status configuration key to indicate which status need to be read.
 * @param value  Configuration value
 * @return TRUE if the status was read successfully, FALSE if it was not
 */
static bool sensor_bmi423_get_status(sensor_id_t sensor_id, sensor_status_key_t key, uint32_t *value)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);

    if(s)
    {
        switch((int)key)
        {
            /* Status of the acceleration power mode */
            case SENSOR_BMI423_ACCEL_POWER_MODE:
            {
                *value = s->power_mode;
                return TRUE;
            }

            /* Status of the gyroscope power mode */
            case SENSOR_BMI423_GYRO_POWER_MODE:
            {
                *value = s->power_mode;
                return TRUE;
            }
            
            /* Key not known */
            default:
                break;
        }
    }
    return FALSE;
}

/**
 * @brief Table of callbacks
 */
static const sensor_driver_functions_t sensor_bmi423_functions =
{
    .pre_power_on = NULL,
    .post_power_on = sensor_bmi423_on,
    .pre_power_off = sensor_bmi423_off,
    .post_power_off = NULL,
    .get_config = sensor_bmi423_get_config,
    .set_config = sensor_bmi423_set_config,
    .get_read_time = NULL,
    .read_setup = sensor_bmi423_read_setup,
    .read_complete_ex = sensor_bmi423_read_complete_ex,
    .get_status = sensor_bmi423_get_status,
};

void sensor_bmi423_get_cache_data(sensor_id_t sensor_id, cache_non_fifo_data_t *cache_data)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);
    if (s && cache_data)
    {
        *cache_data = s->cache_data;
    }
}

bool sensor_bmi423_is_fifo_mode(sensor_id_t sensor_id)
{
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);
    if (s)
    {
        return s->fifo_mode;
    }
    return FALSE;
}

/**
 * @brief Create instance of sensor driver 
 * @return Sensor ID
 */
sensor_id_t sensor_bmi423(void)
{
    /* Create sensor */
    sensor_id_t sensor_id = sensor_create(&sensor_bmi423_functions, sizeof(sensor_bmi423_t));
    sensor_bmi423_t *s = (sensor_bmi423_t *)sensor_subclass_data(sensor_id);

    assert(s);

    /* Fulfill PC-Lint requirements */
    if (s == NULL) {
        return 0;
    }

    /* Set default interval */
    s->interval = 0;

    s->sensor_id = sensor_id;

    s->use_level_triggered_gpio_int = 1;

    s->threshold = 0x68; /* 1LSB equals to 0.48mg. Default is 83mg, setting to 50mg. */

    s->duration = 0x04; /* 1LSB equals 20ms. Default is 100ms, setting to 80ms.*/

    s->enable_no_motion = FALSE;
    s->enable_any_motion = FALSE;
#if BMI423_ENABLE_HEAD_ORIENTATION
    s->enable_head_orientation = TRUE;
    s->triggered_hmc = FALSE;
#endif

#if BMI423_ENABLE_TAP
    s->enable_tap = TRUE;
#endif
    s->fifo_mode = BMI423_ENABLE_FIFO;
#if BMI423_ENABLE_STEP_COUNTER
    s->enable_step_counter = TRUE;
#endif

    s->is_feature_enabled = FALSE;

    s->power_mode = SENSOR_POWER_NOMINAL;
    return sensor_id;
}
