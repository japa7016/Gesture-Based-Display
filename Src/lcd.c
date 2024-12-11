/**
 ******************************************************************************
 * @file    lcd.c
 * @brief   This file contains all necessary Functions to control the LCD via I2C
 *
 * @author  Jainil Patel
 * @date    12/05/2024
 *
 ******************************************************************************
 */
#include "i2c.h"
#include "lcd.h"
#include "test.h"
#include "stm32f0xx.h"
#include "utilities.h"
#include <stdio.h>

void delayn(uint32_t us)
{
    // Calculate the number of NOPs for the specified delay in microseconds
    uint32_t cycles_per_us = SystemCoreClock / 1000000;
    uint32_t total_nops = cycles_per_us * us;

    // Perform the required NOPs
    for (volatile uint32_t i = 0; i < total_nops; i++) {
        __NOP();
    }
}

int lcd_write_cmd(uint8_t cmd)
{
	int flag = 1;
    uint8_t data_u = (cmd & BitMask);          // Upper 4 bits
    uint8_t data_l = ((cmd << 4) & BitMask);  // Lower 4 bits
    uint8_t data_t[4];
    data_t[0] = data_u | 0x0C;  // en=1, rs=0
    data_t[1] = data_u | 0x08;  // en=0, rs=0
    data_t[2] = data_l | 0x0C;  // en=1, rs=0
    data_t[3] = data_l | 0x08;  // en=0, rs=0
    i2c_start();
    i2c_write(SLAVE_ADDRESS_LCD);             // Address of the PCF8574
    for (int i = 0; i < 4; i++)
    {
        if(i2c_write(data_t[i]) == 0)
        {
        	flag = 0;
        }
    }
    i2c_stop();
    return flag;
}


int lcd_write_data(uint8_t data)
{
	int flag = 1;
    uint8_t data_u = (data & BitMask);        // Upper 4 bits
    uint8_t data_l = ((data << 4) & BitMask); // Lower 4 bits
    uint8_t data_t[4];
    data_t[0] = data_u | 0x0D;  // en=1, rs=1
    data_t[1] = data_u | 0x09;  // en=0, rs=1
    data_t[2] = data_l | 0x0D;  // en=1, rs=1
    data_t[3] = data_l | 0x09;  // en=0, rs=1
    i2c_start();
    i2c_write(SLAVE_ADDRESS_LCD);             // Address of the PCF8574
    for (int i = 0; i < 4; i++)
    {
        if(i2c_write(data_t[i]) == 0)
        {
        	flag = 0;
        }                // Send data
    }
    i2c_stop();
    return flag;
}


void lcd_init(void)
{
    // Initial delay for LCD power stabilization
	delayn(2000);

    // Start 8-bit initialization sequence
    lcd_write_cmd(UNLOCK_COMMAND);  // Function set (8-bit mode)
    delayn(205);
    lcd_write_cmd(UNLOCK_COMMAND);  // Function set (8-bit mode, repeat)
    delayn(5);
    lcd_write_cmd(UNLOCK_COMMAND);  // Function set (8-bit mode, repeat again)
    delayn(450);
    lcd_write_cmd(FOURBITMODE);  // Set to 4-bit mode
    delayn(450);

    // Function Set: 4-bit mode, 2-line display, 5x8 font
    lcd_write_cmd(SYSTEM_SET);
    delayn(5);
    // Display OFF: Turn off the display during initialization
    lcd_write_cmd(DISPLAY_OFF);
    delayn(5);
    // Clear display
    lcd_write_cmd(CLEAR_DISPLAY);
    delayn(133);
    // Entry Mode Set: Auto-increment address, no display shift
    lcd_write_cmd(ENTRY_MODE_SET);
    delayn(5);
    // Display ON: Turn on display, cursor OFF, blink OFF
    lcd_write_cmd(DISPLAY_ON);
    delayn(1);

}
void lcd_clear(void)
{
	lcd_busywait();
	lcd_write_cmd(CLEAR_DISPLAY);
}
int lcd_read(void)
{
	lcd_write_cmd(READ_COMMAND);
	i2c_start();
	i2c_write(SLAVE_ADDRESS_LCD);
	int i = i2c_read();
	i2c_stop();
	return i;
}
void lcd_gotoxy(uint8_t x, uint8_t y)
{
	// Check for Row
    switch (x)
    {
        case 0:
            y |= FIRST_ROW;
            break;
        case 1:
            y |= SECOND_ROW;
            break;
        case 2:
        	y |= THIRD_ROW;
        case 3:
        	y |= FOURTH_ROW;
    }
    lcd_busywait();
    // Write that Particular Address
    lcd_write_cmd (y);
}

