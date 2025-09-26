/*
 * Copyright (c) 2015 - 2016, Freescale Semiconductor, Inc.
 * Copyright 2016-2017, 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file sensor_io_i2c.c
 * @brief The sensor_io_i2c.c file contains definitions for low-level interface functions
 *  for reading and writing data from/to sensor.
 */

#include "sensor_io_comm.h"
#include "sensor_drv.h"
#include "p3t1035xuk_p3t2030xuk.h"
/*******************************************************************************
 * Code
 ******************************************************************************/
/*! The interface function to block write commands to a sensor. */

int32_t Sensor_COMM_BlockWrite(void *pCommDrv,
                              registerDeviceInfo_t *devInfo,
                              uint16_t slaveAddress,
                              const registercommandlist_t *pCommandList,
							  uint8_t comm_mode)
{

    int32_t status;
    /*! Validate for the correct handle.*/
    if ((pCommDrv == NULL) || (pCommandList == NULL))
    {
        return SENSOR_ERROR_BAD_ADDRESS;
    }
    const registercommandlist_t *pCmd = pCommandList;
    /*! Update register values based on register write list unless the next Cmd is the list terminator */
    do
    { /*! Write the command based on the values in the command and value pair.*/
    	if (comm_mode == COMM_MODE_I2C)
    	{
    		status = Register_I2C_BlockWrite((ARM_DRIVER_I2C *)pCommDrv, devInfo, slaveAddress, pCmd->writeTo, pCmd->pWriteBuffer, pCmd->numBytes);
    	}
    	if( (comm_mode == COMM_MODE_I3C) || ( comm_mode == I3C_WITH_I2C_COMPAT_MODE) )
    	{
    		status = Register_I3C_BlockWrite((ARM_DRIVER_I3C *)pCommDrv, devInfo, slaveAddress, pCmd->writeTo, pCmd->pWriteBuffer, pCmd->numBytes, comm_mode&ONE_BIT);
    	}
        if (ARM_DRIVER_OK != status)
        {
            return SENSOR_ERROR_WRITE;
        }
    } while ((++pCmd)->writeTo != 0xFFFF);
    return SENSOR_ERROR_NONE;
}

/*! The interface function to write register data to a sensor. */


int32_t Sensor_COMM_Write(void *pCommDrv,
                         registerDeviceInfo_t *devInfo,
                         uint16_t slaveAddress,
                         const registerwritelist_t *pRegWriteList,
						 uint8_t comm_mode)
{
    int32_t status;
    bool repeatedStart;

    /*! Validate for the correct handle.*/
    if ((pCommDrv == NULL) || (pRegWriteList == NULL))
    {
        return SENSOR_ERROR_BAD_ADDRESS;
    }

    const registerwritelist_t *pCmd = pRegWriteList;

    /*! Update register values based on register write list unless the next Cmd is the list terminator */
    do
    {
        repeatedStart = (pCmd + 1)->writeTo != 0xFFFF;
        /*! Set the register based on the values in the register value pair.*/
    	if (comm_mode == COMM_MODE_I2C)
    	{
    		status = Register_I2C_Write((ARM_DRIVER_I2C *)pCommDrv, devInfo, slaveAddress, pCmd->writeTo, pCmd->value, pCmd->mask, repeatedStart);
    	}
    	if( (comm_mode == COMM_MODE_I3C) || ( comm_mode == I3C_WITH_I2C_COMPAT_MODE) )
    	{
    		status = Register_I3C_Write((ARM_DRIVER_I3C *)pCommDrv, devInfo, slaveAddress, pCmd->writeTo, pCmd->value, pCmd->mask, repeatedStart, comm_mode&ONE_BIT);
    	}
        if (ARM_DRIVER_OK != status)
        {
            return SENSOR_ERROR_WRITE;
        }
        ++pCmd;
    } while (repeatedStart);

    return SENSOR_ERROR_NONE;
}

/*! The interface function to write register data to a sensor. */

int32_t Sensor_COMM_Write_without_offset_mask(void *pCommDrv,
						 registerDeviceInfo_t *devInfo,
						 uint16_t slaveAddress,
						 const registerwritelist_t *pRegWriteList,
						 uint8_t comm_mode)
{
    int32_t status;
    bool repeatedStart;

    /*! Validate for the correct handle.*/
    if ((pCommDrv == NULL) || (pRegWriteList == NULL))
    {
        return SENSOR_ERROR_BAD_ADDRESS;
    }

    const registerwritelist_t *pCmd = pRegWriteList;

    /*! Update register values based on register write list unless the next Cmd is the list terminator */
    do
    {
        repeatedStart = (pCmd + 1)->writeTo != 0xFFFF;
        /*! Set the register based on the values in the register value pair.*/
    	if (comm_mode == COMM_MODE_I2C)
    	{
    		status = Register_I2C_Write_without_offset_without_mask((ARM_DRIVER_I2C *)pCommDrv, devInfo, slaveAddress, pCmd->value, repeatedStart);
    	}
    	if( (comm_mode == COMM_MODE_I3C) || ( comm_mode == I3C_WITH_I2C_COMPAT_MODE) )
    	{
    		status = Register_I3C_Write_without_offset_without_mask((ARM_DRIVER_I3C *)pCommDrv, devInfo, slaveAddress, pCmd->value, repeatedStart, comm_mode&ONE_BIT);
    	}
        if (ARM_DRIVER_OK != status)
        {
            return SENSOR_ERROR_WRITE;
        }
        ++pCmd;
    } while (repeatedStart);

    return SENSOR_ERROR_NONE;
}

/*! The interface function to read register data from a sensor. */
int32_t Sensor_COMM_Read(void *pCommDrv,
                        registerDeviceInfo_t *devInfo,
                        uint16_t slaveAddress,
                        const registerreadlist_t *pReadList,
                        uint8_t *pOutBuffer,
						uint8_t comm_mode)
{
    int32_t status;
    uint8_t *pBuf;
    /*! Validate for the correct handle.*/
    if (pCommDrv == NULL || pReadList == NULL || pOutBuffer == NULL)
    {
        return SENSOR_ERROR_BAD_ADDRESS;
    }
    const registerreadlist_t *pCmd = pReadList;

    /*! Traverse the read list and read the registers one by one unless the register read list numBytes is zero*/
    for (pBuf = pOutBuffer; pCmd->numBytes != 0; pCmd++)
    {
    	if (comm_mode == COMM_MODE_I2C)
    	{
    		status = Register_I2C_Read((ARM_DRIVER_I2C *)pCommDrv, devInfo, slaveAddress, pCmd->readFrom, pCmd->numBytes, pBuf);
    	}
    	if( (comm_mode == COMM_MODE_I3C) || ( comm_mode == I3C_WITH_I2C_COMPAT_MODE) )
    	{
    		status = Register_I3C_Read((ARM_DRIVER_I3C *)pCommDrv, devInfo, slaveAddress, pCmd->readFrom, pCmd->numBytes, pBuf, comm_mode&ONE_BIT);
    	}
        if (ARM_DRIVER_OK != status)
        {
            return SENSOR_ERROR_READ;
        }
        pBuf += pCmd->numBytes;
    }
    return SENSOR_ERROR_NONE;
}
