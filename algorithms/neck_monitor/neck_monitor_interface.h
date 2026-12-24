/**
 * @file        neck_monitor_interface.h
 *
 * @brief       Instance based API of the neck monitor. It hides the internal state and configuration
 *              layout and exposes every tunable parameter to the user.
 */

#ifndef NECK_MONITOR_INTERFACE_H_
#define NECK_MONITOR_INTERFACE_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

/********************************************************/
/* Error codes */
#define NECKMONITOR_OK                           INT8_C(0)
#define NECKMONITOR_E_NULL_PTR                   INT8_C(-1)
#define NECKMONITOR_E_INVALID_CONFIG             INT8_C(-2)
#define NECKMONITOR_E_INSUFFICIENT_INSTANCE_SIZE INT8_C(-4)
#define NECKMONITOR_E_INSUFFICIENT_LICENSE       INT8_C(-5)

#define NECKMONITOR_INSTANCE_SIZE UINT32_C(32)

/********************************************************/
/*! @brief structure definition to hold the instance */
typedef struct
{
    uint8_t *mem;
} neck_monitor_intf_inst_t;

/*! @brief structure definition to hold the version information of the software */
typedef struct
{
    uint8_t major;
    uint8_t minor;
    uint8_t bugfix;
} neck_monitor_intf_version_t;

/*! @brief input sample, sensor frame */
typedef struct
{
    float accel[3]; /**< accelerometer in g */
    float hmc[4];   /**< head misalignment quaternion (x, y, z, w) */
} neck_monitor_intf_input_t;

/*! @brief structure definition to hold the configuration parameters of the neck monitor module.
 */
typedef struct
{
    float filter_coeff; /**< filter coefficients for the input acceleration */
} neck_monitor_intf_config_t;

/*! @brief structure definition to hold the outputs of one processing step */
typedef struct
{
    float pitch; /**< neck pitch in degrees */
} neck_monitor_intf_output_t;

/*! @brief brief description for the bus communication function pointer */
typedef int8_t (*neck_monitor_intf_bus_comm)(uint8_t reg, uint8_t *data, uint8_t len);

/********************************************************/
/* function prototype declarations */

/*!
 * @brief Function that provides the size of the internal instance in bytes.
 *        To be used for allocating memory for struct neck_monitor_intf_inst_t.mem (4 byte aligned)
 * @return Size of the internal instance in bytes
 */
size_t neck_monitor_interface_get_instance_size(void);

/*!
 * @brief Function to get the version of the module
 *
 * @param[in,out] version : Reference to the structure containing the version information
 *
 * @return NECKMONITOR_E_NULL_PTR if an input null pointer is detected
 */
int8_t neck_monitor_interface_get_version(neck_monitor_intf_version_t *version);

/*!
 * @brief Function to initialize the instance with the default configuration
 *
 * @param[in,out] instance : Reference to the structure containing the instance
 *
 * @return NECKMONITOR_E_NULL_PTR if an input null pointer is detected
 */
int8_t neck_monitor_interface_init(const neck_monitor_intf_inst_t *instance);

/*!
 * @brief Function to run the signal processing steps for the neck monitor module (one sample at 12.5 Hz)
 *
 * @param[in,out]  instance  Reference to the structure containing the instance
 * @param[in]      input     accelerometer sample and hmc quaternion
 * @param[out]     output    pitch in degrees
 *
 * @return NECKMONITOR_E_NULL_PTR if an input null pointer is detected,
 *         NECKMONITOR_E_INSUFFICIENT_LICENSE if the handshake with the sensor failed
 */
int8_t neck_monitor_interface_do_step(const neck_monitor_intf_inst_t  *instance,
                                      const neck_monitor_intf_input_t *input,
                                      neck_monitor_intf_output_t      *output);

/*!
 * @brief Function to get the current configuration of the module
 *
 * @param[in,out]   instance   Reference to the structure containing the instance
 * @param[in,out]   config     Reference to the structure receiving the configuration
 *
 * @return NECKMONITOR_E_NULL_PTR if an input null pointer is detected
 */
int8_t neck_monitor_interface_get_config_struct(const neck_monitor_intf_inst_t *instance,
                                                neck_monitor_intf_config_t     *config);

/*!
 * @brief Function to set the configuration of the module. The configuration is validated as a whole and
 *        rejected without any change if a value is out of range. It becomes active with the next step.
 *
 * @param[in,out]   instance   Reference to the structure containing the instance
 * @param[in]       config     Reference to the structure containing the configuration
 *
 * @return NECKMONITOR_E_NULL_PTR if an input null pointer is detected,
 *         NECKMONITOR_E_INVALID_CONFIG if a parameter is out of range
 */
int8_t neck_monitor_interface_set_config_struct(const neck_monitor_intf_inst_t   *instance,
                                                const neck_monitor_intf_config_t *config);

/*!
 * @brief Set the bus connection for the neck monitor interface.
 *
 * @param[in]   instance: Pointer to the neck monitor interface instance structure.
 * @param[in]   bus_write: Function pointer for the bus write operation.
 * @param[in]   bus_read: Function pointer for the bus read operation.
 *
 * @return NECKMONITOR_OK on success,
 *         NECKMONITOR_E_NULL_PTR if any pointer is NULL,
 *         NECKMONITOR_E_INSUFFICIENT_LICENSE if the connection could not be established.
 */
int8_t neck_monitor_interface_set_connection(const neck_monitor_intf_inst_t *instance,
                                             neck_monitor_intf_bus_comm      bus_write,
                                             neck_monitor_intf_bus_comm      bus_read);

#ifdef __cplusplus
}
#endif
#endif /* NECK_MONITOR_INTERFACE_H_ */
