#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF &
         BOREN_OFF & LVP_OFF & CPD_OFF &
         WRT_OFF & CP_OFF);

void adc_init(void)
{
    TRISA = 0x01;
    TRISB = 0x00;
    TRISC = 0x00;

    PORTB = 0x00;
    PORTC = 0x00;

    ADCON1 = 0x8E;
    ADCON0 = 0x40;

    GIE = 0;
    ADIE = 0;
    ADIF = 0;
}

void adc_convert(void)
{
    ADON = 1;

    __delay_us(40);

    GO_DONE = 1;

    while (GO_DONE)
    {
    }

    ADIF = 0;
    ADON = 0;
}

void main(void)
{
    adc_init();

    while (1)
    {
        adc_convert();

        PORTB = ADRESH;
        PORTC = ADRESL;

        __delay_us(40);
    }
}
