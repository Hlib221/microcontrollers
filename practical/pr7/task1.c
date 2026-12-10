#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

// USART initialization
void uart_init(void)
{
    TRISC6 = 1;
    TRISC7 = 1;

    SPBRG = 25;

    TXSTA = 0x24;
    RCSTA = 0x90;

    TXIE = 0;
    RCIE = 0;
    GIE = 0;
}

// Transmit one character
void putch(char c)
{
    while (!TXIF)
    {
    }

    TXREG = c;
}

// Main program
void main(void)
{
    uart_init();

    while (1)
    {
        putch(0x48); // H
        putch(0x6C); // l
        putch(0x69); // i
        putch(0x62); // b

        putch(0x0D);
        putch(0x0A);

        __delay_ms(1000);
    }
}
