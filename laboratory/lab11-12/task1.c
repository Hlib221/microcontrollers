#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF &
         BOREN_OFF & LVP_OFF & CPD_OFF &
         WRT_OFF & CP_OFF);

void uart_init(void)
{
    TRISC6 = 1;
    TRISC7 = 1;

    TXSTA = 0x24;
    RCSTA = 0x90;

    SPBRG = 25;

    TXIE = 0;
    RCIE = 0;
}

void uart_trans(unsigned char data)
{
    while (TXIF == 0)
    {
    }

    TXREG = data;
}

void main(void)
{
    uart_init();

    __delay_ms(100);

    uart_trans(0x48);
    uart_trans(0x6C);
    uart_trans(0x69);
    uart_trans(0x62);

    uart_trans(0x0D);
    uart_trans(0x0A);

    while (1)
    {
    }
}
