/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * p3t1035xuk_p3t2030xuk_drv.c
 *
 * @file p3t1035xuk_p3t2030xuk_drv.c
 * @brief The p3t1035xuk_p3t2030xuk_drv.c file implements the p3t1035xuk_p3t2030xuk driver interfaces.
 */

//-----------------------------------------------------------------------
// ISSDK Includes
//-----------------------------------------------------------------------
#include "p3t1035xuk_p3t2030xuk_drv.h"
#include "issdk_hal.h"
//-----------------------------------------------------------------------
// SDK Includes
//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
// CMSIS Includes
//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
// Global Variables
//-----------------------------------------------------------------------
extern bool g_masterCompletionFlag;
extern status_t g_completionStatus;
extern bool g_ibiWonFlag;

uint8_t comm_mode;
uint8_t ibi_hit = 0;

ARM_DRIVER_I3C *pDriverI3C = &I3C_S_DRIVER;
ARM_DRIVER_I2C *pDriverI2C = &I2C_S_DRIVER;

p3t1035xuk_p3t2030xuk_comm_sensorhandle_t p3t1035xuk_p3t2030xuk_HandleSensorReset;
p3t1035xuk_p3t2030xuk_comm_sensorhandle_t p3t1035xuk_p3t2030xuk_HandleReadTemperature;
p3t1035xuk_p3t2030xuk_comm_sensorhandle_t p3t1035xuk_p3t2030xuk_HandleReadTemperature_ls;
p3t1035xuk_p3t2030xuk_comm_sensorhandle_t p3t1035xuk_p3t2030xuk_HandleConfReg;
p3t1035xuk_p3t2030xuk_comm_sensorhandle_t p3t1035xuk_p3t2030xuk_Handle_tLOW;
p3t1035xuk_p3t2030xuk_comm_sensorhandle_t p3t1035xuk_p3t2030xuk_Handle_tHIGH;
p3t1035xuk_p3t2030xuk_comm_sensorhandle_t p3t1035xuk_p3t2030xuk_HandleDeviceInfo;

registerwritelist_t COMM_Write_struct_Software_Reset[] = {{.writeTo = DUMMY_OFFSET , .value = SENSOR_RESET_COMMAND , .mask = MASK_DISABLE}, __END_WRITE_DATA__};
registerreadlist_t COMM_Read_struct_Temperature[] = {{.readFrom = TEMP_READ_OFFSET_POINTER, .numBytes = TEMP_READ_SIZE_BYTES}, __END_READ_DATA__};
registerreadlist_t COMM_Read_struct_Temperature_ls[] = {{.readFrom = TEMP_READ_OFFSET_POINTER, .numBytes = TEMP_READ_SIZE_BYTES_LS}, __END_READ_DATA__};
registerwritelist_t COMM_Write_struct_Conf_Register[] = {{.writeTo = CONF_REG_OFFSET_POINTER, .value = DUMMY_DATA, .mask = DUMMY_MASK}, __END_WRITE_DATA__};
registerreadlist_t COMM_Read_struct_Conf_Register[] = {{.readFrom = CONF_REG_OFFSET_POINTER, .numBytes = CONF_REG_SIZE_BYTES}, __END_READ_DATA__};
registercommandlist_t COMM_BlockWrite_struct_tLOW_Register[] = {{.pWriteBuffer = NULL, .writeTo = T_LOW_OFFSET_POINTER, .numBytes = SENSOR_T_LOW_SIZE_BYTES}, __END_WRITE_CMD__};
registerreadlist_t COMM_Read_struct_tLOW_Register[] = {{.readFrom = T_LOW_OFFSET_POINTER, .numBytes = TEMP_READ_SIZE_BYTES}, __END_READ_DATA__};
registercommandlist_t COMM_BlockWrite_struct_tHIGH_Register[] = {{.pWriteBuffer = NULL, .writeTo = T_HIGH_OFFSET_POINTER, .numBytes = SENSOR_T_HIGH_SIZE_BYTES}, __END_WRITE_CMD__};
registerreadlist_t COMM_Read_struct_tHIGH_Register[] = {{.readFrom = T_HIGH_OFFSET_POINTER, .numBytes = TEMP_READ_SIZE_BYTES}, __END_READ_DATA__};
registerreadlist_t COMM_Read_struct_Device_Info[] = {{.readFrom = SENSOR_INFO_OFFSET_POINTER, .numBytes = SENSOR_INFO_SIZE_BYTES}, __END_READ_DATA__};

