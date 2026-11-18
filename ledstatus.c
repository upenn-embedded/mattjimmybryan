#define F_CPU 16000000UL

#include <avr/io.h>
#include "ledstatus.h"
#include "ST7735.h"
#include "lcd.h"
#include <util/delay.h>
#include <stdlib.h>

#define LED_PIN PC3

void LED_Init(void)
{
    DDRC |= (1 << LED_PIN);
    PORTC &= ~(1 << LED_PIN);
}

void LED_On(void)
{
    PORTC |= (1 << LED_PIN);
}

void LED_Off(void)
{
    PORTC &= ~(1 << LED_PIN);
}


void LED_StatusUpdate() {
    if (LCD_IsEnabled() && LCD_GetStatus() == 1)
        LED_On();
    else
        LED_Off();
}