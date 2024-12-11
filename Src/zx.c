
/**
 ******************************************************************************
 * @file    zx.c
 * @brief   This file contains all necessary Functions to control the ZX Sensor via I2C
 *
 * @author  Jainil Patel
 * @date    12/08/2024
 *
 ******************************************************************************
 */
#include "i2c.h"
#include "zx.h"
#include <stdio.h>

int zx_read(uint8_t addr)
{
	i2c_start();
	// Write the Address of ZX Sensor
	i2c_write(ZX_ADDR);
	// Write the Address you want to read from
	i2c_write(addr);
	// Restart
	i2c_start();
	// Write address with LSB as 1 for read
	i2c_write(ZX_ADDR | 0x1);
	int i = i2c_read();
	i2c_stop();
	return i;

}
bool gestureAvailable(void)
{
	// read the Status
	uint8_t status = zx_read(ZX_STATUS);
	// Compare it to check if the Status is Available
	status &= 0b00011100;
	// Return true if Gesture available
	if(status)
	{
		return true;
	}
	return false;
}

uint8_t readGesture(void)
{
	// Read Gesture from the Sensor
	uint8_t gesture = zx_read(ZX_GESTURE);
	return gesture;
}