//-----------------------------------------------------------------------
// Functions
//-----------------------------------------------------------------------
static uint8_t p3t1035xuk_p3t2030xuk_comm_handle_init(p3t1035xuk_p3t2030xuk_comm_sensorhandle_t *pSensorHandle, void *pBus, uint8_t index, uint16_t sAddress)
{
	uint8_t status;
	/*! Check the input parameters. */
	if ((pSensorHandle == NULL) || (pBus == NULL)){
		return SENSOR_ERROR_INVALID_PARAM;
	}
	pSensorHandle-> deviceInfo.deviceInstance = index;
	pSensorHandle-> deviceInfo.functionParam = NULL;
	pSensorHandle-> deviceInfo.idleFunction = NULL;
	/*! Initialize the Comm. */
	pSensorHandle-> pCommDrv = pBus;
	pSensorHandle-> slaveAddress = sAddress;
	pSensorHandle-> isInitialized = true;
	return SENSOR_ERROR_NONE;
}

static uint8_t p3t1035xuk_p3t2030xuk_comm_Driver_init(uint8_t comm_mode_drv)
{
	uint8_t status;
	if ( comm_mode_drv == COMM_MODE_I2C )
	{
		status = pDriverI3C->Uninitialize();
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}

		status = pDriverI3C->PowerControl(ARM_POWER_OFF);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}

		status = pDriverI3C->Initialize(I3C_S_SIGNAL_EVENT);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}

		status = pDriverI3C->PowerControl(ARM_POWER_FULL);
		if (ARM_DRIVER_OK != status){
			return SENSOR_ERROR_INIT;
		}

		status = pDriverI3C->BroadcastRSTDAA();
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}
		/*! Set the Power mode. */

		status = pDriverI3C->Uninitialize();
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}

		status = pDriverI3C->PowerControl(ARM_POWER_OFF);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}

		status = pDriverI2C->Initialize(I2C_S_SIGNAL_EVENT);
		if (ARM_DRIVER_OK != status){
			return SENSOR_ERROR_INIT;
		}
		/*!< Set the Power mode. */
		status = pDriverI2C->PowerControl(ARM_POWER_FULL);
		if (ARM_DRIVER_OK != status){
			return SENSOR_ERROR_INIT;
		}
		/*!< Set the speed. */
		status = pDriverI2C->Control(ARM_I2C_BUS_SPEED, ARM_I2C_BUS_SPEED_FAST);
		if (ARM_DRIVER_OK != status){
			return SENSOR_ERROR_INIT;
		}
		return SENSOR_ERROR_NONE;

	}
	else if( comm_mode_drv == COMM_MODE_I3C )
	{
		status = pDriverI3C->Initialize(I3C_S_SIGNAL_EVENT);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}
		/*! Set the Power mode. */
		status = pDriverI3C->PowerControl(ARM_POWER_FULL);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}

		status = pDriverI3C->BroadcastRSTDAA();
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}

		status = pDriverI3C->DirectSetSETDASA(P3T1035AUK_P3T2030CUK_7BIT_ADDR, P3T1035AUK_P3T2030CUK_7BIT_DYN_ADDR);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}

		status = pDriverI3C->DirectENEC(P3T1035AUK_P3T2030CUK_7BIT_DYN_ADDR, IBI_CMD);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}
	}
	else if( comm_mode_drv == I3C_WITH_I2C_COMPAT_MODE )
	{

		status = pDriverI3C->Initialize(I3C_S_SIGNAL_EVENT);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}
		/*! Set the Power mode. */
		status = pDriverI3C->PowerControl(ARM_POWER_FULL);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}

		status = pDriverI3C->BroadcastRSTDAA();
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}
	}
	return SENSOR_ERROR_NONE;
}

