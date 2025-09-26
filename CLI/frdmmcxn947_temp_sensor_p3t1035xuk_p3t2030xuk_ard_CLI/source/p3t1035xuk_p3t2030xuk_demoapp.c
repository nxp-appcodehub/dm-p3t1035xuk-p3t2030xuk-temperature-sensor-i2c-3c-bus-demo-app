/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file p3t1035xuk_p3t2030xuk_demoapp.c
 * @brief The p3t1035xuk_p3t2030xuk_demoapp.c file implements the ISSDK p3t1035xuk_p3t2030xuk or P3T2030xUK Temperature Sensor
 *      .
 */

#include"fsl_debug_console_cmsis.h"
#include"p3t1035xuk_p3t2030xuk_drv.h"
#include"hardware_init.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define FONT_RED    "\x1b[31m"
#define FONT_GREEN  "\x1b[32m"
#define FONT_YELLOW "\x1b[33m"
#define FONT_BLUE   "\x1b[34m"
#define FONT_MAGENTA "\x1b[35m"
#define FONT_CYAN   "\x1b[36m"
#define FONT_GRAY   "\x1b[37m"
#define FONT_RESET  "\x1b[0m"
#define NEW_LINE	"\r\n"

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint8_t ret_status;
uint32_t scanf_input0;
uint32_t scanf_input1;
float scanf_input_float;
config_params_sensor_t sensor_init_config;

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
static void press_enter( void );
static void ret_status_check( void );
static void fill_sensor_init_config(void);
static void get_comm_mode( void );
static void sensor_reset_call( void );
static void sensor_active_profile( void );
static void sensor_reset_call( void );
static void get_conv_rate( void );
static void set_conv_rate( void );
static void get_fn_mode( void );
static void set_fn_mode( void );
static void read_temp_ls( void );
static void read_temp( void );
static void check_sensor_event( void );
static void get_latch_mode( void );
static void set_latch_mode( void );
static void get_t_LOW_limit( void );
static void set_t_LOW_limit( void );
static void get_t_HIGH_limit( void );
static void set_t_HIGH_limit( void );
static void get_sensor_info( void );
static void ccc_commands( void );

/*******************************************************************************
 * Code
 ******************************************************************************/
static void press_enter( void )
{
	uint8_t dummy;
	PRINTF(  FONT_YELLOW"Hint: Press ENTER" NEW_LINE NEW_LINE );
	do
	{
		dummy = GETCHAR();
	} while( dummy != 13 );
	return;
}

static void ret_status_check( void )
{
if( ret_status != SENSOR_ERROR_NONE )
	{
	PRINTF( FONT_RED"SENSOR_ERROR_" );
	switch ( ret_status )
		{
		case SENSOR_ERROR_INVALID_PARAM:
			PRINTF("INVALID_PARAM" NEW_LINE NEW_LINE );
			return;
		case SENSOR_ERROR_BAD_ADDRESS:
			PRINTF("BAD_ADDRESS" NEW_LINE NEW_LINE );
			return;
		case SENSOR_ERROR_INIT:
			PRINTF("INIT" NEW_LINE NEW_LINE );
			return;
		case SENSOR_ERROR_WRITE:
			PRINTF("WRITE" NEW_LINE NEW_LINE );
			return;
		case SENSOR_ERROR_READ:
			PRINTF("READ" NEW_LINE NEW_LINE );
			return;
		}
	}
}

static void fill_sensor_init_config( void )
{
    sensor_init_config.sensor_mode = FN_MODE_CONTINUOUS;
    sensor_init_config.latch_mode = NON_LATCH_MODE;
    sensor_init_config.tLOW = 20;
    sensor_init_config.tHIGH = 28;
    return;
}

static void get_comm_mode( void )
{
	switch ( comm_mode )
	{
	case COMM_MODE_I2C:
		PRINTF( FONT_GRAY"  sensor is currently using the I²C communication interface"NEW_LINE NEW_LINE );
		break;
	case COMM_MODE_I3C:
		PRINTF( FONT_GRAY"  sensor is currently using the I3C communication interface"NEW_LINE NEW_LINE );
		break;
	case I3C_WITH_I2C_COMPAT_MODE:
		PRINTF( FONT_GRAY"  sensor is currently using the I3C operating in I2C compatibility mode"NEW_LINE NEW_LINE );
		break;
	default:
		PRINTF( FONT_RED"  error:" NEW_LINE NEW_LINE );
		break;
	}
	return;
}

