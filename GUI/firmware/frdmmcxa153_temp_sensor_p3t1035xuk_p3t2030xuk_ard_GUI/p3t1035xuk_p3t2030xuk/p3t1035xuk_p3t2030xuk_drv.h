/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file p3t1035xuk_p3t2030xuk_drv.h
 * @brief The p3t1035xuk_p3t2030xuk_drv.h file describes the p3t1035xuk_p3t2030xuk PMIC driver interface and structures.
 */

#ifndef p3t1035xuk_p3t2030xuk_DRV_H_

#define p3t1035xuk_p3t2030xuk_DRV_H_

/* Standard C Includes */
#include <stdint.h>

/* ISSDK Includes */
#include "p3t1035xuk_p3t2030xuk.h"
#include "../interfaces/sensor_io_comm.h"
#include "../interfaces/register_io_i2c.h"
#include "../interfaces/register_io_i3c.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
/*! @brief This structure defines the state of your input message*/
//Anurag
typedef enum
{
	STATE_IDLE,
	STATE_HEADER,
	STATE_DATA,
	STATE_FOOTER,
}IOStates_t;

/*! @brief This structure defines the input and output message via UART*/
//Anurag
typedef struct parse_vcom_t
{
	uint32_t isize;
	uint32_t osize;
	uint8_t *imsg;
	uint8_t *omsg;
	uint8_t itype;
	uint8_t otype;
}parse_vcom_t;
/*!
 * @brief This defines the sensor specific information for COMM.
 */
typedef struct
{
	registerDeviceInfo_t deviceInfo;	/*!< COMM device context >!*/
	void *pCommDrv;						/*!< Pointer to the comm driver >!*/
	bool isInitialized;					/*!< Sensor Initialization >!*/
	uint16_t slaveAddress;				/*!< slave address >!*/
}  p3t1035xuk_p3t2030xuk_comm_sensorhandle_t;

typedef struct
{
	uint8_t sensor_mode;
	uint8_t latch_mode;
	uint8_t conversion_rate;
	float tLOW;
	float tHIGH;
}config_params_sensor_t;

extern uint8_t comm_mode;
extern uint8_t ibi_hit;
/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * APIs
 ******************************************************************************/

/*! @brief       The interface function to initialize the p3t1035xuk_p3t2030xuk.
 *  @details     This function initialize p3t1035xuk_p3t2030xuk_comm_comm_init for 3 comm handles essential for the ic
 *  @param[in]   void
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_init() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_init(uint8_t comm_mode);

/*! @brief       The interface function to initialize comm handle.
 *  @details     The interface function to initialize comm handle.
 *  @param[in]   pSensorHandle  handle to the PMIC.
 *  @param[in]   pBus           pointer to the CMSIS API compatible COMM bus object.
 *  @param[in]   index          the COMM device number.
 *  @param[in]   sAddress       slave address of the device on the bus.
 *  @constraints This should be the first API to be called.
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_comm_comm_init() returns the status .*/

static uint8_t p3t1035xuk_p3t2030xuk_comm_handle_init(p3t1035xuk_p3t2030xuk_comm_sensorhandle_t *pSensorHandle, void *pBus, uint8_t index, uint16_t sAddress);

/*! @brief       The interface function to write Commands and write with offset address
 *  @details     The interface function to write Commands and write with offset address
 *  @param[in]   pSensorHandle  handle to the PMIC.
 *  @param[in]   pRegWriteList  register Write List Structure.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_comm_write() returns the status .*/
static uint8_t p3t1035xuk_p3t2030xuk_comm_write(p3t1035xuk_p3t2030xuk_comm_sensorhandle_t *pSensorHandle, const registerwritelist_t *pRegWriteList);

/*! @brief       The interface function to write Commands and write without offset address and mask
 *  @details     The interface function to write Commands and write without offset address and mask
 *  @param[in]   pSensorHandle  handle to the PMIC.
 *  @param[in]   pRegWriteList  register Write List Structure.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_comm_write_without_offset_mask() returns the status .*/
static uint8_t p3t1035xuk_p3t2030xuk_comm_write_without_offset_mask(p3t1035xuk_p3t2030xuk_comm_sensorhandle_t *pSensorHandle, const registerwritelist_t *pRegWriteList);

