#include <pic.h>

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

volatile unsigned char TMP;

void main(void)
{
    PORTB = 0x00;
    TRISB = 0x00;

    while (1)
    {
        RB4 = 1;

        TMP = 6;

        while (TMP > 0)
        {
            TMP--;
        }

        RB4 = 0;

        TMP = 60;

        while (TMP > 0)
        {
            TMP--;
        }
    }
}
