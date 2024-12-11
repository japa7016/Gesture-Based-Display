#ifndef LCD_H
#define LCD_H
#include <stdint.h>

#define SLAVE_ADDRESS_LCD 0x4E
#define BitMask 0xF0
#define LCD_MAX_ROWS 4
#define LCD_MAX_COLS 20
#define BUSY_FLAG 0x80
#define UNLOCK_COMMAND 0x30
#define FOURBITMODE 0x20
#define SYSTEM_SET 0x28
#define DISPLAY_OFF 0x08
#define DISPLAY_ON 0x0c
#define CLEAR_DISPLAY 0x01
#define ENTRY_MODE_SET 0x06
#define READ_COMMAND 0x02
#define FIRST_ROW 0x80
#define SECOND_ROW 0xC0
#define THIRD_ROW 0x94
#define FOURTH_ROW 0xD4
#define FIRST_OVERFLOW 0x10
#define SECOND_OVERFLOW 0x50
#define THIRD_OVERFLOW 0x20
#define FOURTH_OVERFLOW 0x60
#define LCD_ADDR 0x4E

/**
 * @brief      Sends a command to the LCD.
 *
 * @param[in]  cmd  The command byte to be sent.
 */
int lcd_write_cmd(uint8_t cmd);

/**
 * @brief      Initializes the LCD for operation.
 *             Sets the mode, clears the display, and prepares it for data input.
 * @param[out]  returns 0 if command wrote successfully.
 */
void lcd_init(void);
/**
 * @brief      clears the LCD Screen.
 *
 */
void lcd_clear(void);
/**
 * @brief      Writes a single data byte to the LCD.
 *
 * @param[in]  data  The data byte to be written to the LCD.
 */
int lcd_write_data(uint8_t data);

/**
 * @brief      Moves the cursor to the specified position on the LCD.
 *
 * @param[in]  x  The column (0-based index).
 * @param[in]  y  The row (0-based index).
 */
void lcd_gotoxy(uint8_t x, uint8_t y);

/**
 * @brief      Writes a single character to the current cursor position on the LCD.
 *
 * @param[in]  cc  The character to write.
 */
void lcd_putch(char cc);

/**
 * @brief      Writes a string to the LCD starting at the current cursor position.
 *
 * @param[in]  str  Pointer to the null-terminated string to write.
 */
void lcd_putstring(const char *str);

/**
 * @brief      Reads a byte of data from the LCD.
 *
 * @return     The data byte read from the LCD.
 */
int lcd_read(void);

/**
 * @brief      Waits until the LCD is no longer busy.
 *
 * @return     The status of the LCD after waiting (e.g., address or flags).
 */
int lcd_busywait(void);

/**
 * @brief      Reads the current DDRAM or CGRAM address of the LCD.
 *
 * @return     The current address stored in the LCD.
 */
uint8_t lcd_readaddr(void);

/**
 * @brief      Provides a delay in microseconds.
 *
 * @param[in]  us  The number of microseconds to delay.
 */
void delayn(uint32_t us);


/**
 * @brief      The below Functions contains the UI for different Slides and Execute function
 *
 */
void slide1(void);
void slide2(void);
void slide3(void);
void slide4(void);
void sfunction1(void);
void sfunction2(void);
void sfunction3(void);
#endif
