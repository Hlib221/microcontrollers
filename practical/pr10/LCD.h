#ifndef LCD_H
#define LCD_H

#include <pic.h>

#define _XTAL_FREQ 4000000

// LCD pins
#define LCD_RST RC2
#define LCD_CLK RC3
#define LCD_DATA RC5
#define LCD_CS RC6

// LCD dimensions
#define LCD_WIDTH 132
#define LCD_HEIGHT 132

// LCD commands
#define SWRESET  0x01
#define BSTRON   0x03
#define SLEEPOUT 0x11
#define NORON    0x13
#define INVON    0x21
#define SETCON   0x25
#define DISPOFF  0x28
#define DISPON   0x29
#define CASET    0x2A
#define PASET    0x2B
#define RAMWR    0x2C
#define MADCTL   0x36
#define COLMOD   0x3A

// RGB444 colors
#define BLACK   0x000
#define WHITE   0xFFF
#define RED     0xF00
#define GREEN   0x0F0
#define BLUE    0x00F
#define YELLOW  0xFF0
#define CYAN    0x0FF
#define MAGENTA 0xF0F

// SPI functions
void Init_MK(void);
void lcd_trans(unsigned char data);
void lcd_trans_com(unsigned char command);
void lcd_trans_data(unsigned char data);

// LCD initialization
void lcd_init(void);

// Graphic functions
void lcd_cursor(unsigned char x, unsigned char y);

void BOX_DRW(unsigned char x1, unsigned char y1,
             unsigned char x2, unsigned char y2,
             unsigned int color);

void lcd_pixel(int x, int y, unsigned int color);

void lcd_line(int x1, int y1, int x2, int y2,
              unsigned int color);

void lcd_circle(int x0, int y0, int radius,
                unsigned int color);

// Text functions
void lcd_char(unsigned char x, unsigned char y,
              char symbol, unsigned int color,
              unsigned int background);

void lcd_string(unsigned char x, unsigned char y,
                const char *str, unsigned int color,
                unsigned int background);

#endif
