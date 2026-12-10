#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

const unsigned char keys[4][3] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9},
    {10, 0, 11}
};

unsigned char col;
unsigned char row;

unsigned char scan_keyboard(void)
{
    for (col = 0; col < 3; col++)
    {
        PORTB = 1 << col;

        __delay_ms(1);

        for (row = 0; row < 4; row++)
        {
            if (PORTB & (1 << (row + 4)))
            {
                __delay_ms(20);

                if (PORTB & (1 << (row + 4)))
                {
                    while (PORTB & (1 << (row + 4)));

                    return keys[row][col];
                }
            }
        }
    }

    return 0xFF;
}

void main(void)
{
    unsigned char key;

    PORTA = 0x00;
    PORTB = 0x00;

    TRISA = 0x00;
    TRISB = 0xF0;

    while (1)
    {
        key = scan_keyboard();

        if (key != 0xFF)
        {
            PORTA = key & 0x0F;
        }

        __delay_ms(10);
    }
}
