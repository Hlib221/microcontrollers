#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

#define DQ RB7
#define DQ_TRIS TRISB7

// Set output mode
void PortOut(void)
{
    DQ = 0;
    DQ_TRIS = 0;
}

// Release 1-Wire bus
void PortIn(void)
{
    DQ_TRIS = 1;
    __delay_us(1);
}

// DS18B20 initialization
unsigned char DS18B20_init(void)
{
    unsigned char presence;

    PortOut();
    __delay_us(480);

    PortIn();
    __delay_us(69);

    presence = !DQ;

    __delay_us(410);

    return presence;
}

// Write logical zero
void zap0(void)
{
    PortOut();
    __delay_us(60);

    PortIn();
    __delay_us(5);
}

// Write logical one
void zap1(void)
{
    PortOut();
    __delay_us(5);

    PortIn();
    __delay_us(60);
}

// Transmit one byte
void com(unsigned char data)
{
    unsigned char i;

    for (i = 0; i < 8; i++)
    {
        if (data & (1 << i))
        {
            zap1();
        }
        else
        {
            zap0();
        }
    }
}

// Main program
void main(void)
{
    TRISB = 0x80;
    PORTB = 0;

    while (!DS18B20_init())
    {
        __delay_ms(100);
    }

    com(0xCC); // Skip ROM
    com(0x4E); // Write Scratchpad

    com(0x37); // TH
    com(0x65); // TL
    com(0x5F); // Configuration

    DS18B20_init();

    while (1)
    {
    }
}
