#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

const unsigned char keys[4][3] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9},
    {10, 0, 11}
};

const unsigned char password[4] = {1, 2, 3, 4};

unsigned char entered[4];
unsigned char index = 0;

unsigned char scan_keyboard(void)
{
    unsigned char col, row;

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
    unsigned char i;
    unsigned char correct;

    PORTA = 0x00;
    PORTB = 0x00;

    TRISA = 0x00;
    TRISB = 0xF0;

    while (1)
    {
        key = scan_keyboard();

        if (key == 10)
        {
            index = 0;
            PORTA = 0x00;
        }
        else if (key <= 9 && index < 4)
        {
            entered[index] = key;
            index++;

            PORTA = key;
        }
        else if (key == 11)
        {
            correct = (index == 4);

            for (i = 0; i < 4; i++)
            {
                if (entered[i] != password[i])
                    correct = 0;
            }

            if (correct)
                PORTA = 0x0A;
            else
                PORTA = 0x0E;

            index = 0;
        }
    }
}
