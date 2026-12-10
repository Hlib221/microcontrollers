#include <pic.h>

#define _XTAL_FREQ 4000000
#define DAY 24

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

const unsigned char MAS[10] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66,
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

unsigned char digit = 0;
unsigned char porta_state = 0;

void interrupt ISR(void)
{
    if (T0IE && T0IF)
    {
        // Reload Timer0
        TMR0 = 131;

        // Disable both digits
        porta_state &= 0xF3;
        PORTA = porta_state;

        if (digit == 0)
        {
            PORTB = MAS[DAY / 10];
            porta_state |= 0x04;
            digit = 1;
        }
        else
        {
            PORTB = MAS[DAY % 10];
            porta_state |= 0x08;
            digit = 0;
        }

        PORTA = porta_state;
        T0IF = 0;
    }
}

void main(void)
{
    TRISA = 0x00;
    TRISB = 0x00;

    PORTA = 0x00;
    PORTB = 0x00;

    INTCON = 0x00;

    // Prescaler 1:64
    OPTION_REG = 0x05;

    TMR0 = 131;

    T0IF = 0;
    T0IE = 1;
    GIE = 1;

    while (1)
    {
        __delay_ms(250);
        __delay_ms(250);

        GIE = 0;
        porta_state ^= 0x02;
        PORTA = porta_state;
        GIE = 1;
    }
}