static void sensor_active_profile( void )
{
	PRINTF( FONT_MAGENTA"  Sensor device settings:" NEW_LINE NEW_LINE );
	PRINTF(" " );
	get_comm_mode();
	PRINTF(" " );
	get_fn_mode();
	PRINTF(" " );
	get_latch_mode();
	PRINTF(" " );
	get_t_LOW_limit();
	PRINTF(" " );
	get_t_HIGH_limit();
	return;
}

static void sensor_reset_call( void )
{
	ret_status = p3t1035xuk_p3t2030xuk_init( COMM_MODE_I2C );
	ret_status_check();
	ret_status = p3t1035xuk_p3t2030xuk_sensor_reset();
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;
	PRINTF( FONT_GREEN"  Sensor reset success"NEW_LINE NEW_LINE );
	PRINTF( FONT_GREEN"  Sensor device settings has been reset to power-up values"NEW_LINE NEW_LINE );
	return;
}

static void get_conv_rate( void )
{
	int8_t conv_rate;
	ret_status = p3t1035xuk_p3t2030xuk_get_conv_rate( &conv_rate );
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;
	PRINTF( FONT_GRAY"conversion rate = " );
	switch( conv_rate )
	{
	case CONV_RATE_DEFAULT:
		PRINTF("0.25 Hz" NEW_LINE NEW_LINE );
		break;
	case CONV_RATE_1HZ:
		PRINTF("1.0 Hz" NEW_LINE NEW_LINE );
		break;
	case CONV_RATE_4HZ:
		PRINTF("4.0 Hz" NEW_LINE NEW_LINE );
		break;
	case CONV_RATE_8HZ:
		PRINTF("8.0 Hz" NEW_LINE NEW_LINE );
		break;
	default:
		break;
	}
	return;
}

static void set_conv_rate( void )
{
	PRINTF( FONT_MAGENTA"  Modify sensor's conversion rate for continuous conversion mode" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"1" FONT_CYAN" 0.25 Hz" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"2" FONT_CYAN" 1.0 Hz" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"3" FONT_CYAN" 4.0 Hz" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"4" FONT_CYAN" 8.0 Hz" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"Hint: press your choice :" );
	scanf_input1 = GETCHAR();
	PRINTF( NEW_LINE NEW_LINE );
	switch ( scanf_input1 )
	{
	case '1':
		ret_status = pt31035xuk_p3t2030xuk_set_conv_rate( CONV_RATE_DEFAULT );
		ret_status_check();
		if( ret_status != SENSOR_ERROR_NONE )return;
		break;
	case '2':
		ret_status = pt31035xuk_p3t2030xuk_set_conv_rate( CONV_RATE_1HZ );
		ret_status_check();
		if( ret_status != SENSOR_ERROR_NONE )return;
		break;
	case '3':
		ret_status = pt31035xuk_p3t2030xuk_set_conv_rate( CONV_RATE_4HZ );
		ret_status_check();
		if( ret_status != SENSOR_ERROR_NONE )return;
		break;
	case '4':
		ret_status = pt31035xuk_p3t2030xuk_set_conv_rate( CONV_RATE_8HZ );
		ret_status_check();
		if( ret_status != SENSOR_ERROR_NONE )return;
		break;
	default:
		PRINTF( FONT_GRAY"  exited sub-page without modifying sensor's conversion rate" NEW_LINE NEW_LINE );
		break;
	}
	return;
}

static void get_fn_mode( void )
{
	int8_t fn_mode;
	ret_status = p3t1035xuk_p3t2030xuk_get_fn_mode( &fn_mode );
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;
	switch( fn_mode )
	{
	case FN_MODE_SHUTDWN:
		PRINTF( FONT_GRAY"  sensor operational mode = shutdown" NEW_LINE NEW_LINE );
		break;
	case FN_MODE_ONE_SHOT:
		PRINTF( FONT_GRAY"  sensor operational mode = one-shot" NEW_LINE NEW_LINE );
		break;
	case FN_MODE_CONTINUOUS:
		PRINTF( FONT_GRAY"  sensor operational mode = continuous-conversion mode with " );
		get_conv_rate();
		break;
	default:
		break;
	}
	return;
}

