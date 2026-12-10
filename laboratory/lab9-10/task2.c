#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF &
         BOREN_OFF & LVP_OFF & CPD_OFF &
         WRT_OFF & CP_OFF);

#define RS RB0
#define RW RB1
#define E  RB2

void lcd_pulse(void)
{
    E = 1;
    __delay_us(1);
    E = 0;
}

void lcd_com(unsigned char data)
{
    RS = 0;
    RW = 0;
    PORTD = data;

    lcd_pulse();
    __delay_ms(2);
}

void lcd_data(unsigned char data)
{
    RS = 1;
    RW = 0;
    PORTD = data;

    lcd_pulse();
    __delay_ms(1);
}

void lcd_print(const char *text)
{
    while (*text)
    {
        lcd_data(*text);
        text++;
    }
}

void lcd_init(void)
{
    __delay_ms(40);

    lcd_com(0x30);
    __delay_ms(5);
    lcd_com(0x30);
    lcd_com(0x30);

    lcd_com(0x38);
    lcd_com(0x0C);
    lcd_com(0x01);
    lcd_com(0x06);
}

void adc_init(void)
{
    TRISA = 0x01;

    ADCON1 = 0x8E;
    ADCON0 = 0x40;

    GIE = 0;
    ADIE = 0;
    ADIF = 0;
}

unsigned int adc_read(void)
{
    unsigned int result;

    ADON = 1;

    __delay_us(40);

    GO_DONE = 1;

    while (GO_DONE)
    {
    }

    result = ((unsigned int)ADRESH << 8) | ADRESL;

    ADIF = 0;
    ADON = 0;

    return result;
}

void main(void)
{
    unsigned int adc_value;
    unsigned int voltage;

    TRISB = 0x00;
    TRISD = 0x00;

    PORTB = 0x00;
    PORTD = 0x00;

    adc_init();
    lcd_init();

    lcd_com(0x80);
    lcd_print("VOLTMETER");

    lcd_com(0xC0);
    lcd_print("U = 0.00 V");

    while (1)
    {
        adc_value = adc_read();

        voltage = (unsigned int)
            (((unsigned long)adc_value * 500 + 511) / 1023);

        lcd_com(0xC4);

        lcd_data((voltage / 100) + '0');
        lcd_data('.');

        lcd_data(((voltage / 10) % 10) + '0');
        lcd_data((voltage % 10) + '0');

        __delay_ms(200);
    }
}
