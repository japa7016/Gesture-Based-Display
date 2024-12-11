/**
 ******************************************************************************
 * @file    main.c
 * @brief   A main c file
 *
 * @author  Jainil Patel
 * @date    11/30/2024
 *
 ******************************************************************************
 */

#include <stdio.h>
#include "i2c.h"
#include "zx.h"
#include "state.h"
#include "test.h"
#include "lcd.h"
int main(void)
{
	/* You can use the Command Shell Console in STM32CubeIDE or an
	 * external program such as Putty or TeraTerm to view printf output.
	 * The settings are: Baud: 9600, Parity: None, Stop Bits: 1 with
	 * the ST-Link COM port setting.
	 * Clocks: Processor = 48 Mhz. AHB = 48 MHz. APB = 24 MHz.
	 */
	i2c_init();
	test_all();

}