static void set_fn_mode( void )
{
	uint8_t yes_or_no;
	get_fn_mode();
	if( ret_status != SENSOR_ERROR_NONE )return;
	PRINTF( FONT_MAGENTA"  Modify sensor's operational mode :" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"1" FONT_CYAN" shutdown mode" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"2" FONT_CYAN" one-shot" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"3" FONT_CYAN" continuous conversion mode" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"Hint: press your choice :" );
	scanf_input1 = GETCHAR();
	PRINTF( NEW_LINE NEW_LINE );
	switch ( scanf_input1 )
	{
	case '1':
		ret_status = p3t1035xuk_p3t2030xuk_set_fn_mode( FN_MODE_SHUTDWN );
		ret_status_check();
		if( ret_status != SENSOR_ERROR_NONE )return;
		PRINTF( FONT_GREEN"  sensor's operational mode modified to shutdown mode"NEW_LINE NEW_LINE );
		break;
	case '2':
		ret_status = p3t1035xuk_p3t2030xuk_set_fn_mode( FN_MODE_ONE_SHOT );
		ret_status_check();
		if( ret_status != SENSOR_ERROR_NONE )return;
		PRINTF( FONT_GREEN"  sensor's operational mode modified to one-shot mode"NEW_LINE NEW_LINE );
		PRINTF( FONT_GRAY"  Note: sensor bounce back to shutdown mode after a one-shot conversion" NEW_LINE NEW_LINE );
		break;
	case '3':
		ret_status = p3t1035xuk_p3t2030xuk_set_fn_mode( FN_MODE_CONTINUOUS );
		ret_status_check();
		if( ret_status != SENSOR_ERROR_NONE )return;
		set_conv_rate();
		PRINTF( FONT_GREEN"  senosor's operational mode modified to continuous conversion mode and " );
		get_conv_rate();
		break;
	default:
		PRINTF( FONT_GRAY"  exited sub-page without changing sensor's operational mode" NEW_LINE NEW_LINE );
		break;
	}
	return;
}

static void read_temp_ls( void )
{
	int8_t temperature;
	int8_t fn_mode;
	ret_status = p3t1035xuk_p3t2030xuk_get_fn_mode( &fn_mode );
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;
	if ( fn_mode == FN_MODE_SHUTDWN )
	{
		PRINTF(  FONT_GRAY"  shut-down" );
	}
	if ( fn_mode == FN_MODE_ONE_SHOT )
	{
		PRINTF(  FONT_GRAY"  one-shot" );
		if( ret_status != SENSOR_ERROR_NONE )return;
	}
	else if ( fn_mode == FN_MODE_CONTINUOUS )
	{
		PRINTF( FONT_GRAY"  continuous conversion" );
	}
	ret_status = p3t1035xuk_p3t2030xuk_read_temperature_ls( &temperature );
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;
	PRINTF(  FONT_GRAY"  temperature reading = " FONT_GREEN"%d°C" NEW_LINE NEW_LINE,temperature );
	return;
}

static void read_temp( void )
{
	float temperature;
	int8_t fn_mode;
	ret_status = p3t1035xuk_p3t2030xuk_get_fn_mode( &fn_mode );
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;
	if ( fn_mode == FN_MODE_SHUTDWN )
	{
		PRINTF(  FONT_GRAY"  shut-down" );
	}
	if ( fn_mode == FN_MODE_ONE_SHOT )
	{
		PRINTF(  FONT_GRAY"  one-shot" );
	}
	else if ( fn_mode == FN_MODE_CONTINUOUS )
	{
		PRINTF( FONT_GRAY"  continuous conversion" );
	}
	ret_status = p3t1035xuk_p3t2030xuk_read_temperature( &temperature );
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;
	PRINTF(  FONT_GRAY"  temperature sensor reading = " FONT_GREEN"%.4f°C" NEW_LINE NEW_LINE,temperature );
	return;
}

static void check_sensor_event( void )
{
	int8_t fn_mode;
	uint8_t sensor_event_Flag_High= FALSE;
	uint8_t sensor_event_Flag_Low= FALSE;
	ret_status = p3t1035xuk_p3t2030xuk_get_sensor_event( &sensor_event_Flag_High, &sensor_event_Flag_Low );
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;

	if ( (  sensor_event_Flag_High == TRUE ) || (  sensor_event_Flag_Low == TRUE ) )
	{
		if (  sensor_event_Flag_Low == TRUE )
		{
			PRINTF( FONT_RED"  under temperature flag is set" NEW_LINE NEW_LINE );
		}
		if (  sensor_event_Flag_High == TRUE )
		{
			PRINTF( FONT_RED"  over temperature flag is set" NEW_LINE NEW_LINE );
		}
		press_enter();
	}
	return;
}

