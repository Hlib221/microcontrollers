#include <pic.h>

__CONFIG(0x3FF5);

// Variables

volatile unsigned char TMP1;
volatile unsigned char TMP2;
volatile unsigned char RESULT;

// Function declaration

void SUM(void);

// Function definition

void SUM(void)
{
    RESULT = TMP1 + TMP2;
    PORTB = RESULT;
}

// Main program

void main(void)
{
    TRISA = 0x00;
    TRISB = 0x00;

    PORTA = 0x00;
    PORTB = 0x00;

    TMP1 = 10;
    TMP2 = 20;

    while (1)
    {
        CLRWDT();
        SUM();
    }
}
