#include <stdint.h>
#pragma once
void lcd_init(void);
void lcd_set_cursor(uint8_t col, uint8_t row);
void lcd_print(const char *str);
void lcd_clear(void);
void lcd_clear_row(uint8_t row);
void i2c_scan(void);
