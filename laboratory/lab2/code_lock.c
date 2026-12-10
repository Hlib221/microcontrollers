#include <pic.h>

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

#define K1 RB2
#define K2 RB3
#define K3 RB4
#define K4 RB5
#define OK RB6
#define CLR RB7

#define GREEN_LED RA0
#define RED_LED RA1
#define RELAY RA2

#define PASSWORD 0x0D

unsigned char input_code = 0;

void main(void)
{
    PORTA = 0x00;
    PORTB = 0x00;

    TRISA = 0x18;
    TRISB = 0xFC;

    // Увімкнення підтягуючих резисторів PORTB
    OPTION_REG &= 0x7F;

    while (1)
    {
        if (CLR == 0)
        {
            input_code = 0;
            GREEN_LED = 0;
            RED_LED = 0;
            RELAY = 0;
            continue;
        }

        if (K1 == 0)
            input_code |= 0x01;

        if (K2 == 0)
            input_code |= 0x02;

        if (K3 == 0)
            input_code |= 0x04;

        if (K4 == 0)
            input_code |= 0x08;

        if (OK == 0)
        {
            if (input_code == PASSWORD)
            {
                GREEN_LED = 1;
                RED_LED = 0;
                RELAY = 1;
            }
            else
            {
                GREEN_LED = 0;
                RED_LED = 1;
                RELAY = 0;
            }
        }
    }
}