/*! @brief       This function is to read the device info
 *  @details     This function is to read the device info
 *  @param[out]	 Reg_Data  			Register Data get updated in this variable.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_get_Manufacturer_ID() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_get_Manufacturer_ID(uint16_t* Manufacturer_ID);

/*! @brief       This function is to perform sensor reset
 *  @details     This function is to perform sensor reset
 *  @param[in]   void
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_software_reset() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_sensor_reset(void);

/*! @brief       This function is to read the temperature
 *  @details     This function is to read the temperature
 *  @param[out]	 temperature_read  			Register Data get updated in this variable.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_read_temperature() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_read_temperature(float* temperature_read);

/*! @brief       This function is to read the temperature
 *  @details     This function is to read the temperature
 *  @param[out]	 temperature_read  			Register Data get updated in this variable.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_read_temperature_ls() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_read_temperature_ls(int8_t * temperature_read);

/*! @brief       This function is to set operational mode of the  sensor
 *  @details     This function is to set operational mode of the  sensor
 *  @param[in]	 fn_mode  			operational mode.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_set_fn_mode() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_set_fn_mode(uint8_t fn_mode);

/*! @brief       This function is to get operational mode of the  sensor
 *  @details     This function is to get operational mode of the  sensor
 *  @param[out]	 fn_mode  			operational mode.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_get_fn_mode() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_get_fn_mode(uint8_t *fn_mode);

/*! @brief       This function is to set latch mode of the  sensor
 *  @details     This function is to set latch mode of the  sensor
 *  @param[in]	 latch_mode  			latch mode.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_set_latch_mode() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_set_latch_mode(uint8_t latch_mode);

/*! @brief       This function is to get latch mode of the  sensor
 *  @details     This function is to get latch mode of the  sensor
 *  @param[out]	 latch_mode  			latch mode.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_get_latch_mode() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_get_latch_mode(uint8_t *latch_mode);

/*! @brief       This function is to get Flag HIGH and FLAG LOW of the  sensor
 *  @details     This function is to get Flag HIGH and FLAG LOW of the  sensor
 *  @param[out]	 sensor_event_Flag_High  			Flag HIGH.
 *  @param[out]	 sensor_event_Flag_Low  			FLAG LOW.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_get_sensor_event() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_get_sensor_event(uint8_t *sensor_event_Flag_High, uint8_t *sensor_event_Flag_Low );

/*! @brief       This function is to set the conversion rate for continuous conversion mode of the  sensor
 *  @details     This function is to set the conversion rate for continuous conversion mode of the  sensor
 *  @param[in]	 conv_rate  			conversion rate .
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pt31035xuk_p3t2030xuk_set_conv_rate() returns the status .*/
uint8_t pt31035xuk_p3t2030xuk_set_conv_rate(uint8_t conv_rate);

/*! @brief       This function is to get the conversion rate for continuous conversion mode of the  sensor
 *  @details     This function is to get the conversion rate for continuous conversion mode of the  sensor
 *  @param[out]	 conv_rate  			conversion rate .
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_get_conv_rate() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_get_conv_rate(uint8_t *conv_rate);

/*! @brief       This function is to set the tLOW of the  sensor
 *  @details     This function is to set the tLOW of the  sensor
 *  @param[in]	 t_LOW  			lower temperature threshold.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pt31035xuk_p3t2030xuk_set_tLOW() returns the status .*/
uint8_t pt31035xuk_p3t2030xuk_set_tLOW(float t_LOW);

/*! @brief       This function is to get the conversion rate for continuous conversion mode of the  sensor
 *  @details     This function is to get the conversion rate for continuous conversion mode of the  sensor
 *  @param[out]	 t_LOW  			lower temperature threshold.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_get_tLOW() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_get_tLOW(float * t_LOW);

/*! @brief       This function is to set the tLOW of the  sensor
 *  @details     This function is to set the tLOW of the  sensor
 *  @param[in]	 t_HIGH  			higher temperature threshold.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pt31035xuk_p3t2030xuk_set_tHIGH() returns the status .*/
uint8_t pt31035xuk_p3t2030xuk_set_tHIGH(float t_HIGH);

/*! @brief       This function is to get the conversion rate for continuous conversion mode of the  sensor
 *  @details     This function is to get the conversion rate for continuous conversion mode of the  sensor
 *  @param[out]	 t_HIGH  			higher temperature threshold.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_get_tHIGH() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_get_tHIGH(float * t_HIGH);

/*! @brief       This function is to get the conversion rate for continuous conversion mode of the  sensor
 *  @details     This function is to get the conversion rate for continuous conversion mode of the  sensor
 *  @param[in]	 config_params_sensor_t  			all parameters for device settings in single shot
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_single_shot_config() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_single_shot_config(config_params_sensor_t * config_params);

/*! @brief       This function is to get the pid array
 *  @details     This function is to get the pid array
 *  @param[out]	 pid_array  			higher temperature threshold.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_get_pid() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_get_pid(uint8_t* pid_array);

/*! @brief       This function is to get the bcr
 *  @details     This function is to get the bcr
 *  @param[out]	 bcr  			higher temperature threshold.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_get_bcr() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_get_bcr(uint8_t* bcr);

/*! @brief       This function is to get the dcr
 *  @details     This function is to get the dcr
 *  @param[out]	 dcr  			higher temperature threshold.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_get_dcr() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_get_dcr(uint8_t* dcr);

/*! @brief       This function is to get the get_device_status_arr
 *  @details     This function is to get the get_device_status_arr
 *  @param[out]	 get_device_status_arr  			higher temperature threshold.
 *  @constraints This can be called any number of times only after p3t1035xuk_p3t2030xuk_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::p3t1035xuk_p3t2030xuk_get_device_status_arr() returns the status .*/
uint8_t p3t1035xuk_p3t2030xuk_get_device_status_arr(uint8_t* get_device_status_arr);

#endif /* p3t1035xuk_p3t2030xuk_H_ */
