#ifndef TEST_H
#define TEST_H

#define ZX_ADDR 0x20

void test_i2c_write(void);
void test_i2c_read(void);
void test_zx_read(void);
void test_all(void);
void test_lcd_write_cmd(void);
void test_lcd_readaddr(void);
void test_lcd_write_data(void);
#endif
