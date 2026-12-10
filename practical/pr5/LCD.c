#include "LCD.h"

// Write pulse
void zapys(void)
{
    E = 1;
    __delay_us(1);
    E = 0;
    __delay_us(1);
}

// Send command
void lcd_com(unsigned char command)
{
    RS = 0;
    RW = 0;

    LCD_PORT = command;

    zapys();

    __delay_ms(2);
}

// Send character
void lcd_data(unsigned char data)
{
    RS = 1;
    RW = 0;

    LCD_PORT = data;

    zapys();

    __delay_ms(1);
}

// LCD initialization
void lcd_init(void)
{
    RS = 0;
    RW = 0;
    E = 0;

    __delay_ms(40);

    lcd_com(0x30);
    __delay_ms(5);

    lcd_com(0x30);
    lcd_com(0x30);

    lcd_com(0x38);
    lcd_com(0x0F);
    lcd_com(0x01);
    lcd_com(0x06);
}

// Display text
void lcd_string(const char *str)
{
    while (*str != '\0')
    {
        lcd_data(*str);
        str++;
    }
}
