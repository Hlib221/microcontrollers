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

// Transmit character
void putch(char c)
{
    while (!TXIF)
    {
    }

    TXREG = c;
}

// Receive character
unsigned char getch(void)
{
    unsigned char data;

    while (1)
    {
        if (OERR)
        {
            CREN = 0;
            CREN = 1;
        }

        if (RCIF)
        {
            if (FERR)
            {
                data = RCREG;
            }
            else
            {
                return RCREG;
            }
        }
    }
}

// Main program
void main(void)
{
    unsigned char received;

    uart_init();

    while (1)
    {
        received = getch();

        putch(received);
    }
}
