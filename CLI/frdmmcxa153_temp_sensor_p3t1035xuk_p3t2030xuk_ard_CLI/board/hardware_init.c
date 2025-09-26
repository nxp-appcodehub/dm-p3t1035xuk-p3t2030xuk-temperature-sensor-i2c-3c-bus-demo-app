/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*${header:start}*/
#include "pin_mux.h"
#include "clock_config.h"
#include "board.h"
#include "fsl_debug_console_cmsis.h"
/*${header:end}*/

/*${variable:start}*/

/*${variable:end}*/
/*${function:start}*/
void BOARD_UARTInitDebugConsole(void)
{
	CLOCK_SetClockDiv(kCLOCK_DivLPUART0, 1u);
	CLOCK_AttachClk(BOARD_DEBUG_UART_CLK_ATTACH);
    RESET_ClearPeripheralReset(BOARD_DEBUG_UART_RST);
    DebugConsole_Init();
    DebugConsole_PowerControl();
    DebugConsole_Control();
}
void BOARD_InitHardware(void)
{
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    CLOCK_SetClockDiv( kCLOCK_DivI3C0_FCLK, 2U );
    CLOCK_AttachClk( kFRO_HF_DIV_to_I3C0FCLK );
    BOARD_BootClockFRO48M();
    RESET_PeripheralReset( kI3C0_RST_SHIFT_RSTn );
    BOARD_UARTInitDebugConsole();
}
