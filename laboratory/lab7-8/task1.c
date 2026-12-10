#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF &
         BOREN_OFF & LVP_OFF & CPD_OFF &
         WRT_OFF & CP_OFF);

#define RS RB0
#define RW RB1
#define E  RB2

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

    lcd_com(0x38);
    lcd_com(0x0F);
    lcd_com(0x01);
    lcd_com(0x06);
}

void main(void)
{
    unsigned char i;

    char name[] = "Hlib";
    char surname[] = "Markhodei";

    TRISB = 0x00;
    TRISD = 0x00;

    PORTB = 0x00;
    PORTD = 0x00;

    lcd_init();

    lcd_com(0x80);

    for (i = 0; name[i] != '\0'; i++)
    {
        lcd_data(name[i]);
    }

    lcd_com(0xC0);

    for (i = 0; surname[i] != '\0'; i++)
    {
        lcd_data(surname[i]);
    }

    while (1)
    {
    }
}
