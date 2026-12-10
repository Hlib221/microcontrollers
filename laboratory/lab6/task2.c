#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

const unsigned char MAS[10] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66,
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

volatile unsigned char des = 0;
volatile unsigned char odn = 0;

unsigned char digit = 0;
unsigned char count = 0;

void interrupt ISR(void)
{
    if (T0IE && T0IF)
    {
        TMR0 = 131;

        RA2 = 0;
        RA3 = 0;

        if (digit == 0)
        {
            PORTB = MAS[des];
            RA2 = 1;
            digit = 1;
        }
        else
        {
            PORTB = MAS[odn];
            RA3 = 1;
            digit = 0;
        }

        T0IF = 0;
    }
}

void main(void)
{
    // RA0 - button input
    TRISA = 0x01;
    TRISB = 0x00;

    PORTA = 0x00;
    PORTB = 0x00;

    INTCON = 0x00;
    OPTION_REG = 0x05;

    TMR0 = 131;

    T0IF = 0;
    T0IE = 1;
    GIE = 1;

    while (1)
    {
        if (RA0 == 0)
        {
            __delay_ms(20);

            if (RA0 == 0)
            {
                while (RA0 == 0);

                __delay_ms(20);

                if (RA0 == 1)
                {
                    count++;

                    if (count > 99)
                    {
                        count = 0;
                    }

                    GIE = 0;
                    des = count / 10;
                    odn = count % 10;
                    GIE = 1;
                }
            }
        }
    }
}
