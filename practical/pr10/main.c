#include "LCD.h"

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF & CP_OFF);

void main(void)
{
    // Microcontroller initialization
    Init_MK();

    // LCD initialization
    lcd_init();

    // Clear display
    BOX_DRW(0, 0, 131, 131, BLACK);

    // Draw rectangular area
    BOX_DRW(10, 10, 55, 40, RED);

    // Draw circle
    lcd_circle(95, 30, 20, YELLOW);

    // Draw lines
    lcd_line(10, 50, 120, 75, GREEN);
    lcd_line(10, 75, 120, 50, BLUE);

    // Draw pixel
    lcd_pixel(66, 85, WHITE);

    // Display name
    lcd_string(50, 95, "Hlib", WHITE, BLACK);

    // Display surname
    lcd_string(30, 110, "Markhodei", CYAN, BLACK);

    while (1)
    {
    }
}
