#include <pic.h>

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

void delay_timer(unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++)
    {
        T0IF = 0;
        TMR0 = 56;

        while (T0IF == 0)
        {
        }
    }
}

void main(void)
{
    TRISB = 0x00;
    PORTB = 0x00;

    INTCON = 0x00;
    OPTION_REG = 0x88;

    while (1)
    {
        RB0 = 1;
        delay_timer(100);

        RB0 = 0;
        delay_timer(1000);
    }
}
