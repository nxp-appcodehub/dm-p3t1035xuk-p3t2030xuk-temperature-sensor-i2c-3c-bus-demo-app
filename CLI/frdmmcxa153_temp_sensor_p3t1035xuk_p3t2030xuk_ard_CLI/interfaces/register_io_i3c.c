/*
 * Copyright (c) 2015 - 2016, Freescale Semiconductor, Inc.
 * Copyright 2016-2017, 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file register_io_i2c.c
 * @brief The register_io_i2c.c file contains definitions for low-level interface functions
 *  for reading and writing sensor registers.
 */

/* Standard C Includes */

/* ISSDK Includes */
#include "register_io_i3c.h"
#include "issdk_hal.h"
#include "p3t1035xuk_p3t2030xuk_drv.h"


/*******************************************************************************
 * Types
 ******************************************************************************/
#define I3C_COUNT (sizeof(i3cBases) / sizeof(void *))

/*******************************************************************************
 * Variables
 ******************************************************************************/
#if defined(CPU_MCXN947VDF_cm33_core0) || defined(CPU_MCXN547VDF_cm33_core0)
LPI3C_Type *const i3cBases[] = LPI3C_BASE_PTRS;
#else
I3C_Type *const i3cBases[] = I3C_BASE_PTRS;
#endif
volatile bool b_I3C_CompletionFlag[I3C_COUNT] = {false};
volatile uint32_t g_I3C_ErrorEvent[I3C_COUNT] = {ARM_I3C_EVENT_TRANSFER_DONE};

volatile bool g_masterCompletionFlag = false;
volatile bool g_ibiWonFlag = false;
volatile status_t g_completionStatus = kStatus_Success;

uint8_t g_master_ibiBuff[8];
static uint8_t g_ibiUserBuff[8];

extern void i3c_master_callback(I3C_Type *base, i3c_master_handle_t *handle, status_t status, void *userData);
/*******************************************************************************
 * Code
 ******************************************************************************/

/* The I3C Signal Event Handler function. */
void I3C_SignalEvent_t(uint32_t event){

    if (event != ARM_I3C_EVENT_TRANSFER_DONE)
    {
        g_I3C_ErrorEvent[0] = event;
    }
    b_I3C_CompletionFlag[0] = true;
}
void i3c_master_callback(I3C_Type *base, i3c_master_handle_t *handle, status_t status, void *userData)
{
    if (status == kStatus_I3C_IBIWon)
    {
        g_ibiWonFlag = true;
    }
    else
    {
        /* Signal transfer complete when received complete status. */
    	b_I3C_CompletionFlag[0] = true;
    }

    g_completionStatus = status;
}

void i3c_master_ibi_callback(I3C_Type *base, i3c_master_handle_t *handle, i3c_ibi_type_t ibiType, i3c_ibi_state_t ibiState)
{
	ibi_hit = 1;
}
/*! The interface function to block write sensor registers. */
int32_t Register_I3C_BlockWrite(ARM_DRIVER_I3C *pCommDrv,
                                registerDeviceInfo_t *devInfo,
                                uint16_t slaveAddress,
                                uint8_t offset,
                                const uint8_t *pBuffer,
                                uint8_t bytesToWrite,
								uint8_t i3c_mode)
{
    int32_t status;
    uint8_t buffer[SENSOR_MAX_REGISTER_COUNT];
    buffer[0] = offset;
    if(bytesToWrite >= SENSOR_MAX_REGISTER_COUNT)
    	return ARM_DRIVER_ERROR;
    memcpy(buffer + 1, pBuffer, bytesToWrite);
    b_I3C_CompletionFlag[devInfo->deviceInstance] = false;
    g_I3C_ErrorEvent[devInfo->deviceInstance] = ARM_I3C_EVENT_TRANSFER_DONE;
    status = pCommDrv->MasterTransmit(slaveAddress, buffer, bytesToWrite + 1, false, i3c_mode);
    if (ARM_DRIVER_OK == status)
    {
        /* Wait for completion */
    	while (!b_I3C_CompletionFlag[devInfo->deviceInstance])
    	{
    		if (devInfo->idleFunction)
				{
					devInfo->idleFunction(devInfo->functionParam);
				}
			else
				{
					__NOP();
				}
    	}
        if (g_I3C_ErrorEvent[devInfo->deviceInstance] != ARM_I3C_EVENT_TRANSFER_DONE)
        {
            status = ARM_DRIVER_ERROR;
        }
    }
    return status;
}

