#include <pic.h>

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

volatile unsigned char a;
volatile unsigned int b;
volatile float c;
volatile unsigned long d;

void main(void)
{
    a = 0;
    b = 0;
    c = 0;
    d = 0;

    while (1)
    {
        a++;
        b++;
        c++;
        d++;
    }
}
