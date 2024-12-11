#ifndef I2C_H
#define I2C_H


#include <stdint.h>
#define I2C_SCL_PIN 8
#define I2C_SDA_PIN 9
/**
 * @brief      Introduces a fixed delay, typically used for timing control.
 *             The duration of the delay is determined by its implementation.
 */
void delay(void);

/**
 * @brief      Initializes the I2C peripheral for communication.
 *             Configures the necessary pins and I2C settings.
 */
void i2c_init(void);

/**
 * @brief      Sends a start condition on the I2C bus.
 *             This marks the beginning of an I2C transaction.
 */
void i2c_start(void);

/**
 * @brief      Sends a stop condition on the I2C bus.
 *             This marks the end of an I2C transaction.
 */
void i2c_stop(void);

/**
 * @brief      Sends a data byte over the I2C bus.
 *
 * @param[in]  data  The data byte to send.
 */
int i2c_write(uint8_t data);

/**
 * @brief      Reads a data byte from the I2C bus.
 *
 * @return     The data byte received from the I2C bus.
 */
uint8_t i2c_read(void);

/**
 * @brief      Sends an acknowledgment (ACK) on the I2C bus.
 *             Used to confirm successful reception of a byte.
 */
void i2c_ack(void);

/**
 * @brief      Sends a no-acknowledgment (NACK) on the I2C bus.
 *             Used to signal the end of data reception.
 */
void i2c_nack(void);

#endif
