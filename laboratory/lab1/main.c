#include <pic.h>

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

// Оголошення глобальних змінних
volatile unsigned char TMP;

// Основна програма
void main(void)
{
    // Ініціалізація
    TMP = 0;

    // Робочий цикл
    while (1)
    {
        TMP = TMP + 2;
        TMP--;
    }
}