/*! The interface function to write a sensor register. */
int32_t Register_I3C_Write(ARM_DRIVER_I3C *pCommDrv,
                           registerDeviceInfo_t *devInfo,
                           uint16_t slaveAddress,
                           uint8_t offset,
                           uint8_t value,
                           uint8_t mask,
                           bool repeatedStart,
						   uint8_t i3c_mode)
{
    int32_t status;
    uint8_t config[] = {offset, 0x00};

    /*! Set the register based on the values in the register value pair configuration.*/
    if (mask)
    {
    	b_I3C_CompletionFlag[devInfo->deviceInstance] = false;
        g_I3C_ErrorEvent[devInfo->deviceInstance] = ARM_I3C_EVENT_TRANSFER_DONE;
        /*! Send the register address to read from.*/
        status = pCommDrv->MasterTransmit(slaveAddress, &config[0], 1, true, i3c_mode);

        if (ARM_DRIVER_OK == status)
        {
        	while (!b_I3C_CompletionFlag[devInfo->deviceInstance])
        	{
        		if (devInfo->idleFunction)
    				{
    					devInfo->idleFunction(devInfo->functionParam);
    				}
    			else
    				{
    					__NOP();
    				}
        	}
            if (g_I3C_ErrorEvent[devInfo->deviceInstance] != ARM_I3C_EVENT_TRANSFER_DONE)
            {
                return ARM_DRIVER_ERROR;
            }
        }
        else
        {
            return status;
        }

        b_I3C_CompletionFlag[devInfo->deviceInstance] = false;
        g_I3C_ErrorEvent[devInfo->deviceInstance] = ARM_I3C_EVENT_TRANSFER_DONE;

        /*! Read the value.*/
        status = pCommDrv->MasterReceive(slaveAddress, &config[1], 1, false, i3c_mode);
        if (ARM_DRIVER_OK != status)
        {
            return status;
        }
        /*! 'OR' in the requested values to the current contents of the register */
        config[1] = (config[1] & ~mask) | (value & mask);
    }
    else
    {
        /*! Overwrite the register with specified value.*/
        config[1] = value;
    }
    b_I3C_CompletionFlag[devInfo->deviceInstance] = false;
    g_I3C_ErrorEvent[devInfo->deviceInstance] = ARM_I3C_EVENT_TRANSFER_DONE;
    /*!  Write the updated value. */
    status = pCommDrv->MasterTransmit(slaveAddress, config, sizeof(config), repeatedStart, i3c_mode);
    if (ARM_DRIVER_OK == status)
    {
        /* Wait for completion */
    	while (!b_I3C_CompletionFlag[devInfo->deviceInstance])
    	{

		if (devInfo->idleFunction)
			{
				devInfo->idleFunction(devInfo->functionParam);
			}
		else
		{
			__NOP();
		}
    	}

        if (g_I3C_ErrorEvent[devInfo->deviceInstance] != ARM_I3C_EVENT_TRANSFER_DONE)
        {
            status = ARM_DRIVER_ERROR;
        }
    }
    return status;
}

/*! The interface function to write a sensor register. */
int32_t Register_I3C_Write_without_offset_without_mask(ARM_DRIVER_I3C *pCommDrv,
                           registerDeviceInfo_t *devInfo,
                           uint16_t slaveAddress,
                           uint8_t value,
                           bool repeatedStart,
						   uint8_t i3c_mode)
{
    int32_t status;
    uint8_t config[] = {value};
    b_I3C_CompletionFlag[devInfo->deviceInstance] = false;
	g_I3C_ErrorEvent[devInfo->deviceInstance] = ARM_I3C_EVENT_TRANSFER_DONE;
	/*! Send the register address to read from.*/
	status = pCommDrv->MasterTransmit(slaveAddress, config, sizeof(config), repeatedStart, i3c_mode);
	if (ARM_DRIVER_OK == status)
	{
		while (!b_I3C_CompletionFlag[devInfo->deviceInstance])
		{
			if (devInfo->idleFunction)
				{
					devInfo->idleFunction(devInfo->functionParam);
				}
			else
				{
					__NOP();
				}
		}
		if (g_I3C_ErrorEvent[devInfo->deviceInstance] != ARM_I3C_EVENT_TRANSFER_DONE)
		{
			return ARM_DRIVER_ERROR;
		}
	}
    return status;
}
/*! The interface function to read a sensor register. */
int32_t Register_I3C_Read(ARM_DRIVER_I3C *pCommDrv,
                          registerDeviceInfo_t *devInfo,
                          uint16_t slaveAddress,
                          uint8_t offset,
                          uint8_t length,
                          uint8_t *pOutBuffer,
						  uint8_t i3c_mode)
{
    int32_t status;
    uint8_t config[] = {offset, 0x00};

    b_I3C_CompletionFlag[devInfo->deviceInstance] = false;
    g_I3C_ErrorEvent[devInfo->deviceInstance] = ARM_I3C_EVENT_TRANSFER_DONE;

    status = pCommDrv->MasterTransmit(slaveAddress, &offset, 1, true, i3c_mode);
    if (ARM_DRIVER_OK == status)
    {
        /* Wait for completion without calling idle function. */
    	while (!b_I3C_CompletionFlag[devInfo->deviceInstance])
	   {
		   __NOP();
	   }

		if (g_I3C_ErrorEvent[devInfo->deviceInstance] != ARM_I3C_EVENT_TRANSFER_DONE)
		{
			return ARM_DRIVER_ERROR;
		}
    }
    else
    {
        return status;
    }

    /*! Read and update the value.*/
    status = pCommDrv->MasterReceive(slaveAddress, pOutBuffer, length, false, i3c_mode);
    return status;
}

