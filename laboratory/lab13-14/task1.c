#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF &
         BOREN_OFF & LVP_OFF & CPD_OFF &
         WRT_OFF & CP_OFF);

#define DQ RB5
#define DQ_TRIS TRISB5

void PortOut(void)
{
    DQ = 0;
    DQ_TRIS = 0;
}

void PortIn(void)
{
    DQ_TRIS = 1;
    __delay_us(1);
}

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

void zap0(void)
{
    PortOut();
    __delay_us(60);

    PortIn();
    __delay_us(5);
}

void zap1(void)
{
    PortOut();
    __delay_us(6);

    PortIn();
    __delay_us(59);
}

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

void main(void)
{
    PORTB = 0x00;
    TRISB = 0x20;

    GIE = 0;

    PortIn();

    while (!DS18B20_init())
    {
        __delay_ms(100);
    }

    com(0xCC);
    com(0x4E);

    com(0x37);
    com(0x65);
    com(0x5F);

    while (1)
    {
    }
}
