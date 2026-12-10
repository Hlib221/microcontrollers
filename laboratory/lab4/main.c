#include <pic.h>

#define _XTAL_FREQ 4000000
#define DAY 24

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

const unsigned char MAS[10] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66,
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

void main(void)
{
    PORTA = 0x00;
    PORTB = 0x00;

    TRISA = 0x00;
    TRISB = 0x00;

    while (1)
    {
        RA2 = 0;
        RA3 = 0;

        PORTB = MAS[DAY / 10];
        RA2 = 1;

        __delay_ms(7);

        RA2 = 0;

        PORTB = MAS[DAY % 10];
        RA3 = 1;

        __delay_ms(7);

        RA3 = 0;
    }
}
