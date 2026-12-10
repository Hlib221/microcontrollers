#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF &
         BOREN_OFF & LVP_OFF & CPD_OFF &
         WRT_OFF & CP_OFF);

#define RS RB0
#define RW RB1
#define E  RB2

const char keys[4][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'},
    {'*', '0', '#'}
};

void lcd_pulse(void)
{
    E = 1;
    __delay_us(1);
    E = 0;
}

void lcd_com(unsigned char data)
{
    RS = 0;
    RW = 0;
    PORTD = data;

    lcd_pulse();
    __delay_ms(2);
}

void lcd_data(unsigned char data)
{
    RS = 1;
    RW = 0;
    PORTD = data;

    lcd_pulse();
    __delay_ms(1);
}

void lcd_init(void)
{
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

void lcd_print(const char *text)
{
    while (*text)
    {
        lcd_data(*text);
        text++;
    }
}

char scan_keyboard(void)
{
    unsigned char col;
    unsigned char row;
    unsigned char mask;

    for (col = 0; col < 3; col++)
    {
        PORTC = 1 << (2 - col);

        __delay_ms(1);

        for (row = 0; row < 4; row++)
        {
            mask = 1 << (row + 4);

            if (PORTC & mask)
            {
                __delay_ms(20);

                if (PORTC & mask)
                {
                    do
                    {
                        while (PORTC & mask);
                        __delay_ms(20);
                    }
                    while (PORTC & mask);

                    PORTC = 0x00;

                    return keys[row][col];
                }
            }
        }
    }

    PORTC = 0x00;

    return 0;
}

void main(void)
{
    char key;
    unsigned char position = 0;

    PORTB = 0x00;
    PORTC = 0x00;
    PORTD = 0x00;

    TRISB = 0x00;
    TRISC = 0xF0;
    TRISD = 0x00;

    lcd_init();

    lcd_com(0x80);
    lcd_print("Enter symbols:");

    lcd_com(0xC0);

    while (1)
    {
        key = scan_keyboard();

        if (key != 0)
        {
            if (position >= 16)
            {
                lcd_com(0xC0);
                lcd_print("                ");
                lcd_com(0xC0);
                position = 0;
            }

            lcd_data(key);
            position++;
        }

        __delay_ms(10);
    }
}
