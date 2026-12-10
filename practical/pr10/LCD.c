#include "LCD.h"
#include "font.h"

// Microcontroller and SPI initialization
void Init_MK(void)
{
    ADCON1 = 0x06;

    PORTC = 0x00;
    TRISC = 0x93;

    LCD_CS = 1;
    LCD_RST = 1;

    GIE = 0;
    SSPIE = 0;

    SSPSTAT = 0x40;
    SSPCON = 0x20;
    SSPIF = 0;
}

// Transmit 8 bits using SPI
void lcd_trans(unsigned char data)
{
    SSPIF = 0;
    SSPBUF = data;

    while (!SSPIF)
    {
    }

    data = SSPBUF;
    SSPIF = 0;
}

// Transmit 9-bit command
void lcd_trans_com(unsigned char command)
{
    LCD_CS = 0;

    lcd_trans(command >> 1);
    lcd_trans(command << 7);

    LCD_CS = 1;
}

// Transmit 9-bit data
void lcd_trans_data(unsigned char data)
{
    LCD_CS = 0;

    lcd_trans(0x80 | (data >> 1));
    lcd_trans(data << 7);

    LCD_CS = 1;
}

// LCD initialization
void lcd_init(void)
{
    LCD_RST = 0;
    __delay_ms(1);

    LCD_RST = 1;
    __delay_ms(10);

    lcd_trans_com(SWRESET);

    lcd_trans_com(SLEEPOUT);
    lcd_trans_com(BSTRON);

    __delay_ms(10);

    lcd_trans_com(DISPON);
    lcd_trans_com(NORON);

    lcd_trans_com(PASET);
    lcd_trans_data(0x00);
    lcd_trans_data(0x83);

    lcd_trans_com(CASET);
    lcd_trans_data(0x00);
    lcd_trans_data(0x83);

    __delay_ms(5);

    lcd_trans_com(RAMWR);

    __delay_ms(50);

    lcd_trans_com(INVON);

    lcd_trans_com(COLMOD);
    lcd_trans_data(0x03);

    __delay_ms(5);

    lcd_trans_com(MADCTL);
    lcd_trans_data(0x20);

    lcd_trans_com(SETCON);
    lcd_trans_data(0x3A);
}

// Set drawing area
static void lcd_window(unsigned char x1,
                       unsigned char y1,
                       unsigned char x2,
                       unsigned char y2)
{
    lcd_trans_com(CASET);
    lcd_trans_data(x1);
    lcd_trans_data(x2);

    lcd_trans_com(PASET);
    lcd_trans_data(y1);
    lcd_trans_data(y2);
}

// Set cursor position
void lcd_cursor(unsigned char x, unsigned char y)
{
    lcd_window(x, y, x, y);
}

// Fill rectangular area
void BOX_DRW(unsigned char x1, unsigned char y1,
             unsigned char x2, unsigned char y2,
             unsigned int color)
{
    unsigned int pixels;
    unsigned char hb, mb, lb;

    if (x1 >= LCD_WIDTH || y1 >= LCD_HEIGHT)
        return;

    if (x2 >= LCD_WIDTH)
        x2 = LCD_WIDTH - 1;

    if (y2 >= LCD_HEIGHT)
        y2 = LCD_HEIGHT - 1;

    if (x1 > x2 || y1 > y2)
        return;

    color &= 0x0FFF;

    hb = color >> 4;
    mb = ((color & 0x0F) << 4) |
         ((color >> 8) & 0x0F);
    lb = color & 0xFF;

    pixels = (unsigned int)(x2 - x1 + 1) *
             (unsigned int)(y2 - y1 + 1);

    lcd_window(x1, y1, x2, y2);
    lcd_trans_com(RAMWR);

    while (pixels >= 2)
    {
        lcd_trans_data(hb);
        lcd_trans_data(mb);
        lcd_trans_data(lb);

        pixels -= 2;
    }

    if (pixels == 1)
    {
        lcd_trans_data(hb);
        lcd_trans_data(mb);
    }
}

// Draw one pixel
void lcd_pixel(int x, int y, unsigned int color)
{
    if (x < 0 || x >= LCD_WIDTH ||
        y < 0 || y >= LCD_HEIGHT)
        return;

    color &= 0x0FFF;

    lcd_cursor(x, y);
    lcd_trans_com(RAMWR);

    lcd_trans_data(color >> 4);
    lcd_trans_data((color & 0x0F) << 4);
}

// Draw line using Bresenham algorithm
void lcd_line(int x1, int y1, int x2, int y2,
              unsigned int color)
{
    int dx, dy, sx, sy, err, e2;

    dx = (x2 > x1) ? x2 - x1 : x1 - x2;
    dy = (y2 > y1) ? y1 - y2 : y2 - y1;

    sx = (x1 < x2) ? 1 : -1;
    sy = (y1 < y2) ? 1 : -1;

    err = dx + dy;

    while (1)
    {
        lcd_pixel(x1, y1, color);

        if (x1 == x2 && y1 == y2)
            break;

        e2 = 2 * err;

        if (e2 >= dy)
        {
            err += dy;
            x1 += sx;
        }

        if (e2 <= dx)
        {
            err += dx;
            y1 += sy;
        }
    }
}

// Draw circle
void lcd_circle(int x0, int y0, int radius,
                unsigned int color)
{
    int x, y, d;

    if (radius < 0)
        return;

    x = 0;
    y = radius;
    d = 3 - 2 * radius;

    while (x <= y)
    {
        lcd_pixel(x0 + x, y0 + y, color);
        lcd_pixel(x0 - x, y0 + y, color);
        lcd_pixel(x0 + x, y0 - y, color);
        lcd_pixel(x0 - x, y0 - y, color);

        lcd_pixel(x0 + y, y0 + x, color);
        lcd_pixel(x0 - y, y0 + x, color);
        lcd_pixel(x0 + y, y0 - x, color);
        lcd_pixel(x0 - y, y0 - x, color);

        if (d < 0)
        {
            d += 4 * x + 6;
        }
        else
        {
            d += 4 * (x - y) + 10;
            y--;
        }

        x++;
    }
}

// Display one character
void lcd_char(unsigned char x, unsigned char y,
              char symbol, unsigned int color,
              unsigned int background)
{
    unsigned char index = 0;
    unsigned char i, row, col;

    for (i = 0; font_symbols[i] != '\0'; i++)
    {
        if (font_symbols[i] == symbol)
        {
            index = i;
            break;
        }
    }

    for (row = 0; row < 8; row++)
    {
        for (col = 0; col < 8; col++)
        {
            if (font8x8[index][row] & (0x80 >> col))
            {
                lcd_pixel(x + col, y + row, color);
            }
            else
            {
                lcd_pixel(x + col, y + row, background);
            }
        }
    }
}

// Display text string
void lcd_string(unsigned char x, unsigned char y,
                const char *str, unsigned int color,
                unsigned int background)
{
    while (*str != '\0')
    {
        if (x > LCD_WIDTH - 8)
        {
            x = 0;
            y += 8;
        }

        if (y > LCD_HEIGHT - 8)
            break;

        lcd_char(x, y, *str, color, background);

        x += 8;
        str++;
    }
}
