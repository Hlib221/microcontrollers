#include <pic.h>

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

void main(void)
{
    unsigned char i;

    TRISB = 0x00;
    PORTB = 0x00;

    INTCON = 0x00;
    OPTION_REG = 0x07;

    while (1)
    {
        for (i = 0; i < 10; i++)
        {
            T0IF = 0;
            TMR0 = 61;

            while (T0IF == 0);
        }

        RB0 = !RB0;
    }
}
