#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

#define EEPROM_WRITE 0xA0
#define EEPROM_READ  0xA1

// I2C initialization
void I2C_Init(void)
{
    TRISC3 = 1;
    TRISC4 = 1;

    GIE = 0;
    SSPIE = 0;

    SSPCON = 0x00;
    SSPCON2 = 0x00;
    SSPSTAT = 0x80;
    SSPADD = 9;

    SSPIF = 0;
    SSPCON = 0x28;
}

// Wait for operation completion
void I2C_Wait(void)
{
    while (!SSPIF)
    {
    }

    SSPIF = 0;
}

// START condition
void I2C_Start(void)
{
    SSPIF = 0;
    SEN = 1;

    I2C_Wait();
}

// STOP condition
void I2C_Stop(void)
{
    SSPIF = 0;
    PEN = 1;

    I2C_Wait();
}

// Transmit byte
void I2C_Trans(char data)
{
    SSPIF = 0;
    SSPBUF = data;

    I2C_Wait();
}

// Receive byte with ACK
char RECIEVE_ACK(void)
{
    char data;

    SSPIF = 0;
    RCEN = 1;

    I2C_Wait();

    data = SSPBUF;

    ACKDT = 0;
    ACKEN = 1;

    I2C_Wait();

    return data;
}

// Receive last byte with NACK
char RECIEVE_NACK(void)
{
    char data;

    SSPIF = 0;
    RCEN = 1;

    I2C_Wait();

    data = SSPBUF;

    ACKDT = 1;
    ACKEN = 1;

    I2C_Wait();

    return data;
}

// Write byte to EEPROM
unsigned char EEPROM_Write(unsigned char address,
                           unsigned char data)
{
    I2C_Start();

    I2C_Trans(EEPROM_WRITE);

    if (ACKSTAT)
    {
        I2C_Stop();
        return 0;
    }

    I2C_Trans(address);

    if (ACKSTAT)
    {
        I2C_Stop();
        return 0;
    }

    I2C_Trans(data);

    if (ACKSTAT)
    {
        I2C_Stop();
        return 0;
    }

    I2C_Stop();

    __delay_ms(10);

    return 1;
}

// Read byte from EEPROM
unsigned char EEPROM_Read(unsigned char address,
                          unsigned char *data)
{
    I2C_Start();

    I2C_Trans(EEPROM_WRITE);

    if (ACKSTAT)
    {
        I2C_Stop();
        return 0;
    }

    I2C_Trans(address);

    if (ACKSTAT)
    {
        I2C_Stop();
        return 0;
    }

    // Repeated START
    SSPIF = 0;
    RSEN = 1;
    I2C_Wait();

    I2C_Trans(EEPROM_READ);

    if (ACKSTAT)
    {
        I2C_Stop();
        return 0;
    }

    *data = RECIEVE_NACK();

    I2C_Stop();

    return 1;
}

// Main program
void main(void)
{
    unsigned char received;

    TRISD = 0x00;
    PORTD = 0x00;

    I2C_Init();

    // Write byte to address 00h
    if (!EEPROM_Write(0x00, 0x55))
    {
        while (1)
        {
        }
    }

    while (1)
    {
        // Read byte from EEPROM
        if (EEPROM_Read(0x00, &received))
        {
            PORTD = received;
        }
        else
        {
            PORTD = 0x00;
        }

        __delay_ms(1000);
    }
}
