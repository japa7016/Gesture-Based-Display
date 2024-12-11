/**
 ******************************************************************************
 * @file    i2c.c
 * @brief   This file contains all I2C Functions implemented via I2C
 *
 * @author  Jainil Patel
 * @date    11/30/2024
 *
 ******************************************************************************
 */
#include <stm32f0xx.h>
#include "utilities.h"
#include "i2c.h"
#include <stdio.h>
#define GPIO_PULL_UP 1

#define SCL_HIGH (GPIOB->BSRR |= (1 << I2C_SCL_PIN))
#define SCL_LOW  (GPIOB->BSRR |= (1 << (I2C_SCL_PIN + 16)))
#define SDA_HIGH (GPIOB->BSRR |= (1 << I2C_SDA_PIN))
#define SDA_LOW  (GPIOB->BSRR |= (1 << (I2C_SDA_PIN + 16)))

#define SDA_READ ((GPIOB->IDR & (1 << I2C_SDA_PIN)) ? 1 : 0)


void delay(void)
{
    for (volatile int i = 0; i < 100; i++) { __NOP(); }
}
void i2c_init(void)
{
		// Enable Clock For GPIOB
	    MODIFY_FIELD(RCC->AHBENR, RCC_AHBENR_GPIOBEN, 1);
	    // SET PB8 and PB9 as Output
	    MODIFY_FIELD(GPIOB->MODER, GPIO_MODER_MODER8, ESF_GPIO_MODER_OUTPUT);
	    MODIFY_FIELD(GPIOB->MODER, GPIO_MODER_MODER9, ESF_GPIO_MODER_OUTPUT);

	    // Conifure SCL and SDA as Open Drain
	    GPIOB->OTYPER |= (1 << 8);
	    GPIOB->OTYPER |= (1 << 9);
}



void i2c_start(void)
{
	// Pull Both High to avoid conflicts
    SDA_HIGH;
    SCL_HIGH;
    delay();
    SDA_LOW;
    delay();
    SCL_LOW;
}


void i2c_stop(void)
{
    SDA_LOW;
    SCL_HIGH;
    delay();
    SDA_HIGH;
    delay();
}


int i2c_write(uint8_t data)
{
	int flag = 0;
	// Looping through the data and setting GPIO high and Low according to the most significant bit
    for (int i = 0; i < 8; i++)
    {
        if (data & 0x80)
        {
            SDA_HIGH;
        }
        else
        {
            SDA_LOW;
        }
        // Generating the clock
        SCL_HIGH;
        delay();
        SCL_LOW;
        delay();
        data <<= 1;
    }

    //Releasing the SDA and SCL line
    SDA_HIGH;
    SCL_HIGH;
    delay();
    if (SDA_READ)
    {
        flag = 1;
    }
    SCL_LOW;
    return flag;
}


uint8_t i2c_read(void)
{
    uint8_t data = 0;

    SDA_HIGH;
    // looping for 8 times to acquire 8 bits
    for (int i = 0; i < 8; i++)
    {
        SCL_HIGH;
        delay();
        data = (data << 1) | (SDA_READ ? 1 : 0);
        SCL_LOW;
        delay();
    }

    return data;
}


void i2c_ack(void)
{
    SDA_LOW;
    SCL_HIGH;
    delay();
    SCL_LOW;
}


void i2c_nack(void)
{
    SDA_HIGH;
    SCL_HIGH;
    delay();
    SCL_LOW;
}

