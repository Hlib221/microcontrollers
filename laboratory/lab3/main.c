#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

void main(void)
{
    PORTB = 0x00;
    TRISB = 0x00;

    while (1)
    {
        RB4 = 1;
        __delay_us(20);

        RB4 = 0;
        __delay_us(180);
    }
}
