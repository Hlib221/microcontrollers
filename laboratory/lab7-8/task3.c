#include <pic.h>

#define _XTAL_FREQ 4000000

__CONFIG(FOSC_XT & WDTE_OFF & PWRTE_OFF &
         BOREN_OFF & LVP_OFF & CPD_OFF &
         WRT_OFF & CP_OFF);

#define RS RB0
#define RW RB1
#define E  RB2

#define BTN_ESC  RA0
#define BTN_UP   RA1
#define BTN_DOWN RA2
#define BTN_OK   RA3

#define LED_GREEN RC0
#define LED_RED   RC1

#define MOTOR_OPEN  RC2
#define MOTOR_CLOSE RC3

unsigned char FLAG = 0;

void lcd_pulse(void)
{
    E = 1;
    __delay_us(1);
    E = 0;
}

void lcd_com(unsigned char data)
{
    RS = 0;
    RW = 0;
    PORTD = data;

    lcd_pulse();
    __delay_ms(2);
}

void lcd_data(unsigned char data)
{
    RS = 1;
    RW = 0;
    PORTD = data;

    lcd_pulse();
    __delay_ms(1);
}

void lcd_print(const char *text)
{
    while (*text)
    {
        lcd_data(*text);
        text++;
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

void start_menu(void)
{
    lcd_com(0x01);
    lcd_com(0x80);
    lcd_print("     -MENU-");

    lcd_com(0xC0);
    lcd_print("   Press <OK>");
}

void show_menu(void)
{
    lcd_com(0x01);

    lcd_com(0x80);

    if (FLAG == 0)
        lcd_print("> OPEN");
    else
        lcd_print("  OPEN");

    lcd_com(0xC0);

    if (FLAG == 1)
        lcd_print("> CLOSE");
    else
        lcd_print("  CLOSE");
}

unsigned char read_button(void)
{
    unsigned char state;

    state = PORTA & 0x0F;

    if (state == 0x0F)
        return 0;

    __delay_ms(20);

    if ((PORTA & 0x0F) != state)
        return 0;

    while ((PORTA & 0x0F) != 0x0F);

    __delay_ms(20);

    switch (state)
    {
        case 0x0E: return 1;
        case 0x0D: return 2;
        case 0x0B: return 3;
        case 0x07: return 4;
        default: return 0;
    }
}

void main(void)
{
    unsigned char button;
    unsigned char menu_active = 0;

    ADCON1 = 0x06;

    PORTA = 0x00;
    PORTB = 0x00;
    PORTC = 0x00;
    PORTD = 0x00;

    TRISA = 0x0F;
    TRISB = 0x00;
    TRISC = 0x00;
    TRISD = 0x00;

    lcd_init();
    start_menu();

    while (1)
    {
        button = read_button();

        if (menu_active == 0)
        {
            if (button == 4)
            {
                menu_active = 1;
                FLAG = 0;
                show_menu();
            }
        }
        else
        {
            switch (button)
            {
                case 1:
                    menu_active = 0;
                    FLAG = 0;

                    MOTOR_OPEN = 0;
                    MOTOR_CLOSE = 0;

                    start_menu();
                    break;

                case 2:
                    FLAG = 0;
                    show_menu();
                    break;

                case 3:
                    FLAG = 1;
                    show_menu();
                    break;

                case 4:
                    lcd_com(0x01);
                    lcd_com(0x80);

                    MOTOR_OPEN = 0;
                    MOTOR_CLOSE = 0;

                    if (FLAG == 0)
                    {
                        lcd_print("     OPENED");

                        LED_RED = 0;
                        LED_GREEN = 1;

                        MOTOR_OPEN = 1;
                        __delay_ms(250);
                        MOTOR_OPEN = 0;
                    }
                    else
                    {
                        lcd_print("     CLOSED");

                        LED_GREEN = 0;
                        LED_RED = 1;

                        MOTOR_CLOSE = 1;
                        __delay_ms(250);
                        MOTOR_CLOSE = 0;
                    }
                    break;
            }
        }
    }
}
