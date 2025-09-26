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

#include"p3t1035xuk_p3t2030xuk_drv.h"
#include"hardware_init.h"
#include "dib.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

#define VALID_HEADER "*#*"
#define VALID_FOOTER "^&@"

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint8_t ret_status;

config_params_sensor_t sensor_init_config;

static IOStates_t uartCaptureState=STATE_IDLE;
static int pktcount= 0;
unsigned char proc_buffer[256];
extern char buf_read_write[256];
//char buf_read_write[256];
//extern int count;
int proc_data_flag = 0;
int interrupt_wait = 1;
static char headerbytes[3] = {0};
static char footerbytes[3] = {0};
extern volatile bool rxBufferEmpty		;
extern volatile bool txBufferFull		;
extern volatile bool txOnGoing			;
extern volatile bool rxOnGoing			;
/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*******************************************************************************
 * Code
 ******************************************************************************/


int processReceivedPacket(unsigned char rx_byte)
{
	/*
	 * Header Byte buffering
	 * */
	headerbytes[0]=headerbytes[1];
	headerbytes[1]=headerbytes[2];
	headerbytes[2]=rx_byte;
	/*
	 * Footer Byte buffering
	 * */
	footerbytes[0]=footerbytes[1];
	footerbytes[1]=footerbytes[2];
	footerbytes[2]=rx_byte;
	/*
	 * Header Comparison
	 * */
	if(strncmp(headerbytes,VALID_HEADER,3)==0)
	{
		uartCaptureState=STATE_HEADER;

	}
	/*
	 * Footer Comparison
	 * */
	if(strncmp(footerbytes,VALID_FOOTER,3)==0)
	{
		uartCaptureState=STATE_FOOTER;
	}
	switch(uartCaptureState)
	{
	case STATE_IDLE:
		break;
	case STATE_HEADER:
		pktcount=0;
		memset(proc_buffer,0,256);
		uartCaptureState=STATE_DATA;
		break;
	case STATE_DATA:
		proc_buffer[pktcount]=rx_byte;
		pktcount++;
		uartCaptureState=STATE_DATA;
		break;
	case STATE_FOOTER:
		proc_data_flag = 1;
		proc_buffer[pktcount-2] = '\0';
		uartCaptureState=STATE_IDLE;
		break;
	}
	return 0;
}


static void fill_sensor_init_config( void )
{
    sensor_init_config.sensor_mode = FN_MODE_CONTINUOUS;
    sensor_init_config.latch_mode = NON_LATCH_MODE;
    sensor_init_config.tLOW = 20;
    sensor_init_config.tHIGH = 28;
    return;
}


/*!
 * @brief Main function
 */

int main( void )
{
	int blen;
	uint8_t *imsg;
	uint8_t *omsg;
	parse_vcom_t vcom_msg;
	vcom_msg.isize = 0;
	vcom_msg.osize=0;
	vcom_msg.imsg=imsg;
	vcom_msg.omsg=omsg;

#if RTE_I2C2_DMA_EN
	 edma_config_t edmaConfig = {0};
	 EDMA_GetDefaultConfig(&edmaConfig);
	 CLOCK_EnableClock(kCLOCK_Dma0);
	 EDMA_Init(DMA0, &edmaConfig);
#endif
	BOARD_InitHardware();
    ret_status = p3t1035xuk_p3t2030xuk_init( COMM_MODE_I2C );
    fill_sensor_init_config();
	ret_status = p3t1035xuk_p3t2030xuk_single_shot_config( &sensor_init_config );

	while(1){

			if(proc_data_flag == 0)
			{
				char data = 0;
				rxOnGoing = true;
				DEMO_USART.Receive(&data, 1);
				while(rxOnGoing);
				processReceivedPacket(data);
			}
			else{
				vcom_msg.imsg = malloc(proc_buffer[0]);
				vcom_msg.isize = proc_buffer[0];
				vcom_msg.itype = proc_buffer[1];
				memcpy(vcom_msg.imsg, proc_buffer + 2, proc_buffer[0]);
						//to           from              no. of bytes
				p3t1035xuk_Handling(&vcom_msg);

				free(vcom_msg.imsg);

				char uart_tx_buffer[256];    // 1024

				uart_tx_buffer[0] = '*';
				uart_tx_buffer[1] = '#';
				uart_tx_buffer[2] = '*';

				blen = buf_read_write[0]+2;

				memcpy(uart_tx_buffer + 3, buf_read_write, buf_read_write[0]+2);

				uart_tx_buffer[3 + 0 + blen] = '^';
				uart_tx_buffer[3 + 1 + blen] = '&';
				uart_tx_buffer[3 + 2 + blen] = '@';

				txOnGoing = true;
				DEMO_USART.Send(uart_tx_buffer, blen + 6);
				while(txOnGoing);

				proc_data_flag = 0;
				interrupt_wait = 0;

				memset(proc_buffer, 0, sizeof(proc_buffer));
				memset(buf_read_write, 0, sizeof(buf_read_write));
			}
	   }
}
