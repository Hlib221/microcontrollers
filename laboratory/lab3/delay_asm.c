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

        #asm
            movlw 6
            movwf _TMP
        pause1:
            decfsz _TMP,f
            goto pause1
        #endasm

        RB4 = 0;

        #asm
            movlw 58
            movwf _TMP
        pause2:
            decfsz _TMP,f
            goto pause2
        #endasm
    }
}
