/**\
 * Copyright (c) 2026 Bosch Sensortec GmbH. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **/

/**
 * @file    cadence_interface.h
 *
 * @brief   Public interface of the step cadence calculation. It hides the internal structure
 *          of the algorithm and provides the configuration of the duration, and the software lock (sensor handshake)
 *          of the module.
 *
 *          The cadence is always in steps per minute. Every duration two cadences are output by one instance:
 *            - average : average cadence from the start of the measurement until now
 *            - window  : cadence within the last minute before now, only updated when the step count changed,
 *                        reset to 0 when no step is counted for 15 s
 *                        (until one minute has passed since the start it equals average while walking)
 */

#ifndef CADENCE_INTERFACE_H_
#define CADENCE_INTERFACE_H_

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C"
{
#endif

/********************************************************/
/* macro definitions */
/* Error codes */
#define CADENCE_INTF_OK INT8_C(0)
#define CADENCE_INTF_E_NULL_PTR INT8_C(-1)
#define CADENCE_INTF_E_INVALID_CONFIG INT8_C(-2)
#define CADENCE_INTF_E_INSUFFICIENT_LICENSE INT8_C(-5)

/* Default configuration: the cadence is output every 1 second, the cadence is in steps per minute */
#define CADENCE_INTF_DEFAULT_DURATION_S UINT32_C(1)

/* Unlock the algorithm, bypassing the license check. Set to 1 to unlock, 0 to keep locked. */
#ifndef CADENCE_INTF_UNLOCKED
#define CADENCE_INTF_UNLOCKED 0
#endif

/* Size of the internal instance in bytes, a multiple of 4. It allows to allocate the instance statically, e.g.
 *   static uint32_t cadence_mem[CADENCE_INTF_INSTANCE_SIZE / sizeof(uint32_t)];
 * The memory shall be aligned to 4 bytes. cadence_intf_get_instance_size() returns the same value, it is checked
 * when the library is built. */
#define CADENCE_INTF_INSTANCE_SIZE (548U)

    /********************************************************/
    /*! @brief structure definition to hold the instance */
    typedef struct
    {
        uint8_t *mem;
    } cadence_intf_inst_t;

    /*! @brief structure definition to hold the version information of the software */
    typedef struct
    {
        uint8_t major;
        uint8_t minor;
        uint8_t major_bugfix;
    } cadence_intf_version_t;

    /*! @brief structure definition to hold the configuration set by the host */
    typedef struct
    {
        uint32_t duration_s; /**< output period in seconds, range 1..4294967, the cadence is always in steps/min */
    } cadence_intf_config_t;

    /*! @brief structure definition to hold the output, both in steps per minute */
    typedef struct
    {
        uint32_t average; /**< average cadence from the start of the measurement until now */
        uint32_t window;  /**< cadence within the last minute before now, 0 after no step for 15 s */
    } cadence_intf_output_t;

    /********************************************************/
    /* function prototype declarations */
    typedef int8_t (*cadence_intf_comm)(uint8_t reg_addr, uint8_t *reg_data, uint8_t length);

    /*!
     * @brief Function that provides the size of the internal instance in
     *        bytes (CADENCE_INTF_INSTANCE_SIZE). To be used for allocating memory for
     *        struct cadence_intf_inst_t.mem, the memory shall be aligned to 4 bytes
     * @return Size of the internal instance in bytes
     */
    size_t cadence_intf_get_instance_size(void);

    /*!
     * @brief Function to get the version of the module.
     * @param[out] version : Reference to the structure containing the version information
     * @return CADENCE_INTF_E_NULL_PTR if an input null pointer is detected
     */
    int8_t cadence_intf_get_version(cadence_intf_version_t *version);

    /*!
     * @brief Function to initialize the instance with the default configuration and to restart the measurement.
     * @param[in,out] instance : Reference to the structure containing the instance
     * @return CADENCE_INTF_E_NULL_PTR if an input null pointer is detected
     */
    int8_t cadence_intf_init(const cadence_intf_inst_t *instance);

    /*!
     * @brief Function to set the configuration, the measurement is restarted.
     * @param[in,out] instance : Reference to the structure containing the instance
     * @param[in]     config   : Configuration
     * @return CADENCE_INTF_E_NULL_PTR if an input null pointer is detected,
     *         CADENCE_INTF_E_INVALID_CONFIG if the duration is zero or too large
     */
    int8_t cadence_intf_set_config(const cadence_intf_inst_t *instance, const cadence_intf_config_t *config);

    /*!
     * @brief Function to get the configuration.
     * @param[in]  instance : Reference to the structure containing the instance
     * @param[out] config   : Configuration
     * @return CADENCE_INTF_E_NULL_PTR if an input null pointer is detected
     */
    int8_t cadence_intf_get_config(const cadence_intf_inst_t *instance, cadence_intf_config_t *config);

    /*!
     * @brief Function to restart the measurement with the next sample, the configuration is kept.
     * @param[in,out] instance : Reference to the structure containing the instance
     * @return CADENCE_INTF_E_NULL_PTR if an input null pointer is detected
     */
    int8_t cadence_intf_reset(const cadence_intf_inst_t *instance);

    /*!
     * @brief Feeds the step count to the calculator. Call it periodically, at least as often as the duration.
     * @param[in,out] instance   : Reference to the structure containing the instance
     * @param[in]     step_count : Current step count from the sensor
     * @param[in]     time_ms    : Current timestamp in milliseconds (wrap around of 32 bit is handled)
     * @param[out]    output     : Average and window cadence in steps per minute, valid only if *updated is true
     * @param[out]    updated    : Set to true when a duration has elapsed and a new output is available
     * @return CADENCE_INTF_E_NULL_PTR if an input null pointer is detected,
     *         CADENCE_INTF_E_INSUFFICIENT_LICENSE if the software lock is not opened
     */
    int8_t cadence_intf_process(const cadence_intf_inst_t *instance,
                                uint32_t step_count,
                                uint32_t time_ms,
                                cadence_intf_output_t *output,
                                bool *updated);

    /*!
     * @brief       Connect the communication interface and perform the software lock handshake with the sensor
     *
     * @param[in]   instance: Pointer to the external instance struct of module
     * @param[in]   write: Pointer to the write function
     * @param[in]   read: Pointer to the read function
     *
     * @return      Returns error code
     */
    int8_t cadence_intf_set_connection(const cadence_intf_inst_t *instance, cadence_intf_comm write, cadence_intf_comm read);

#ifdef __cplusplus
}
#endif

#endif /* CADENCE_INTERFACE_H_ */
