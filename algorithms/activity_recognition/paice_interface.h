/*
 * Copyright (C) 2026 Bosch Sensortec GmbH. All Rights Reserved. Confidential.
 * This file is released under Bosch Sensortec GmbH closed source licenses.
 * See file LICENSE.txt for full details.
 */

/**
 *
 * @file        paice_interface.h
 *
 * @brief       Provides function declaration of customized APIs for the pAIce (Programmable AI Classification Engine)
 *              activity recognizer for hearables
 *
 */

#ifndef PAICE_INTERFACE_H_
#define PAICE_INTERFACE_H_

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#ifdef __cplusplus
extern "C"
{
#endif

/********************************************************/
/* macro definitions */
/* Error codes */
#define PAICE_INTF_OK INT8_C(0)
#define PAICE_INTF_E_NULL_PTR INT8_C(-1)
#define PAICE_INTF_E_UNSUPPORTED_SAMPLE_RATE INT8_C(-3)
#define PAICE_INTF_E_INSUFFICIENT_INSTANCE_SIZE INT8_C(-4)
#define PAICE_INTF_E_INSUFFICIENT_LICENSE INT8_C(-5)

/* Activity identifiers reported by paice_intf_do_step */
#define PAICE_INTF_ACTIVITY_OTHERS UINT8_C(0)
#define PAICE_INTF_ACTIVITY_STILL UINT8_C(1)
#define PAICE_INTF_ACTIVITY_WALK UINT8_C(2)
#define PAICE_INTF_ACTIVITY_RUN UINT8_C(3)
#define PAICE_INTF_ACTIVITY_BICYCLE UINT8_C(4)
#define PAICE_INTF_ACTIVITY_INVEHICLE UINT8_C(5)
/* No classification result available yet (first segment is still being collected) */
#define PAICE_INTF_ACTIVITY_INVALID UINT8_C(0xFF)

/* Muting of the bicycle and in-vehicle activities. It is selected when the library is built (-D option).
 *   1 (default): PAICE_INTF_ACTIVITY_BICYCLE and PAICE_INTF_ACTIVITY_INVEHICLE are never reported,
 *                the interface reports PAICE_INTF_ACTIVITY_OTHERS instead
 *   0          : all activities are reported */
#ifndef PAICE_INTF_MUTE_BICYCLE_INVEHICLE
#define PAICE_INTF_MUTE_BICYCLE_INVEHICLE 1
#endif

/* Unlock the algorithm, bypassing the license check. Set to 1 to unlock, 0 to keep locked. */
#ifndef PAICE_INTF_UNLOCKED
#define PAICE_INTF_UNLOCKED 0
#endif

/* Size of the internal instance in bytes, a multiple of 4. It allows to allocate the instance statically, e.g.
 *   static uint32_t paice_mem[PAICE_INTF_INSTANCE_SIZE / sizeof(uint32_t)];
 * The memory shall be aligned to 4 bytes. paice_intf_get_instance_size() returns the same value, it is checked
 * when the library is built. */
#define PAICE_INTF_INSTANCE_SIZE (156U)

    /********************************************************/
    /*! @brief structure definition to hold the instance */
    typedef struct
    {
        uint8_t *mem;
    } paice_intf_inst_t;

    /********************************************************/
    /*! @brief structure definition to hold the version information of the software */
    typedef struct
    {
        uint8_t major;
        uint8_t minor;
        uint8_t major_bugfix;
    } paice_intf_version_t;

    /*! @brief structure definition to hold the sample rates of the sensors */
    typedef struct
    {
        float accel; /**< accelerometer sample rate in Hz, supported: 6.25, 12.5, 25, 50, 100, 200, 400 */
    } paice_intf_sample_rates_t;

    /*! @brief structure definition to hold the data of a 3d vector */
    typedef struct
    {
        float x;
        float y;
        float z;
    } paice_intf_3d_vector_t;

    /*! @brief structure definition to hold the configuration parameters of the pAIce module */
    typedef struct
    {
        uint8_t segment_size;          /**< segment length as log2(number of samples at 50Hz), range 0..8, default 7 (2.56s). The segment is limited to 16..256 samples at the configured sample rate */
        uint8_t segment_count;         /**< 0: no segment overlap, 1: 50% segment overlap */
        uint8_t en_post_processing;    /**< 0: disable, 1: enable post processing of the classification output */
        uint8_t buffer_size;           /**< size of the post processing buffer, range 1..10 */
        uint8_t min_seg_moderate_conf; /**< minimum number of segments for an activity to be accepted with moderate confidence, range 1..15, default 10 */
        uint16_t min_gdi_threshold;    /**< lower Gini's diversity index threshold, scaled by 4096, range 0..4095 */
        uint16_t max_gdi_threshold;    /**< upper Gini's diversity index threshold, scaled by 4096, range 0..4095 */
    } paice_intf_config_t;

    /********************************************************/
    /* function prototype declarations */
    typedef int8_t (*paice_intf_comm)(uint8_t reg_addr, uint8_t *reg_data, uint8_t length);

    /*!
     * @brief Function that provides the size of the internal instance in
     *        bytes (PAICE_INTF_INSTANCE_SIZE). To be used for allocating memory for struct paice_intf_inst_t.mem
     * @return Size of the internal instance in bytes
     */
    size_t paice_intf_get_instance_size(void);

    /*!
     * @brief Function to get the version of the module
     * @param[in,out] version : Reference to the structure containing the version information
     * @return PAICE_INTF_E_NULL_PTR if an input null pointer is detected
     */
    int8_t paice_intf_get_version(paice_intf_version_t *version);

    /*!
     * @brief Function to initialize the instance, effectively initializing that
     *        instance of the module. The algorithm keeps part of its predictor state in
     *        module-level memory, hence only one instance can be active at a time.
     * @param[in,out] instance : Reference to the structure containing the instance
     * @return PAICE_INTF_E_NULL_PTR if an input null pointer is detected
     */
    int8_t paice_intf_init(const paice_intf_inst_t *instance);

    /*!
     * @brief Function to set the sample rates of the input to the module
     * @param[in,out] instance      Reference to the structure containing the instance
     * @param[in]     sample_rates  Reference to the structure specifying the sample rates of required sensors [Hz]
     * @return PAICE_INTF_E_UNSUPPORTED_SAMPLE_RATE if the accelerometer sample rate is not supported
     */
    int8_t paice_intf_set_input_sample_rates(const paice_intf_inst_t *instance, const paice_intf_sample_rates_t *sample_rates);

    /*!
     * @brief Function to run the signal processing steps for the pAIce module. Shall be called once per accelerometer sample
     * @param[in,out]  instance         Reference to the structure containing the instance
     * @param[in]      accel            accelerometer data [g]
     * @param[out]     activity_id      current activity, see PAICE_INTF_ACTIVITY_xxx. It is kept until the next classification
     * @param[out]     activity_updated optional (may be NULL), set to 1 when the activity changed in this step, otherwise 0
     * @return PAICE_INTF_E_NULL_PTR if an input null pointer is detected
     *         PAICE_INTF_E_INSUFFICIENT_LICENSE if the sensor handshake was not completed
     */
    int8_t paice_intf_do_step(const paice_intf_inst_t *instance,
                              const paice_intf_3d_vector_t *accel,
                              uint8_t *activity_id,
                              uint8_t *activity_updated);

    /*! @brief  Function to get the current configuration of the module
     * @param[in,out]   instance   Reference to the structure containing the instance
     * @param[in,out]   config     Reference to the structure containing the configuration of the module
     * @return PAICE_INTF_E_NULL_PTR if an input null pointer is detected
     */
    int8_t paice_intf_get_config_struct(const paice_intf_inst_t *instance, paice_intf_config_t *config);

    /*! @brief Function to set the required configuration of the module. Out of range values are limited to the
     *         supported range. Shall be called before the first call of paice_intf_do_step, as the internal
     *         segmentation is restarted.
     * @param[in,out]   instance   Reference to the structure containing the instance
     * @param[in]       config     Reference to the structure containing the configuration of the module
     * @return PAICE_INTF_E_NULL_PTR if an input null pointer is detected
     */
    int8_t paice_intf_set_config_struct(const paice_intf_inst_t *instance, const paice_intf_config_t *config);

    /*!
     * @brief       Connect the communication interface
     *
     * @param[in]   *instance: Pointer to the external instance struct of module
     * @param[in]   write: Pointer to the write function
     * @param[in]   read: Pointer to the read function
     *
     * @return      Returns error code
     */
    int8_t paice_intf_set_connection(const paice_intf_inst_t *instance, paice_intf_comm write, paice_intf_comm read);

#ifdef __cplusplus
}
#endif
#endif /* PAICE_INTERFACE_H_ */

/*! @}*/
