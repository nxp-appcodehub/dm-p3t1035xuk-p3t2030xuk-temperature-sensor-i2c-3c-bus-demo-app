/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include "dib.h"
#include <stdlib.h>
#include <string.h>
#include <Driver_I2C.h>
#include "RTE_Device.h"
#include <frdmmcxa153.h>
#include <issdk_hal.h>
#include "hardware_init.h"
#include "p3t1035xuk_p3t2030xuk_drv.h"
char buf_read_write[256];
uint8_t r_status;
enum BaseBoard
{
    FRDM_MCXA153,
    FRDM_MCXN947,
};
void p3t1035xuk_Handling(parse_vcom_t *vcom_msg){
	uint8_t action = vcom_msg->imsg[0];

	switch(action){

	case(p3t1035xuk_init):
		buf_read_write[0] = 2;
		buf_read_write[1] = 1;
		buf_read_write[2] = FRDM_MCXA153;
		buf_read_write[3] = comm_mode;

		break;
	case(p3t1035xuk_p3t2030xuk_Set_Comm):
		uint8_t setcomm_byte_array[1] = { vcom_msg->imsg[1]};

		uint8_t comm_mode;

		memcpy(&comm_mode, setcomm_byte_array, sizeof(uint8_t));

		r_status = p3t1035xuk_p3t2030xuk_init( comm_mode );

		vcom_msg->omsg = (uint8_t*)malloc(1*(sizeof(uint8_t)));
		memcpy(vcom_msg->omsg, &comm_mode, sizeof(uint8_t));
		vcom_msg->osize = 1;
		vcom_msg->otype = 1;
		uint32_t j = 0x7fff;
		while(j--);
		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = vcom_msg->omsg[0];
		break;
	case(p3t1035xuk_Set_tLow_tHigh):
		uint8_t byte_array[4] = { vcom_msg->imsg[1], vcom_msg->imsg[2], vcom_msg->imsg[3], vcom_msg->imsg[4] };
		uint8_t byte_array1[4] = { vcom_msg->imsg[5], vcom_msg->imsg[6], vcom_msg->imsg[7], vcom_msg->imsg[8] };
		float tLow;
		float tHigh;
		memcpy(&tLow, byte_array, sizeof(float));
		memcpy(&tHigh, byte_array1, sizeof(float));

		r_status =  pt31035xuk_p3t2030xuk_set_tLOW( tLow );
		r_status =  pt31035xuk_p3t2030xuk_set_tHIGH( tHigh );

		float Get_tLow;
		float Get_tHigh;

		r_status =  p3t1035xuk_p3t2030xuk_get_tLOW( &Get_tLow );
		r_status =  p3t1035xuk_p3t2030xuk_get_tHIGH( &Get_tHigh );

		vcom_msg->omsg = (uint8_t*)malloc(2*(sizeof(float)));
		memcpy(vcom_msg->omsg, &Get_tLow, sizeof(float));
		memcpy(vcom_msg->omsg + 4, &Get_tHigh, sizeof(float));
		vcom_msg->osize = 8;
		vcom_msg->otype = 1;

		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = vcom_msg->omsg[0];
		buf_read_write[3] = vcom_msg->omsg[1];
		buf_read_write[4] = vcom_msg->omsg[2];
		buf_read_write[5] = vcom_msg->omsg[3];
		buf_read_write[6] = vcom_msg->omsg[4];
		buf_read_write[7] = vcom_msg->omsg[5];
		buf_read_write[8] = vcom_msg->omsg[6];
		buf_read_write[9] = vcom_msg->omsg[7];
		break;

	case(p3t1035xuk_Read_tempreatureLs):
		uint8_t temperature_lr;
		r_status = p3t1035xuk_p3t2030xuk_read_temperature_ls( &temperature_lr );

		vcom_msg->omsg = (uint8_t*)malloc(sizeof(uint8_t));
		vcom_msg->omsg[0] = (uint8_t)(temperature_lr);
		vcom_msg->osize = 1;
		vcom_msg->otype = 0;

		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = vcom_msg->omsg[0];

		free(vcom_msg->omsg);
		break;

	case(p3t1035xuk_Read_tempreatureHs):
			float temperature_hr;
			r_status = p3t1035xuk_p3t2030xuk_read_temperature( &temperature_hr );
			vcom_msg->omsg = (uint8_t*)malloc(sizeof(float));
			memcpy(vcom_msg->omsg, &temperature_hr, sizeof(float));
			vcom_msg->osize = 4;
			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;
			buf_read_write[2] = vcom_msg->omsg[0];
			buf_read_write[3] = vcom_msg->omsg[1];
			buf_read_write[4] = vcom_msg->omsg[2];
			buf_read_write[5] = vcom_msg->omsg[3];

			free(vcom_msg->omsg);
			break;
	case(p3t1035xuk_Reset):
			p3t1035xuk_p3t2030xuk_sensor_reset();
			uint32_t i = 0x7fff;
			while(i--);
			float Get_tLowReset;
			float Get_tHighReset;
			uint8_t Getfnmode;
			uint8_t Getconv_rate;
			uint8_t Getlatch_mode;

			r_status =  p3t1035xuk_p3t2030xuk_get_tLOW( &Get_tLowReset );
			r_status =  p3t1035xuk_p3t2030xuk_get_tHIGH( &Get_tHighReset );
			r_status =  p3t1035xuk_p3t2030xuk_get_fn_mode( &Getfnmode );
			r_status =  p3t1035xuk_p3t2030xuk_get_conv_rate( &Getconv_rate );
			r_status =  p3t1035xuk_p3t2030xuk_get_latch_mode( &Getlatch_mode );

			vcom_msg->omsg = (uint8_t*)malloc(2*(sizeof(float))+3*(sizeof(uint8_t)));
			memcpy(vcom_msg->omsg, &Get_tLowReset, sizeof(float));
			memcpy(vcom_msg->omsg + 4, &Get_tHighReset, sizeof(float));
			memcpy(vcom_msg->omsg + 8, &Getfnmode, sizeof(uint8_t));
			memcpy(vcom_msg->omsg + 9, &Getconv_rate, sizeof(uint8_t));
			memcpy(vcom_msg->omsg + 10, &Getlatch_mode, sizeof(uint8_t));
			vcom_msg->osize = 11;
			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;
			buf_read_write[2] = vcom_msg->omsg[0];
			buf_read_write[3] = vcom_msg->omsg[1];
			buf_read_write[4] = vcom_msg->omsg[2];
			buf_read_write[5] = vcom_msg->omsg[3];
			buf_read_write[6] = vcom_msg->omsg[4];
			buf_read_write[7] = vcom_msg->omsg[5];
			buf_read_write[8] = vcom_msg->omsg[6];
			buf_read_write[9] = vcom_msg->omsg[7];
			buf_read_write[10] = vcom_msg->omsg[8];
			buf_read_write[11] = vcom_msg->omsg[9];
			buf_read_write[12] = vcom_msg->omsg[10];
			free(vcom_msg->omsg);
			break;
	case(p3t1035xuk_ReadDeviceID):

			uint16_t device_info;
			r_status = p3t1035xuk_p3t2030xuk_get_Manufacturer_ID( &device_info );
			vcom_msg->omsg = (uint8_t*)malloc(sizeof(uint16_t));
			memcpy(vcom_msg->omsg, &device_info, sizeof(uint16_t));
			vcom_msg->osize = 2;
			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;
			buf_read_write[2] = vcom_msg->omsg[0];
			buf_read_write[3] = vcom_msg->omsg[1];

			free(vcom_msg->omsg);
			break;
	case(p3t1035xuk_SensorConfig):
			uint8_t cfg_byte_array[1] = { vcom_msg->imsg[1]};
			uint8_t cfg_byte_array1[1] = { vcom_msg->imsg[2]};
			uint8_t cfg_byte_array2[1] = { vcom_msg->imsg[3]};

			uint8_t fnmode;
			uint8_t conv_rate;
			uint8_t latch_mode;

			memcpy(&fnmode, cfg_byte_array, sizeof(uint8_t));
			memcpy(&conv_rate, cfg_byte_array1, sizeof(uint8_t));
			memcpy(&latch_mode, cfg_byte_array2, sizeof(uint8_t));

			r_status =  p3t1035xuk_p3t2030xuk_set_fn_mode( fnmode );
			r_status =  pt31035xuk_p3t2030xuk_set_conv_rate( conv_rate );
			r_status =  p3t1035xuk_p3t2030xuk_set_latch_mode( latch_mode );

			// update with Invalid values
			fnmode = 0xAA;
			conv_rate = 0xAA;
			latch_mode = 0xAA;
			uint32_t count_i = 0x7fff;
			while(count_i--);
			r_status =  p3t1035xuk_p3t2030xuk_get_fn_mode( &fnmode );
			r_status =  p3t1035xuk_p3t2030xuk_get_conv_rate( &conv_rate );
			r_status =  p3t1035xuk_p3t2030xuk_get_latch_mode( &latch_mode );

			vcom_msg->omsg = (uint8_t*)malloc(3*(sizeof(uint8_t)));
			memcpy(vcom_msg->omsg, &fnmode, sizeof(uint8_t));
			memcpy(vcom_msg->omsg + 1, &conv_rate, sizeof(uint8_t));
			memcpy(vcom_msg->omsg + 2, &latch_mode, sizeof(uint8_t));
			vcom_msg->osize = 3;
			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;
			buf_read_write[2] = vcom_msg->omsg[0];
			buf_read_write[3] = vcom_msg->omsg[1];
			buf_read_write[4] = vcom_msg->omsg[2];
			break;
	case(p3t1035xuk_ccc_commands):

			uint8_t pid_arr[6];
			uint8_t bcr;
			uint8_t dcr;
			uint8_t dev_status[2];

			r_status =	p3t1035xuk_p3t2030xuk_get_pid(pid_arr);
			r_status =	p3t1035xuk_p3t2030xuk_get_bcr(&bcr);
			r_status =	p3t1035xuk_p3t2030xuk_get_dcr(&dcr);
			r_status =	p3t1035xuk_p3t2030xuk_get_device_status_arr(dev_status);

			vcom_msg->omsg = (uint8_t*)malloc(10*(sizeof(uint8_t)));
			memcpy(vcom_msg->omsg, pid_arr, 6*sizeof(uint8_t));
			memcpy(vcom_msg->omsg + 6, &bcr, sizeof(uint8_t));
			memcpy(vcom_msg->omsg + 7, &dcr, sizeof(uint8_t));
			memcpy(vcom_msg->omsg + 8, dev_status, 2*sizeof(uint8_t));
			vcom_msg->osize = 10;
			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;
			buf_read_write[2] = vcom_msg->omsg[0];
			buf_read_write[3] = vcom_msg->omsg[1];
			buf_read_write[4] = vcom_msg->omsg[2];
			buf_read_write[5] = vcom_msg->omsg[3];
			buf_read_write[6] = vcom_msg->omsg[4];
			buf_read_write[7] = vcom_msg->omsg[5];
			buf_read_write[8] = vcom_msg->omsg[6];
			buf_read_write[9] = vcom_msg->omsg[7];
			buf_read_write[10] = vcom_msg->omsg[8];
			buf_read_write[11] = vcom_msg->omsg[9];
			free(vcom_msg->omsg);
			break;
	case(p3t1035xuk_get_flags):

			uint8_t ot_flag;
			uint8_t ut_flag;
			r_status =	p3t1035xuk_p3t2030xuk_get_sensor_event(&ot_flag, &ut_flag);
			vcom_msg->omsg = (uint8_t*)malloc(2*(sizeof(uint8_t)));
			memcpy(vcom_msg->omsg, &ot_flag, sizeof(uint8_t));
			memcpy(vcom_msg->omsg + 1, &ut_flag, sizeof(uint8_t));
			vcom_msg->osize = 2;
			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;
			buf_read_write[2] = vcom_msg->omsg[0];
			buf_read_write[3] = vcom_msg->omsg[1];
			free(vcom_msg->omsg);
			break;
	case(p3t1035xuk_ibi_response):

			uint8_t ibi_response;
			vcom_msg->omsg = (uint8_t*)malloc((sizeof(uint8_t)));
			memcpy(vcom_msg->omsg, &ibi_hit, sizeof(uint8_t));
			vcom_msg->osize = 1;
			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;
			buf_read_write[2] = vcom_msg->omsg[0];
			free(vcom_msg->omsg);
			ibi_hit = 0;
			break;
	}
}
