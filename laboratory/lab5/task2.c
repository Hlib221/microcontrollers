#include <pic.h>

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

void delay_ms(unsigned int ms)
{
    unsigned int i;
    unsigned char j;

    for (i = 0; i < ms; i++)
    {
        for (j = 0; j < 4; j++)
        {
            T0IF = 0;
            TMR0 = 6;

            while (T0IF == 0);
        }
    }
}

void main(void)
{
    TRISB = 0x00;
    PORTB = 0x00;

    INTCON = 0x00;
    OPTION_REG = 0x08;

    while (1)
    {
        RB0 = 1;
        delay_ms(20);

        RB0 = 0;
        delay_ms(200);
    }
}
