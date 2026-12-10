#include <pic.h>
#include "LCD.h"

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

void main(void)
{
    // Port initialization
    TRISB = 0x00;
    TRISD = 0x00;

    PORTB = 0x00;
    PORTD = 0x00;

    // LCD initialization
    lcd_init();

    // First line
    lcd_com(0x80);
    lcd_string("Hlib");

    // Second line
    lcd_com(0xC0);
    lcd_string("Markhodei");

    while (1)
    {
    }
}