uint8_t p3t1035xuk_p3t2030xuk_init(uint8_t comm_mode_loc)
{
	uint8_t status;
	status = p3t1035xuk_p3t2030xuk_comm_Driver_init(comm_mode_loc);
	if ( status != SENSOR_ERROR_NONE ){
		return status;
	}
	if (comm_mode_loc == COMM_MODE_I2C)
	{
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleSensorReset, (void *)pDriverI2C, I2C_S_DEVICE_INDEX, GENERAL_CALL_ADDRESS);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleReadTemperature, (void *)pDriverI2C, I2C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleReadTemperature_ls, (void *)pDriverI2C, I2C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleConfReg, (void *)pDriverI2C, I2C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_Handle_tLOW, (void *)pDriverI2C, I2C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_Handle_tHIGH, (void *)pDriverI2C, I2C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleDeviceInfo, (void *)pDriverI2C, I2C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
	}
	else if(comm_mode_loc == COMM_MODE_I3C)
	{
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleSensorReset, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, GENERAL_CALL_ADDRESS);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleReadTemperature, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_DYN_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleReadTemperature_ls, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_DYN_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleConfReg, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_DYN_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_Handle_tLOW, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_DYN_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_Handle_tHIGH, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_DYN_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleDeviceInfo, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_DYN_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}

	}
	else if( comm_mode_loc == I3C_WITH_I2C_COMPAT_MODE)
	{
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleSensorReset, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, GENERAL_CALL_ADDRESS);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleReadTemperature, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleReadTemperature_ls, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleConfReg, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_Handle_tLOW, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_Handle_tHIGH, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
		status = p3t1035xuk_p3t2030xuk_comm_handle_init(&p3t1035xuk_p3t2030xuk_HandleDeviceInfo, (void *)pDriverI3C, I3C_S_DEVICE_INDEX, P3T1035AUK_P3T2030CUK_7BIT_ADDR);
		if ( status != SENSOR_ERROR_NONE ){
			return status;
		}
	}
	comm_mode = comm_mode_loc;
	return SENSOR_ERROR_NONE;
}

static uint8_t p3t1035xuk_p3t2030xuk_comm_read_with_offset(p3t1035xuk_p3t2030xuk_comm_sensorhandle_t *pSensorHandle, const registerreadlist_t *pReadList, uint8_t *pBuffer)
{
	uint8_t status;
	/*! Validate for the correct handle and register read list.*/
	if ((pSensorHandle == NULL) || (pReadList == NULL) || (pBuffer == NULL)){
		return SENSOR_ERROR_INVALID_PARAM;
	}
	/*! Check whether sensor handle is initialized before reading sensor data.*/
	if (pSensorHandle-> isInitialized != true){
		return SENSOR_ERROR_INIT;
	}
	/*! Parse through the read list and read the data one by one. */
	status = Sensor_COMM_Read( (void*) pSensorHandle-> pCommDrv, & pSensorHandle-> deviceInfo, pSensorHandle-> slaveAddress, pReadList, pBuffer, comm_mode);
	if (ARM_DRIVER_OK != status){
		return SENSOR_ERROR_READ;
	}
	return SENSOR_ERROR_NONE;
}

static uint8_t p3t1035xuk_p3t2030xuk_comm_write(p3t1035xuk_p3t2030xuk_comm_sensorhandle_t *pSensorHandle, const registerwritelist_t *pRegWriteList)
{
	int32_t status;
	/*! Validate for the correct handle and register write list.*/
	if ((pSensorHandle == NULL) || (pRegWriteList == NULL)){
		return SENSOR_ERROR_INVALID_PARAM;
	}
	/*! Check whether sensor handle is initialized before applying configuration.*/
	if (pSensorHandle-> isInitialized != true){
		return SENSOR_ERROR_INIT;
	}
	/*! Apply the Sensor Configuration based on the Register Write List */
	status = Sensor_COMM_Write((void *)pSensorHandle-> pCommDrv, & pSensorHandle-> deviceInfo, pSensorHandle-> slaveAddress, pRegWriteList,comm_mode);
	if (ARM_DRIVER_OK != status){
		return SENSOR_ERROR_WRITE;
	}
	return SENSOR_ERROR_NONE;
}

