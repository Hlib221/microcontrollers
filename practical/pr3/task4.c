#include <pic.h>

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

void delay_500ms(void)
{
    unsigned char i;

    for (i = 0; i < 10; i++)
    {
        T0IF = 0;

        TMR0 = 61;

        while (T0IF == 0)
        {
        }
    }

    T0IF = 0;
}

void main(void)
{
    TRISB = 0x00;
    PORTB = 0x00;

    INTCON = 0x00;

    OPTION_REG = 0x87;

    while (1)
    {
        delay_500ms();

        RB0 = !RB0;
    }
}
