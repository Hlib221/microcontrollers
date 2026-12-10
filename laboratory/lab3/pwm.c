#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

#define K1 RA1
#define K2 RA0

unsigned char duty = 50;
unsigned char i;
unsigned char counter = 0;

void main(void)
{
    PORTA = 0x00;
    PORTB = 0x00;

    TRISA = 0x1F;
    TRISB = 0x00;

    while (1)
    {
        counter++;

        if (counter >= 50)
        {
            counter = 0;

            if (K1 == 0 && duty < 99)
                duty++;
            else if (K2 == 0 && duty > 1)
                duty--;
        }

        RB0 = 1;

        for (i = 0; i < duty; i++)
        {
            __delay_us(10);
        }

        RB0 = 0;

        for (i = duty; i < 100; i++)
        {
            __delay_us(10);
        }
    }
}