void lcd_putch(char cc)
{
    lcd_write_data(cc);  // Send the character to the data register of the LCD
}

int lcd_busywait(void)
{
    uint8_t data;
    // Wait If LCD is Busy
    do
    {
    	// Read from LCD
        data = lcd_read();
    }
    while(data & BUSY_FLAG);
    return data;

}

uint8_t lcd_readaddr(void)
{
	// Wait and get the current address
    uint8_t data = lcd_busywait();
    // Mask out the busy flag, return only the address
    return data & 0x7F;
}
void lcd_putstr(char *ss)
{
    uint8_t addr;

    // Output the character until the string reaches the end
    while (*ss)
    {
    	lcd_busywait();
    	// Send the current character
        lcd_putch(*ss);

        // Read the current address (address of the cursor)
        addr = lcd_readaddr();

        // Handle wrap-around logic for the LCD
        if (addr == FIRST_OVERFLOW)
        {
            lcd_gotoxy(1, 0);  // Move to the second row
        }
        else if (addr == SECOND_OVERFLOW)
        {
            lcd_gotoxy(2, 0);  // Move to the third row
        }
        else if (addr == THIRD_OVERFLOW)
        {
            lcd_gotoxy(3, 0);  // Move to the fourth row
        }
        else if (addr == FOURTH_OVERFLOW)
        {
            lcd_gotoxy(0, 0);  // Move to the first row
        }

        ss++;  // Increment the string pointer
    }
}

void slide1(void)
{
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_putstr(" Gesture-Control");
    lcd_gotoxy(1, 0);
    lcd_putstr("       LCD      ");
    lcd_gotoxy(2, 0);
    lcd_putstr("       by       ");
    lcd_gotoxy(3, 0);
    lcd_putstr("  Jainil Patel  ");

}
void slide2(void)
{
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_putstr("   Function 1   ");
    lcd_gotoxy(1, 0);
    lcd_putstr("Swipe to Change ");
    lcd_gotoxy(2, 0);
    lcd_putstr("Hover to Select ");
    lcd_gotoxy(3, 0);
    lcd_putstr(" or Back");
}
void slide3(void)
{
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_putstr("   Function 2   ");
    lcd_gotoxy(1, 0);
    lcd_putstr("Swipe to Change ");
    lcd_gotoxy(2, 0);
    lcd_putstr("Hover to Select ");
    lcd_gotoxy(3, 0);
    lcd_putstr(" or Back");
}
void slide4(void)
{
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_putstr("   Function 3   ");
    lcd_gotoxy(1, 0);
    lcd_putstr("Swipe to Change ");
    lcd_gotoxy(2, 0);
    lcd_putstr("Hover to Select ");
    lcd_gotoxy(3, 0);
    lcd_putstr(" or Back");
}
void sfunction1(void)
{
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_putstr("   Function 1   ");
    lcd_gotoxy(1, 0);
    lcd_putstr("    Selected    ");
    lcd_gotoxy(2, 0);
    lcd_putstr("   Hover to go  ");
    lcd_gotoxy(3, 0);
    lcd_putstr("      Back      ");
}
void sfunction2(void)
{
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_putstr("   Function 2   ");
    lcd_gotoxy(1, 0);
    lcd_putstr("    Selected    ");
    lcd_gotoxy(2, 0);
    lcd_putstr("   Hover to go  ");
    lcd_gotoxy(3, 0);
    lcd_putstr("      Back      ");
}
void sfunction3(void)
{
    lcd_clear();
    lcd_gotoxy(0, 0);
    lcd_putstr("   Function 3   ");
    lcd_gotoxy(1, 0);
    lcd_putstr("    Selected    ");
    lcd_gotoxy(2, 0);
    lcd_putstr("   Hover to go  ");
    lcd_gotoxy(3, 0);
    lcd_putstr("      Back      ");
}