static void get_latch_mode( void )
{
	int8_t latch_mode;
	ret_status = p3t1035xuk_p3t2030xuk_get_latch_mode( &latch_mode );
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;
	if ( latch_mode == NON_LATCH_MODE )
	{
		PRINTF( FONT_GRAY"  sensor is in non-latch mode" NEW_LINE NEW_LINE );
	}
	else if ( latch_mode == LATCH_MODE )
	{
		PRINTF( FONT_GRAY"  sensor is in latch mode" NEW_LINE NEW_LINE );
	}
	return;
}

static void set_latch_mode( void )
{
	get_latch_mode();
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;
	PRINTF( FONT_MAGENTA"  sensor event latch setting:" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"1" FONT_CYAN" set non-latch mode" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"2" FONT_CYAN" set latch mode" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"Hint: press your choice :" );
	scanf_input1 = GETCHAR();
	PRINTF( NEW_LINE NEW_LINE );
	switch ( scanf_input1 )
	{
	case '1':
		ret_status = p3t1035xuk_p3t2030xuk_set_latch_mode( NON_LATCH_MODE );
		ret_status_check();
		if( ret_status != SENSOR_ERROR_NONE )return;
		PRINTF( FONT_GREEN"  sensor event programmed for non-latch mode"NEW_LINE NEW_LINE );
		break;
	case '2':
		ret_status = p3t1035xuk_p3t2030xuk_set_latch_mode( LATCH_MODE );
		ret_status_check();
		if( ret_status != SENSOR_ERROR_NONE )return;
		PRINTF( FONT_GREEN"  sensor event programmed for latch mode"NEW_LINE NEW_LINE );
		break;
	default:
		PRINTF( FONT_GRAY"  exited sub-page without changing sensor event latch setting" NEW_LINE NEW_LINE );
		break;
	}
	return;
}

static void get_t_LOW_limit( void )
{
	float tLOW;
	ret_status = p3t1035xuk_p3t2030xuk_get_tLOW( &tLOW );
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;
	PRINTF( FONT_GRAY"  sensor's tLOW threshold  = %.4f°C" NEW_LINE NEW_LINE,tLOW );
	return;
}

static void set_t_LOW_limit( void )
{
	get_t_LOW_limit();
	if( ret_status != SENSOR_ERROR_NONE )return;
	PRINTF(  FONT_MAGENTA"  Modify the sensor's tLOW threshold ? Press ( Y/N ):" );
	uint8_t yes_or_no;
	yes_or_no = GETCHAR();
	if( ( yes_or_no != 'y' ) && ( yes_or_no != 'Y' ) )
	{
		PRINTF( NEW_LINE NEW_LINE FONT_GRAY"  exited sub-page  without changing sensor's tLOW threshold" NEW_LINE NEW_LINE );
	}
	else
	{
		PRINTF(  NEW_LINE NEW_LINE FONT_CYAN"  type sensor's new temperature tLOW threshold, ranging from -40 °C to +125 °C and press ENTER:" );
		SCANF("%f", &scanf_input_float );
		if( ( scanf_input_float < -40 )||( scanf_input_float > 125 ) )
		{
			PRINTF( NEW_LINE NEW_LINE  FONT_GRAY"  Invalid input exited sub-page  without changing sensor's tLOW threshold" NEW_LINE NEW_LINE );
			return;
		}
		ret_status =  pt31035xuk_p3t2030xuk_set_tLOW( scanf_input_float );
		ret_status_check();
		if( ret_status != SENSOR_ERROR_NONE )return;
		PRINTF( NEW_LINE NEW_LINE FONT_GREEN"  sensor's t_LOW set to %.4f°C"NEW_LINE NEW_LINE,scanf_input_float );
	}
	return;
}

static void get_t_HIGH_limit( void )
{
	float tHIGH;
	ret_status = p3t1035xuk_p3t2030xuk_get_tHIGH( &tHIGH );
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;
	PRINTF(  FONT_GRAY"  sensor's temperature tHIGH threshold = %.4f°C" NEW_LINE NEW_LINE,tHIGH );
	return;
}

