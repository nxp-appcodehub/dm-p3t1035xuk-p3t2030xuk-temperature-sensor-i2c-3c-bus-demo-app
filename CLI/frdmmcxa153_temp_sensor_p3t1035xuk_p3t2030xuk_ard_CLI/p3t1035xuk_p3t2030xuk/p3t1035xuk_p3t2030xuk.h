/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * p3t1035xuk_p3t2030xuk_drv.h
 */

#ifndef p3t1035xuk_p3t2030xuk_H_
#define p3t1035xuk_p3t2030xuk_H_

/*******************************************************************************
 * Definitions
 ******************************************************************************/
/*! @def    p3t1035xuk_p3t2030xuk_REG_SIZE_BYTE
 *  @brief  The size of Registers of p3t1035xuk_p3t2030xuk. */


#define COMM_MODE_I2C				0x0
#define COMM_MODE_I3C				0x1
#define I3C_WITH_I2C_COMPAT_MODE	0x2	//I2C Mode with I3C Driver

#define IBI_CMD						0X01

#define GENERAL_CALL_ADDRESS			0x0
#define SENSOR_RESET_COMMAND			0x6
#define DUMMY_OFFSET					0xAA
#define MASK_DISABLE					0

#define TEMP_READ_OFFSET_POINTER		0
#define CONF_REG_OFFSET_POINTER			1
#define T_LOW_OFFSET_POINTER			2
#define T_HIGH_OFFSET_POINTER			3
#define SENSOR_INFO_OFFSET_POINTER		4


#define TEMP_READ_SIZE_BYTES			(2)
#define TEMP_READ_SIZE_BYTES_LS			(1)
#define CONF_REG_SIZE_BYTES				(1)
#define SENSOR_T_LOW_SIZE_BYTES  	  	(2)
#define SENSOR_T_HIGH_SIZE_BYTES	    (2)
#define SENSOR_INFO_SIZE_BYTES    		(2)


#define TEMP_READ_SHIFT					(4)
#define TEMP_READ_MASK					0x0FFF
#define TEMP_ADC_BIT_RESOLUTION			12
#define TEMP_ADC_BIT_RESOLUTION_LS		8
#define ADC_VOLT_RESOLUTION     		(0.0625)
#define ADC_VOLT_RESOLUTION_LS     		(1)

#define ONE_BIT							(1)
#define TWO_BITS						(0x3)
#define ALL_BITS						(0xFF)

#define FALSE							0
#define TRUE							1

#define DUMMY_MASK						0xFF
#define DUMMY_DATA						0xAA

#define FUNC_MODE_SHIFT					0
#define FUNC_MODE_MASK					(TWO_BITS<<FUNC_MODE_SHIFT)

#define LATCH_BIT_LC_SHIFT				2
#define LATCH_BIT_LC_MASK				(ONE_BIT<<LATCH_BIT_LC_SHIFT)

#define FLAG_FL_SHIFT					3
#define FLAG_FL_MASK					(ONE_BIT<<FLAG_FL_SHIFT)

#define FLAG_FH_SHIFT					4
#define FLAG_FH_MASK					(ONE_BIT<<FLAG_FH_SHIFT)

#define CONV_RATE_SHIFT					5
#define CONV_RATE_MASK					(TWO_BITS<<CONV_RATE_SHIFT)

#define FN_MODE_SHUTDWN					0
#define FN_MODE_ONE_SHOT				1
#define FN_MODE_CONTINUOUS				2

#define NON_LATCH_MODE					0
#define LATCH_MODE						1

#define CONV_RATE_DEFAULT				0
#define CONV_RATE_1HZ					1
#define CONV_RATE_4HZ					2
#define CONV_RATE_8HZ					3

#endif /* p3t1035xuk_p3t2030xuk_H_ */
