#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

#define DQ RB7
#define DQ_TRIS TRISB7

#define RS RB0
#define RW RB1
#define E RB2
#define LCD_PORT PORTD

// 1-Wire functions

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
    __delay_us(5);

    PortIn();
    __delay_us(60);
}

void com(unsigned char data)
{
    unsigned char i;

    for (i = 0; i < 8; i++)
    {
        if (data & (1 << i))
            zap1();
        else
            zap0();
    }
}

// Read temperature bytes
int recieve(void)
{
    unsigned char i;
    unsigned int data = 0;

    for (i = 0; i < 16; i++)
    {
        DQ = 0;
        DQ_TRIS = 0;
        __delay_us(2);

        DQ_TRIS = 1;
        __delay_us(5);

        if (DQ)
            data |= (1u << i);

        __delay_us(55);
    }

    return (int)data;
}

// LCD functions

void zapys(void)
{
    E = 1;
    __delay_us(1);
    E = 0;
    __delay_us(1);
}

void lcd_com(unsigned char command)
{
    RS = 0;
    RW = 0;

    LCD_PORT = command;

    zapys();
    __delay_ms(2);
}

void lcd_data(unsigned char data)
{
    RS = 1;
    RW = 0;

    LCD_PORT = data;

    zapys();
    __delay_ms(1);
}

void lcd_string(const char *str)
{
    while (*str)
    {
        lcd_data(*str);
        str++;
    }
}

void lcd_init(void)
{
    RS = 0;
    RW = 0;
    E = 0;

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

// Display temperature
void show_temperature(int raw)
{
    unsigned int value;
    unsigned int whole;
    unsigned int fraction;

    lcd_com(0xC0);
    lcd_string("                ");
    lcd_com(0xC0);

    if (raw < 0)
    {
        lcd_data('-');
        value = (unsigned int)(-raw);
    }
    else
    {
        lcd_data('+');
        value = raw;
    }

    whole = value / 16;
    fraction = ((value % 16) * 100u) / 16;

    if (whole >= 100)
        lcd_data(whole / 100 + '0');

    if (whole >= 10)
        lcd_data((whole / 10) % 10 + '0');

    lcd_data(whole % 10 + '0');

    lcd_data('.');

    lcd_data(fraction / 10 + '0');
    lcd_data(fraction % 10 + '0');

    lcd_data(0xDF);
    lcd_data('C');
}

// Main program
void main(void)
{
    int temperature;

    TRISB = 0x80;
    TRISD = 0x00;

    PORTB = 0;
    PORTD = 0;

    GIE = 0;

    lcd_init();

    lcd_com(0x80);
    lcd_string("Temperature:");

    // Set 12-bit resolution
    while (!DS18B20_init())
    {
        lcd_com(0xC0);
        lcd_string("Sensor error");
        __delay_ms(500);
    }

    com(0xCC);
    com(0x4E);

    com(0x37);
    com(0x00);
    com(0x7F);

    while (1)
    {
        if (!DS18B20_init())
        {
            lcd_com(0xC0);
            lcd_string("Sensor error    ");
            __delay_ms(500);
            continue;
        }

        com(0xCC);
        com(0x44);

        __delay_ms(800);

        if (!DS18B20_init())
            continue;

        com(0xCC);
        com(0xBE);

        temperature = recieve();

        DS18B20_init();

        show_temperature(temperature);

        __delay_ms(200);
    }
}
