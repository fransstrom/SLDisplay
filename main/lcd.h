#ifndef LCD_H
#define LCD_H
#include <stdint.h>
#pragma once
void lcd_init(void);
void lcd_set_cursor(uint8_t col, uint8_t row);
void lcd_print(const char *str);

void i2c_scan(void);
#endif // !LCD_H