static void set_t_HIGH_limit( void )
{
	get_t_HIGH_limit();
	if( ret_status != SENSOR_ERROR_NONE )return;
	PRINTF(  FONT_MAGENTA"  change sensor's temperature tHIGH threshold ? Press ( Y/N ):" );
	uint8_t yes_or_no;
	yes_or_no = GETCHAR();
	if( ( yes_or_no != 'y' ) && ( yes_or_no != 'Y' ) )
	{
		PRINTF( NEW_LINE NEW_LINE  FONT_GRAY"  exited sub-page  without changing sensor's tHIGH threshold" NEW_LINE NEW_LINE );
	}
	else
	{
		PRINTF(  NEW_LINE NEW_LINE FONT_CYAN"  type sensor's new temperature tHIGH threshold, ranging from -40 °C to +125 °C and press ENTER:" );
		SCANF("%f", &scanf_input_float );
		if( ( scanf_input_float < -40 )||( scanf_input_float > 125 ) )
		{
			PRINTF( NEW_LINE NEW_LINE  FONT_GRAY"  Invalid input exited sub-page  without changing sensor's tHIGH threshold" NEW_LINE NEW_LINE );
			return;
		}
		ret_status =  pt31035xuk_p3t2030xuk_set_tHIGH( scanf_input_float );
		ret_status_check();
		if( ret_status != SENSOR_ERROR_NONE )return;
		PRINTF( NEW_LINE NEW_LINE FONT_GREEN"  sensor's t_HIGH set to %.4f°C"NEW_LINE NEW_LINE, scanf_input_float );
	}
	return;
}

static void get_sensor_info( void )
{
	uint16_t device_info;
	PRINTF( FONT_MAGENTA" sensor's information" NEW_LINE NEW_LINE );
	ret_status = p3t1035xuk_p3t2030xuk_get_Manufacturer_ID( &device_info );
	ret_status_check();
	if( ret_status!=SENSOR_ERROR_NONE )return;
	PRINTF( FONT_GRAY" sensor's manufacturer ID = 0x%.4x" NEW_LINE NEW_LINE ,device_info );
	return;
}

static void set_sensor_comm( void )
{
	static int8_t sensor_comm = 1;
	comm_mode = sensor_comm%2;
	ret_status = p3t1035xuk_p3t2030xuk_init( comm_mode );
	ret_status_check();
	if( ret_status != SENSOR_ERROR_NONE )return;
	switch( comm_mode )
	{
	case 0:
		PRINTF( FONT_GRAY"  COMM is updated to I2C" NEW_LINE NEW_LINE );
		break;
	case 1:
		PRINTF( FONT_GRAY"  COMM is updated to I3C" NEW_LINE NEW_LINE );
		break;
	default:
		break;
	}
	sensor_comm++;
	return;
}

static void ccc_commands( void )
{
	uint8_t status;
	uint8_t pid_array[6];
	uint8_t bcr;
	uint8_t dcr;
	uint8_t get_device_status_arr[2];

	PRINTF( FONT_MAGENTA"  CCC Commands :" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"1" FONT_CYAN" Get PID" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"2" FONT_CYAN" Get BCR" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"3" FONT_CYAN" Get DCR" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"4" FONT_CYAN" Get Device Status Array" NEW_LINE NEW_LINE );
	PRINTF( FONT_YELLOW"Hint: press your choice :" );
	scanf_input1 = GETCHAR();
	PRINTF( NEW_LINE NEW_LINE );
	switch ( scanf_input1 )
	{
	case '1':
		status = p3t1035xuk_p3t2030xuk_get_pid(pid_array);
		PRINTF( FONT_MAGENTA"  PID Array : 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x" NEW_LINE NEW_LINE, pid_array[0], pid_array[1], pid_array[2], pid_array[3], pid_array[4], pid_array[5] );
		break;
	case '2':
		status = p3t1035xuk_p3t2030xuk_get_bcr(&bcr);
		PRINTF( FONT_MAGENTA"  BCR : 0x%x" NEW_LINE NEW_LINE, bcr);
		break;
	case '3':
		status = p3t1035xuk_p3t2030xuk_get_dcr(&dcr);
		PRINTF( FONT_MAGENTA"  DCR : 0x%x" NEW_LINE NEW_LINE, dcr);
		break;
	case '4':
		status = p3t1035xuk_p3t2030xuk_get_device_status_arr(get_device_status_arr);
		PRINTF( FONT_MAGENTA"  Get Device Status Array : 0x%x 0x%x " NEW_LINE NEW_LINE, get_device_status_arr[0], get_device_status_arr[1] );
		break;
	}
	return;
}
/*!
 * @brief Main function
 */
