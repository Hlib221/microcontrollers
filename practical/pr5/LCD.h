#ifndef LCD_H
#define LCD_H

#include <pic.h>

#define _XTAL_FREQ 4000000

#define RS RB0
#define RW RB1
#define E  RB2

#define LCD_PORT PORTD

void zapys(void);
void lcd_com(unsigned char command);
void lcd_data(unsigned char data);
void lcd_init(void);
void lcd_string(const char *str);

#endif
