#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF &
         BOREN_OFF & LVP_OFF & CPD_OFF &
         WRT_OFF & CP_OFF);

#define DQ RB5
#define DQ_TRIS TRISB5

#define RS RB0
#define RW RB1
#define EN RB2

#define LCD_DATA PORTD

// LCD

void lcd_pulse(void)
{
    EN = 1;
    __delay_us(1);
    EN = 0;
}

void lcd_com(unsigned char command)
{
    RS = 0;
    RW = 0;

    LCD_DATA = command;

    lcd_pulse();
    __delay_ms(2);
}

void lcd_data(unsigned char data)
{
    RS = 1;
    RW = 0;

    LCD_DATA = data;

    lcd_pulse();
    __delay_ms(1);
}

void lcd_print(const char *text)
{
    while (*text)
    {
        lcd_data(*text++);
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

// 1-Wire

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

// Read one bit

unsigned char read_bit(void)
{
    unsigned char result;

    PortOut();
    __delay_us(2);

    PortIn();
    __delay_us(4);

    result = DQ;

    __delay_us(60);

    return result;
}

// Read one byte

unsigned char receive(void)
{
    unsigned char i;
    unsigned char result = 0;

    for (i = 0; i < 8; i++)
    {
        if (read_bit())
        {
            result |= (1 << i);
        }
    }

    return result;
}

// Configure DS18B20

unsigned char DS18B20_config(void)
{
    if (!DS18B20_init())
    {
        return 0;
    }

    com(0xCC);
    com(0x4E);

    com(0x7D);
    com(0xC9);
    com(0x7F);

    return 1;
}

// Temperature measurement

unsigned char temperature_read(int *temperature)
{
    unsigned char low_byte;
    unsigned char high_byte;

    if (!DS18B20_init())
    {
        return 0;
    }

    com(0xCC);
    com(0x44);

    __delay_ms(250);
    __delay_ms(250);
    __delay_ms(250);

    if (!DS18B20_init())
    {
        return 0;
    }

    com(0xCC);
    com(0xBE);

    low_byte = receive();
    high_byte = receive();

    *temperature = (int)
        (((unsigned int)high_byte << 8) | low_byte);

    return 1;
}

// Temperature display

void temperature_display(int raw)
{
    unsigned int value;
    unsigned int whole;
    unsigned int fraction;

    lcd_com(0xC0);

    lcd_print("T = ");

    if (raw < 0)
    {
        lcd_data('-');
        raw = -raw;
    }
    else
    {
        lcd_data('+');
    }

    value = (unsigned int)
        (((unsigned long)raw * 100 + 8) / 16);

    whole = value / 100;
    fraction = value % 100;

    lcd_data((whole / 100) + '0');
    lcd_data((whole / 10) % 10 + '0');
    lcd_data(whole % 10 + '0');

    lcd_data('.');

    lcd_data(fraction / 10 + '0');
    lcd_data(fraction % 10 + '0');

    lcd_data(0xDF);
    lcd_data('C');

    lcd_print("  ");
}

// Main program

void main(void)
{
    int temperature;

    PORTB = 0x00;
    PORTD = 0x00;

    TRISB = 0x20;
    TRISD = 0x00;

    GIE = 0;

    PortIn();

    lcd_init();

    lcd_com(0x80);
    lcd_print("THERMOMETER");

    while (!DS18B20_config())
    {
        lcd_com(0xC0);
        lcd_print("Sensor error    ");

        __delay_ms(250);
    }

    while (1)
    {
        if (temperature_read(&temperature))
        {
            temperature_display(temperature);
        }
        else
        {
            lcd_com(0xC0);
            lcd_print("Sensor error    ");
        }

        __delay_ms(250);
    }
}
