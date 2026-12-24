/*
 * Copyright (C) 2026 Bosch Sensortec GmbH. All Rights Reserved. Confidential.
 * This file is released under Bosch Sensortec GmbH closed source licenses.
 * See file LICENSE.txt for full details.
 */

/**
 *
 * @file        head_gesture_detector_interface.h
 *
 * @brief       Provides function declaration of customized APIs for the head_gesture_detector
 *
 */

#ifndef HEAD_GESTURE_DETECTOR_INTERFACE_H_
#define HEAD_GESTURE_DETECTOR_INTERFACE_H_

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
#define HEADGESTURE_OK INT8_C(0)
#define HEADGESTURE_E_NULL_PTR INT8_C(-1)
#define HEADGESTURE_E_UNSUPPORTED_SAMPLE_RATE INT8_C(-3)
#define HEADGESTURE_E_INSUFFICIENT_INSTANCE_SIZE INT8_C(-4)
#define HEADGESTURE_E_INSUFFICIENT_LICENSE        INT8_C(-5)

    /********************************************************/
    /*! @brief structure definition to hold the instance */
    typedef struct
    {
        uint8_t *mem;
    } headGesture_inst_t;

    /********************************************************/
    /*! @brief structure definition to hold the version information of the software */
    typedef struct
    {
        uint8_t major;
        uint8_t minor;
        uint8_t major_bugfix;
    } headGesture_version_t;

    /*! @brief structure definition to hold the sample rates of the sensors */
    typedef struct
    {
        float gyro; /**<gyroscope sample rate in Hz*/
    } headGesture_sample_rates_t;

    /*! @brief structure definition to hold the data of a 3d vector including an accuracy status */
    typedef struct
    {
        float x;
        float y;
        float z;
    } headGesture_3d_vector_t;

    /*! @brief structure definition to hold the data of a 4d vector including an accuracy status */
    typedef struct
    {
        float w;
        float x;
        float y;
        float z;
        float accuracy_status;
    } headGesture_quaternion_with_status_t;

    /*! @brief structure definition to hold the configuration parameters of the head_gesture_detector module */
    typedef struct
    {
        float time_duration_of_one_gesture;      /**< time duration of a nod or shake gesture, unit in seconds */
        float time_duration_of_one_gesture_tilt; /**< time duration of a tilt gesture, unit in seconds */
        float thres_primary_motion_angular_rate; /**< threshold of angular rate for motion in the primary axis, unit in dps */
        float time_duration_shake_roi_max;       /**< maximum time duration for shake region of interest */
        float time_duration_nod_roi_max;         /**< maximum time duration for nod region of interest */
        float time_duration_tilt_roi_max;        /**< maximum time duration for tilt region of interest */
    } headGesture_config_t;

    /********************************************************/
    /* function prototype declarations */
    typedef int8_t (*head_gesture_detector_intf_comm)(uint8_t reg_addr, uint8_t *reg_data, uint8_t length);
    /*!
     * @brief Function that provides the size of the internal instance in
     *        bytes. To be used for allocating memory for struct headGesture_inst.mem
     * @return Size of the internal instance in bytes
     */
    size_t head_gesture_detector_get_instance_size(void);

    /*!
     * @brief Function to get the version of the module
     * @param[in,out] version : Reference to the structure containing the version information
     * @return HEADGESTURE_E_NULL_PTR if an input null pointer is detected
     */
    int8_t head_gesture_detector_get_version(headGesture_version_t *version);

    /*!
     * @brief Function to initialize the instance, effectively initializing that
     *        instance of the module
     * @param[in,out] instance : Reference to the structure containing the instance
     * @return HEADGESTURE_E_NULL_PTR if an input null pointer is detected
     */
    int8_t head_gesture_detector_init(const headGesture_inst_t *instance);

    /*!
     * @brief Function to set the sample rates of the input to the module
     * @param[in,out] instance      Reference to the structure containing the instance
     * @param[in]     sample_rates  Reference to the structure specifying the sample rates of required sensors [Hz]
     * @return HEADGESTURE_E_UNSUPPORTED_SAMPLE_RATE if sample rates are not multiples of the default sample rates
     */
    int8_t head_gesture_detector_set_input_sample_rates(const headGesture_inst_t *instance, const headGesture_sample_rates_t *sample_rates);

    /*!
     * @brief Function to run the signal processing steps for the head_gesture_detector module
     * @param[in,out]  instance               Reference to the structure containing the instance
     * @param[in]      gyro_corrected         calibrated gyroscope data with accuracy status [rad/s]
     * @param[in]      correction_quaternion  head misalignment correction quaternion with status
     * @param[out]     gesture_id             id number of detected gesture, 1 shaking, 2 nodding, 3 tilting, otherwise 0

     * @return HEADGESTURE_E_NULL_PTR if an input null pointer is detected
     */
    int8_t head_gesture_detector_do_step(const headGesture_inst_t *instance,
                                         const headGesture_3d_vector_t *gyro_corrected,
                                         const headGesture_quaternion_with_status_t *correction_quaternion,
                                         const uint64_t wTimeStamp,
                                         uint8_t *gesture_id);

    /*! @brief  Function to get the current configuration of the module
     *         (i.e., the config pointer points to the parameters which can be configured to change the behavior of the estimator.
     *          The parameters are constant through-out the execution)
     * @param[in,out]   instance   Reference to the structure containing the instance
     * @param[in,out]   config     Reference to the structure containing the configuration of the module
     * @return HEADGESTURE_E_NULL_PTR if an input null pointer is detected
     */
    int8_t head_gesture_detector_get_config_struct(const headGesture_inst_t *instance, headGesture_config_t *config);

    /*! @brief Function to set the required configuration of the module
     *         (i.e., The input config pointer points to the parameters which can be configured to change the behavior of the estimator.
     *          The parameters are constant through-out the execution)
     * @param[in,out]   instance   Reference to the structure containing the instance
     * @param[in,out]   config     Reference to the structure containing the configuration of the module
     * @return HEADGESTURE_E_NULL_PTR if an input null pointer is detected
     */
    int8_t head_gesture_detector_set_config_struct(const headGesture_inst_t *instance, const headGesture_config_t *config);

    /*!
    * @brief       Connect the communication interface
    * 
    * @param[in]   *inst: Pointer to the external instance struct of module
    * @param[in]   write: Pointer to the write function
    * @param[in]   read: Pointer to the read function
    * 
    * @return      Returns error code
    */
    int8_t head_gesture_detector_set_connection(head_gesture_detector_intf_comm write, head_gesture_detector_intf_comm read,
                                                const headGesture_inst_t * instance);

#ifdef __cplusplus
}
#endif
#endif /* HEAD_GESTURE_DETECTOR_INTERFACE_H_ */

/*! @}*/
