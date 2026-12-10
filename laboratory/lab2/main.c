#include <pic.h>

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

#define K1 RA0
#define K2 RA1

void main(void)
{
    unsigned char output = 0;

    PORTA = 0x00;
    PORTB = 0x00;

    TRISA = 0x1F;
    TRISB = 0x00;

    while (1)
    {
        if (K1 == 1)
        {
            if (K2 == 1)
                output = 0xFF;
            else
                output = 129;
        }
        else
        {
            if (K2 == 0)
                output |= 0x02;
            else
                output = 0x3C;
        }

        PORTB = output;
    }
}
