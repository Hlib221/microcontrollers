#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

const unsigned char digits[10] =
{
    0x3F, 0x06, 0x5B, 0x4F, 0x66,
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

volatile unsigned char position = 0;
volatile unsigned char port_a = 0;

void interrupt ISR(void)
{
    if (T0IE && T0IF)
    {
        TMR0 = 178;

        // Disable both digits
        port_a &= 0xF3;
        PORTA = port_a;

        if (position == 0)
        {
            PORTB = digits[4];
            port_a |= 0x04;
            position = 1;
        }
        else
        {
            PORTB = digits[2];
            port_a |= 0x08;
            position = 0;
        }

        PORTA = port_a;

        T0IF = 0;
    }
}

void main(void)
{
    INTCON = 0x00;

    TRISA = 0x00;
    TRISB = 0x00;

    PORTA = 0x00;
    PORTB = 0x00;

    OPTION_REG = 0x85;
    TMR0 = 178;

    T0IF = 0;
    T0IE = 1;
    GIE = 1;

    while (1)
    {
        __delay_ms(500);

        GIE = 0;

        port_a ^= 0x02;
        PORTA = port_a;

        GIE = 1;
    }
}
