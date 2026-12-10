#include <pic.h>

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

void main(void)
{
    unsigned char output = 0;
    unsigned char buttons;

    // Port initialization

    TRISA = 0x1F;
    TRISB = 0x00;

    PORTB = 0x00;

    // Main program

    while (1)
    {
        buttons = PORTA & 0x05;

        // K1 and K2 are not pressed

        if (buttons == 0x05)
        {
            output = 0xFF;
        }

        // Only K2 is pressed

        else if (buttons == 0x01)
        {
            output = 129;
        }

        // Only K1 is pressed

        else if (buttons == 0x04)
        {
            output = 0x3C;
        }

        // Both buttons are pressed

        else
        {
            output = output | 0x02;
        }

        PORTB = output;
    }
}