static uint8_t p3t1035xuk_p3t2030xuk_comm_block_write(p3t1035xuk_p3t2030xuk_comm_sensorhandle_t *pSensorHandle, const registercommandlist_t *pRegWriteList)
{
	int32_t status;
	uint8_t err_mask;
	/*! Validate for the correct handle and register write list.*/
	if ((pSensorHandle == NULL) || (pRegWriteList == NULL)){
		return SENSOR_ERROR_INVALID_PARAM;
	}
	/*! Check whether sensor handle is initialized before applying configuration.*/
	if (pSensorHandle-> isInitialized != true){
		return SENSOR_ERROR_INIT;
	}
	/*! Apply the Sensor Configuration based on the Register Write List */
	status = Sensor_COMM_BlockWrite((void*)pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress, pRegWriteList,comm_mode);
	if (ARM_DRIVER_OK != status){
		return SENSOR_ERROR_WRITE;
	}
	return SENSOR_ERROR_NONE;
}

static uint8_t p3t1035xuk_p3t2030xuk_comm_write_without_offset_mask(p3t1035xuk_p3t2030xuk_comm_sensorhandle_t *pSensorHandle, const registerwritelist_t *pRegWriteList)
{
	int32_t status;
	/*! Validate for the correct handle and register write list.*/
	if ((pSensorHandle == NULL) || (pRegWriteList == NULL)){
		return SENSOR_ERROR_INVALID_PARAM;
	}
	/*! Check whether sensor handle is initialized before applying configuration.*/
	if (pSensorHandle-> isInitialized != true){
		return SENSOR_ERROR_INIT;
	}
	/*! Apply the Sensor Configuration based on the Register Write List */
	status = Sensor_COMM_Write_without_offset_mask( (void*) pSensorHandle-> pCommDrv, & pSensorHandle-> deviceInfo, pSensorHandle-> slaveAddress, pRegWriteList, comm_mode);
	if (ARM_DRIVER_OK != status){
		return SENSOR_ERROR_WRITE;
	}
	return SENSOR_ERROR_NONE;
}

