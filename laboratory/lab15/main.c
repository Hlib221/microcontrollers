#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF &
         BOREN_OFF & LVP_OFF & CPD_OFF &
         WRT_OFF & CP_OFF);

#define EEPROM_WRITE 0xA0
#define EEPROM_READ  0xA1

// I2C initialization

void I2C_Init(void)
{
    TRISC3 = 1;
    TRISC4 = 1;

    SSPCON = 0x00;
    SSPCON2 = 0x00;
    SSPSTAT = 0x80;
    SSPADD = 9;

    SSPCON = 0x28;

    SSPIF = 0;
    SSPIE = 0;
    GIE = 0;
}

// Wait until I2C is ready

void I2C_Wait(void)
{
    while ((SSPCON2 & 0x1F) ||
           (SSPSTAT & 0x04))
    {
    }
}

// START condition

void I2C_Start(void)
{
    I2C_Wait();

    SSPIF = 0;
    SEN = 1;

    while (!SSPIF);

    SSPIF = 0;
}

// STOP condition

void I2C_Stop(void)
{
    I2C_Wait();

    SSPIF = 0;
    PEN = 1;

    while (!SSPIF);

    SSPIF = 0;
}

// Byte transmission

unsigned char I2C_Trans(unsigned char data)
{
    I2C_Wait();

    SSPIF = 0;
    SSPBUF = data;

    while (!SSPIF);

    SSPIF = 0;

    return !ACKSTAT;
}

// Byte reception with ACK or NACK

unsigned char I2C_Receive(unsigned char ack)
{
    unsigned char data;

    I2C_Wait();

    SSPIF = 0;
    RCEN = 1;

    while (!SSPIF);

    data = SSPBUF;
    SSPIF = 0;

    ACKDT = ack;
    ACKEN = 1;

    while (!SSPIF);

    SSPIF = 0;

    return data;
}

unsigned char RECEIVE_ACK(void)
{
    return I2C_Receive(0);
}

unsigned char RECEIVE_NACK(void)
{
    return I2C_Receive(1);
}

// Write byte to EEPROM

unsigned char EEPROM_Write(
    unsigned char address,
    unsigned char data)
{
    I2C_Start();

    if (!I2C_Trans(EEPROM_WRITE) ||
        !I2C_Trans(address) ||
        !I2C_Trans(data))
    {
        I2C_Stop();
        return 0;
    }

    I2C_Stop();

    __delay_ms(10);

    return 1;
}

// Read byte from EEPROM

unsigned char EEPROM_Read(
    unsigned char address,
    unsigned char *data)
{
    I2C_Start();

    if (!I2C_Trans(EEPROM_WRITE) ||
        !I2C_Trans(address))
    {
        I2C_Stop();
        return 0;
    }

    I2C_Stop();

    I2C_Start();

    if (!I2C_Trans(EEPROM_READ))
    {
        I2C_Stop();
        return 0;
    }

    *data = RECEIVE_NACK();

    I2C_Stop();

    return 1;
}

// Main program

void main(void)
{
    unsigned char data;
    unsigned char i;

    unsigned char values[4] =
    {
        0x55, 0xAA, 0x0F, 0xF0
    };

    PORTD = 0x00;
    TRISD = 0x00;

    I2C_Init();

    // Write four bytes to EEPROM

    for (i = 0; i < 4; i++)
    {
        if (!EEPROM_Write(i, values[i]))
        {
            PORTD = 0xFF;

            while (1);
        }
    }

    // Read and display bytes

    while (1)
    {
        for (i = 0; i < 4; i++)
        {
            if (EEPROM_Read(i, &data))
            {
                PORTD = data;
            }
            else
            {
                PORTD = 0xFF;
            }

            __delay_ms(1000);
        }
    }
}
