/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef DIB_H_
#define DIB_H_

#include "../p3t1035xuk_p3t2030xuk/p3t1035xuk_p3t2030xuk_drv.h"

void p3t1035xuk_Handling(parse_vcom_t *vcom_msg);

#define p3t1035xuk_init 0
#define p3t1035xuk_p3t2030xuk_Set_Comm 1
#define p3t1035xuk_Set_tLow_tHigh 2
#define p3t1035xuk_Read_tempreatureLs 3
#define p3t1035xuk_Read_tempreatureHs 4
#define p3t1035xuk_Reset 5
#define p3t1035xuk_ReadDeviceID 6
#define p3t1035xuk_SensorConfig 7
#define p3t1035xuk_ccc_commands 8
#define p3t1035xuk_get_flags 9
#define p3t1035xuk_ibi_response 10

#endif /* DIB_H_ */