uint8_t p3t1035xuk_p3t2030xuk_sensor_reset(void)
{
	uint8_t status;
	status = p3t1035xuk_p3t2030xuk_comm_write_without_offset_mask( &p3t1035xuk_p3t2030xuk_HandleSensorReset, COMM_Write_struct_Software_Reset );
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_read_temperature(float * temperature_read)
{
	uint8_t status;
	int16_t Reg_Data;
	uint8_t COMM_Data_Buff_MCU[2] = {0, 0};
	status = p3t1035xuk_p3t2030xuk_comm_read_with_offset( &p3t1035xuk_p3t2030xuk_HandleReadTemperature, COMM_Read_struct_Temperature, (uint8_t*) & COMM_Data_Buff_MCU[0]);
	Reg_Data = ((uint16_t) COMM_Data_Buff_MCU[0]) << 8;
	Reg_Data = Reg_Data | ((uint16_t) COMM_Data_Buff_MCU[1]) << 0;
	Reg_Data = ( (Reg_Data) >> TEMP_READ_SHIFT );
	if (Reg_Data & (1 << (TEMP_ADC_BIT_RESOLUTION - 1))) {
	// extract magnitude from 2's complement for negative value
		Reg_Data = (~Reg_Data) + 1;
		*temperature_read = ADC_VOLT_RESOLUTION * Reg_Data;
		*temperature_read *= -1;
		return status;
	}
	else
	{
		*temperature_read = ADC_VOLT_RESOLUTION * Reg_Data;
	}
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_read_temperature_ls(int8_t * temperature_read)
{
	uint8_t status;
	uint8_t Reg_Data;
	uint8_t COMM_Data_Buff_MCU[1] = {0};
	status = p3t1035xuk_p3t2030xuk_comm_read_with_offset( &p3t1035xuk_p3t2030xuk_HandleReadTemperature, COMM_Read_struct_Temperature_ls, (uint8_t*) & COMM_Data_Buff_MCU[0]);
	Reg_Data = COMM_Data_Buff_MCU[0];
	if (Reg_Data & (1 << (TEMP_ADC_BIT_RESOLUTION_LS - 1))) {
	// extract magnitude from 2's complement for negative value
		Reg_Data = (~Reg_Data) + 1;
		*temperature_read = ADC_VOLT_RESOLUTION_LS * Reg_Data;
		*temperature_read *= -1;
		return status;
	}
	else
	{
		*temperature_read = ADC_VOLT_RESOLUTION_LS * Reg_Data;
	}
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_set_fn_mode(uint8_t fn_mode)
{
	uint8_t status;
	fn_mode = fn_mode << FUNC_MODE_SHIFT;
	COMM_Write_struct_Conf_Register[0].value = fn_mode;
	COMM_Write_struct_Conf_Register[0].mask = FUNC_MODE_MASK;
	status = p3t1035xuk_p3t2030xuk_comm_write (&p3t1035xuk_p3t2030xuk_HandleConfReg, COMM_Write_struct_Conf_Register );
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_get_fn_mode(uint8_t *fn_mode)
{
	uint8_t status;
	status = p3t1035xuk_p3t2030xuk_comm_read_with_offset( &p3t1035xuk_p3t2030xuk_HandleConfReg, COMM_Read_struct_Conf_Register, fn_mode );
	*fn_mode = FUNC_MODE_MASK & (*fn_mode);
	*fn_mode = (*fn_mode) >> FUNC_MODE_SHIFT;
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_set_latch_mode(uint8_t latch_mode)
{
	uint8_t status;
	latch_mode = latch_mode << LATCH_BIT_LC_SHIFT;
	COMM_Write_struct_Conf_Register[0].value = latch_mode;
	COMM_Write_struct_Conf_Register[0].mask = LATCH_BIT_LC_MASK;
	status = p3t1035xuk_p3t2030xuk_comm_write (&p3t1035xuk_p3t2030xuk_HandleConfReg, COMM_Write_struct_Conf_Register );
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_get_latch_mode(uint8_t *latch_mode)
{
	uint8_t status;
	status = p3t1035xuk_p3t2030xuk_comm_read_with_offset( &p3t1035xuk_p3t2030xuk_HandleConfReg, COMM_Read_struct_Conf_Register, latch_mode );
	*latch_mode = LATCH_BIT_LC_MASK & (*latch_mode);
	*latch_mode = (*latch_mode) >> LATCH_BIT_LC_SHIFT;
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_get_sensor_event(uint8_t *sensor_event_Flag_High, uint8_t *sensor_event_Flag_Low )
{
	uint8_t status;
	uint8_t sensor_event;
	status = p3t1035xuk_p3t2030xuk_comm_read_with_offset( &p3t1035xuk_p3t2030xuk_HandleConfReg, COMM_Read_struct_Conf_Register, &sensor_event );
	*sensor_event_Flag_High = (FLAG_FH_MASK & sensor_event)>>FLAG_FH_SHIFT;
	*sensor_event_Flag_Low = (FLAG_FL_MASK & sensor_event)>>FLAG_FL_SHIFT;
	return status;
}

uint8_t pt31035xuk_p3t2030xuk_set_conv_rate(uint8_t conv_rate)
{
	uint8_t status;
	conv_rate = conv_rate << CONV_RATE_SHIFT;
	COMM_Write_struct_Conf_Register[0].value = conv_rate;
	COMM_Write_struct_Conf_Register[0].mask = CONV_RATE_MASK;
	status = p3t1035xuk_p3t2030xuk_comm_write (&p3t1035xuk_p3t2030xuk_HandleConfReg, COMM_Write_struct_Conf_Register );
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_get_conv_rate(uint8_t *conv_rate)
{
	uint8_t status;
	status = p3t1035xuk_p3t2030xuk_comm_read_with_offset( &p3t1035xuk_p3t2030xuk_HandleConfReg, COMM_Read_struct_Conf_Register, conv_rate );
	*conv_rate = CONV_RATE_MASK & (*conv_rate);
	*conv_rate = (*conv_rate) >> CONV_RATE_SHIFT;
	return status;
}

uint8_t pt31035xuk_p3t2030xuk_set_tLOW(float t_LOW)
{
	int16_t adc_conv_count;
	uint8_t status;
	uint8_t t_LOW_arr[2];

	if (t_LOW > 0)
	{
		adc_conv_count = t_LOW / ADC_VOLT_RESOLUTION;
		adc_conv_count = adc_conv_count << TEMP_READ_SHIFT;
	}
	else
	{
		t_LOW*=-1;
		adc_conv_count = t_LOW / ADC_VOLT_RESOLUTION;
		adc_conv_count*=-1;
		adc_conv_count = adc_conv_count << TEMP_READ_SHIFT;

	}
	t_LOW_arr[0] = (adc_conv_count >> 8)& 0x00FF;
	t_LOW_arr[1] = (adc_conv_count >> 0)& 0x00FF;
	COMM_BlockWrite_struct_tLOW_Register[0].pWriteBuffer = &t_LOW_arr[0];
	status = p3t1035xuk_p3t2030xuk_comm_block_write (&p3t1035xuk_p3t2030xuk_Handle_tLOW, COMM_BlockWrite_struct_tLOW_Register );
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_get_tLOW(float * t_LOW)
{
	uint8_t status;
	int16_t Reg_Data;
	uint8_t COMM_Data_Buff_MCU[2] = {0, 0};
	status = p3t1035xuk_p3t2030xuk_comm_read_with_offset( &p3t1035xuk_p3t2030xuk_Handle_tLOW, COMM_Read_struct_tLOW_Register, (uint8_t*) & COMM_Data_Buff_MCU[0] );
	Reg_Data = ((uint16_t) COMM_Data_Buff_MCU[0]) << 8;
	Reg_Data = Reg_Data | ((uint16_t) COMM_Data_Buff_MCU[1]) << 0;
	Reg_Data = ( (Reg_Data) >> TEMP_READ_SHIFT );

	if (Reg_Data & (1 << (TEMP_ADC_BIT_RESOLUTION - 1))) {
	// extract magnitude from 2's complement for negative value
		Reg_Data = (~Reg_Data ) + 1;
		*t_LOW = ADC_VOLT_RESOLUTION * Reg_Data;
		*t_LOW *= -1;
		return status;
	}
	else
	{
		*t_LOW = ADC_VOLT_RESOLUTION * Reg_Data;
	}
	return status;
}

uint8_t pt31035xuk_p3t2030xuk_set_tHIGH(float t_HIGH)
{
	uint8_t status;
	uint16_t adc_conv_count;
	uint8_t t_HIGH_arr[2];
	if (t_HIGH > 0)
	{
		adc_conv_count = t_HIGH / ADC_VOLT_RESOLUTION;
		adc_conv_count = adc_conv_count << TEMP_READ_SHIFT;
	}
	else
	{
		t_HIGH*=-1;
		adc_conv_count = t_HIGH / ADC_VOLT_RESOLUTION;
		adc_conv_count*=-1;
		adc_conv_count = adc_conv_count << TEMP_READ_SHIFT;
	}
	t_HIGH_arr[0] = (adc_conv_count >> 8)& 0x00FF;
	t_HIGH_arr[1] = (adc_conv_count >> 0)& 0x00FF;
	COMM_BlockWrite_struct_tHIGH_Register[0].pWriteBuffer = &t_HIGH_arr[0];
	status = p3t1035xuk_p3t2030xuk_comm_block_write (&p3t1035xuk_p3t2030xuk_Handle_tHIGH, COMM_BlockWrite_struct_tHIGH_Register );
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_get_tHIGH(float * t_HIGH)
{
	uint8_t status;
	int16_t Reg_Data;
	uint8_t COMM_Data_Buff_MCU[2] = {0, 0};
	status = p3t1035xuk_p3t2030xuk_comm_read_with_offset( &p3t1035xuk_p3t2030xuk_Handle_tHIGH, COMM_Read_struct_tHIGH_Register, (uint8_t*) & COMM_Data_Buff_MCU[0] );
	Reg_Data = ((uint16_t) COMM_Data_Buff_MCU[0]) << 8;
	Reg_Data = Reg_Data | ((uint16_t) COMM_Data_Buff_MCU[1]) << 0;
	Reg_Data = ( (Reg_Data) >> TEMP_READ_SHIFT );
	if (Reg_Data & (1 << (TEMP_ADC_BIT_RESOLUTION - 1))) {
	// extract magnitude from 2's complement for negative value
		Reg_Data = (~Reg_Data ) + 1;
		*t_HIGH = ADC_VOLT_RESOLUTION * Reg_Data;
		*t_HIGH *= -1;
		return status;
	}
	else
	{
		*t_HIGH = ADC_VOLT_RESOLUTION * Reg_Data;
	}
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_get_Manufacturer_ID(uint16_t* Manufacturer_ID)
{
	uint8_t status;
	uint8_t COMM_Data_Buff_MCU[2] = {0, 0};
	status = p3t1035xuk_p3t2030xuk_comm_read_with_offset( &p3t1035xuk_p3t2030xuk_HandleDeviceInfo, COMM_Read_struct_Device_Info, (uint8_t*) & COMM_Data_Buff_MCU[0] );
	*Manufacturer_ID = ((uint16_t) COMM_Data_Buff_MCU[0]) << 8;
	*Manufacturer_ID = *Manufacturer_ID | ((uint16_t) COMM_Data_Buff_MCU[1]) << 0;
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_single_shot_config(config_params_sensor_t * config_params)
{
	uint8_t status;
	uint8_t fn_mode;
	uint8_t latch_mode;
	uint8_t conv_rate;
	uint8_t conf_reg;
	uint16_t tLOW;
	uint16_t tHIGH;
	fn_mode = config_params -> sensor_mode;
	fn_mode = ( fn_mode << FUNC_MODE_SHIFT ) & FUNC_MODE_MASK;
	latch_mode = config_params -> latch_mode;
	latch_mode = ( latch_mode << LATCH_BIT_LC_SHIFT ) & LATCH_BIT_LC_MASK;
	conv_rate = config_params -> conversion_rate;
	conv_rate = ( conv_rate << CONV_RATE_SHIFT ) & CONV_RATE_MASK;
	conf_reg = fn_mode | conv_rate | latch_mode;
	COMM_Write_struct_Conf_Register[0].value = conf_reg;
	COMM_Write_struct_Conf_Register[0].mask = CONV_RATE_MASK | FUNC_MODE_MASK | LATCH_BIT_LC_MASK;
	status = p3t1035xuk_p3t2030xuk_comm_write (&p3t1035xuk_p3t2030xuk_HandleConfReg, COMM_Write_struct_Conf_Register );
	tLOW = config_params -> tLOW;
	pt31035xuk_p3t2030xuk_set_tLOW(tLOW);
	tHIGH = config_params -> tHIGH;
	pt31035xuk_p3t2030xuk_set_tHIGH(tHIGH);
	return status;
}

uint8_t p3t1035xuk_p3t2030xuk_get_pid(uint8_t* pid_array)
{
	uint8_t status;
	status = pDriverI3C->DirectGetGETPID(P3T1035AUK_P3T2030CUK_7BIT_DYN_ADDR, pid_array);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}
	else
	{
		return SENSOR_ERROR_NONE;
	}
}

uint8_t p3t1035xuk_p3t2030xuk_get_bcr(uint8_t* bcr)
{
	uint8_t status;
	status = pDriverI3C->DirectGetGETBCR(P3T1035AUK_P3T2030CUK_7BIT_DYN_ADDR, bcr);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}
	else
	{
		return SENSOR_ERROR_NONE;
	}
}

uint8_t p3t1035xuk_p3t2030xuk_get_dcr(uint8_t* dcr)
{
	uint8_t status;
	status = pDriverI3C->DirectGetGETDCR(P3T1035AUK_P3T2030CUK_7BIT_DYN_ADDR, dcr);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}
	else
	{
		return SENSOR_ERROR_NONE;
	}
}

uint8_t p3t1035xuk_p3t2030xuk_get_device_status_arr(uint8_t* get_device_status_arr)
{
	uint8_t status;
	status = pDriverI3C->DirectGetGETSTATUS(P3T1035AUK_P3T2030CUK_7BIT_DYN_ADDR, get_device_status_arr);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_READ;
	}
	else
	{
		return SENSOR_ERROR_NONE;
	}
}

