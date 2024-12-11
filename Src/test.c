/**
 ******************************************************************************
 * @file    test.c
 * @brief   This file contains all Test Functions
 *
 * @author  Jainil Patel
 * @date    12/5/2024
 *
 ******************************************************************************
 */
#include "test.h"
#include "i2c.h"
#include "lcd.h"
#include "zx.h"
#include <stdio.h>

void test_all(void)
{
	test_i2c_write();
	test_i2c_read();
	test_zx_read();
	test_lcd_write_cmd();
	test_lcd_readaddr();
	test_lcd_write_data();
}

void test_i2c_write(void)
{
    i2c_start();
    if(i2c_write(ZX_ADDR) == 0)
    {
        printf("i2c_write()  passed\r\n");
    }
	else
	{
		printf("i2c_write() failed\r\n");
	}

    i2c_stop();
}

void test_i2c_read(void)
{
	i2c_start();
	i2c_write(ZX_ADDR);
	i2c_write(ZX_STATUS);
	i2c_start();
	i2c_write(ZX_ADDR | 0x01);
	int i = i2c_read();
	i2c_stop();
	if( (i == 129 || i == 1))
	{
		printf("i2c_read() passed\r\n");
	}
	else
	{
		printf("i2c_read() failed\r\n");
	}
}

void test_zx_read(void)
{
	uint8_t data = zx_read(ZX_MODEL);
	if( data == 0)
	{
		printf("zx_read() passed\r\n");
	}
	else
	{
		printf("zx_read() failed\r\n");
	}
}

void test_lcd_write_cmd(void)
{
	if(lcd_write_cmd(0x20) == 0)
	{
		printf("LCD Write Command passed\r\n");
	}
	else
	{
		printf("lcd_write_cmd() failed\r\n");
	}
}

void test_lcd_readaddr(void)
{
	lcd_gotoxy(0,0);
	if(lcd_readaddr() == 0x80)
	{
		printf("lcd_readaddr passed\r\n");
	}
	else
	{
		printf("'cd_readaddr failed\r\n");
	}

}

void test_lcd_write_data(void)
{
	if(lcd_write_data('A') == 0)
	{
		printf("lcd_write_data() passed\r\n");
	}
	else
	{
		printf("lcd_write_data() failed\r\n");
	}
}

