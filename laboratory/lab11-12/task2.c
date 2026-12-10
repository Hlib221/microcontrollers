#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF &
         BOREN_OFF & LVP_OFF & CPD_OFF &
         WRT_OFF & CP_OFF);

volatile unsigned char received_data;

void uart_init(void)
{
    TRISC6 = 1;
    TRISC7 = 1;

    TRISB = 0x00;
    PORTB = 0x00;

    SPBRG = 25;

    TXSTA = 0x24;
    RCSTA = 0x90;

    TXIE = 0;
    RCIE = 0;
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
    uart_init();

    while (1)
    {
        received_data = uart_receive();

        PORTB = received_data;
    }
}
