#include <pic.h>

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

void main(void)
{
    TRISB = 0x00;
    PORTB = 0x00;

    INTCON = 0x00;
    OPTION_REG = 0x88;

    while (1)
    {
        T0IF = 0;

        TMR0 = 56;

        while (T0IF == 0)
        {
        }

        RB0 = !RB0;

        T0IF = 0;
    }
}