int main( void )
{
#if RTE_I2C2_DMA_EN
	 edma_config_t edmaConfig = {0};
	 EDMA_GetDefaultConfig(&edmaConfig);
	 CLOCK_EnableClock(kCLOCK_Dma0);
	 EDMA_Init(DMA0, &edmaConfig);
#endif

	BOARD_InitHardware();
    ret_status = p3t1035xuk_p3t2030xuk_init( COMM_MODE_I2C );
    ret_status_check();
    fill_sensor_init_config();
	ret_status = p3t1035xuk_p3t2030xuk_single_shot_config( &sensor_init_config );
	ret_status_check();

	while ( 1 )
	{
		PRINTF( FONT_MAGENTA"  Main Page - P3T1035xUK or P3T2030xUK -" NEW_LINE NEW_LINE );
		PRINTF( FONT_MAGENTA"  Demo application - Temperature sensor controlled via i2c or i3c -" NEW_LINE NEW_LINE );
		if( ( comm_mode == COMM_MODE_I2C ) || ( comm_mode == I3C_WITH_I2C_COMPAT_MODE ) )
		{
			PRINTF( FONT_YELLOW"0" FONT_CYAN" Reset sensor's device settings to power up values" NEW_LINE NEW_LINE );
		}
		else
		{
			PRINTF( FONT_YELLOW"0" FONT_CYAN" Execute CCC Commands" NEW_LINE NEW_LINE );
		}
		PRINTF( FONT_YELLOW"1" FONT_CYAN" View sensor's device settings" NEW_LINE NEW_LINE );
		PRINTF( FONT_YELLOW"2" FONT_CYAN" View/Modify sensor's operating mode" NEW_LINE NEW_LINE );
		PRINTF( FONT_YELLOW"3" FONT_CYAN" Control the sensor's event latch setting" NEW_LINE NEW_LINE );
		PRINTF( FONT_YELLOW"4" FONT_CYAN" View or change the sensor's tLOW temperature limit" NEW_LINE NEW_LINE );
		PRINTF( FONT_YELLOW"5" FONT_CYAN" View or change the sensor's tHIGH temperature limit" NEW_LINE NEW_LINE );
		PRINTF( FONT_YELLOW"6" FONT_CYAN" View high-resolution temperature readings from the sensor" NEW_LINE NEW_LINE );
		PRINTF( FONT_YELLOW"7" FONT_CYAN" View low-resolution temperature readings from the sensor" NEW_LINE NEW_LINE );
		PRINTF( FONT_YELLOW"8" FONT_CYAN" Retrieve the sensor's manufacturer ID" NEW_LINE NEW_LINE );
		PRINTF( FONT_YELLOW"9" FONT_CYAN" Switch Sensor COMM" NEW_LINE NEW_LINE );
		PRINTF( FONT_YELLOW"Hint: press your choice :" );
		scanf_input0 = GETCHAR();
		PRINTF( NEW_LINE NEW_LINE );
		switch ( scanf_input0 )
		{
		case '0':
			if( ( comm_mode == COMM_MODE_I2C ) || ( comm_mode == I3C_WITH_I2C_COMPAT_MODE ) )
			{
				sensor_reset_call();
			}
			else
			{
				ccc_commands();
			}
			break;
		case '1':
			sensor_active_profile();
			break;
		case '2':
			set_fn_mode();
			break;
		case '3':
			set_latch_mode();
			break;
		case '4':
			set_t_LOW_limit();
			break;
		case '5':
			set_t_HIGH_limit();
			break;
		case '6':
			read_temp();
			break;
		case '7':
			read_temp_ls();
			break;
		case '8':
			get_sensor_info();
			break;
		case '9':
			set_sensor_comm();
			break;
		default:
			break;
		}
		press_enter();
		if( ibi_hit == 1 )
		{
			PRINTF( FONT_MAGENTA"  in-band-interrupt received from sensor" NEW_LINE NEW_LINE );
			ibi_hit = 0;
		}
		check_sensor_event();
	}
	return 0;
}
