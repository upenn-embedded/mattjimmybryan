#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>
#include <xc.h>
#include "lib/ST7735.h"
#include "lib/LCD_GFX.h"

uint16_t screen_color = RED;

void Initialize()
{
    lcd_init();
    LCD_setScreen(sceen_color);
}

int main(void)
{
    Initialize();
    while(1){};
    return 0;
}