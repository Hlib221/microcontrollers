#include <pic.h>
#include <stdio.h>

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

void putch(unsigned char byte)
{
    while (!TXIF);

    TXREG = byte;
}

void adc_init(void)
{
    TRISA = 0x01;

    ADCON1 = 0x8E;
    ADCON0 = 0x41;

    ADIE = 0;
    ADIF = 0;
}

unsigned int adc_read(void)
{
    unsigned int result;

    __delay_us(40);

    GO_DONE = 1;

    while (GO_DONE);

    result = ((unsigned int)ADRESH << 8) | ADRESL;

    ADIF = 0;

    return result;
}

void main(void)
{
    unsigned int adc_value;
    unsigned int voltage;

    uart_init();
    adc_init();

    __delay_ms(100);

    printf("\033[2J");
    printf("\033[1;1f");

    printf("TERMINAL VOLTMETER\r\n");
    printf("Student: Hlib Markhodei\r\n");
    printf("------------------------\r\n");

    while (1)
    {
        adc_value = adc_read();

        voltage = (unsigned int)
            (((unsigned long)adc_value * 500 + 511) / 1023);

        printf("\033[5;1f");
        printf("ADC value: %04u", adc_value);

        printf("\033[6;1f");
        printf("Voltage: %u.%02u V",
               voltage / 100,
               voltage % 100);

        __delay_ms(250);
        __delay_ms(250);
    }
}
