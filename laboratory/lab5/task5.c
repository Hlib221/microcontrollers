#include <pic.h>

#define DAY 24

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

const unsigned char MAS[10] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66,
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

void delay_timer(void)
{
    T0IF = 0;
    TMR0 = 37;

    while (T0IF == 0);
}

void main(void)
{
    TRISA = 0x00;
    TRISB = 0x00;

    PORTA = 0x00;
    PORTB = 0x00;

    INTCON = 0x00;
    OPTION_REG = 0x04;

    while (1)
    {
        RA2 = 0;
        RA3 = 0;

        PORTB = MAS[DAY / 10];
        RA2 = 1;

        delay_timer();

        RA2 = 0;

        PORTB = MAS[DAY % 10];
        RA3 = 1;

        delay_timer();

        RA3 = 0;
    }
}
