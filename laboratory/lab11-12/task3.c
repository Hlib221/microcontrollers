#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF &
         BOREN_OFF & LVP_OFF & CPD_OFF &
         WRT_OFF & CP_OFF);

void uart_init(void)
{
    TRISC6 = 1;
    TRISC7 = 1;

    SPBRG = 25;

    TXSTA = 0x24;
    RCSTA = 0x90;

    TXIE = 0;
    RCIE = 0;
}

void uart_trans(unsigned char data)
{
    while (!TXIF);

    TXREG = data;
}

unsigned char uart_receive(void)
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

void main(void)
{
    unsigned char symbol;

    uart_init();

    while (1)
    {
        symbol = uart_receive();

        uart_trans(symbol);
    }
}
