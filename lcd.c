#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>
#include <xc.h>

#include "lib/ST7735.h"
#include "lib/LCD_GFX.h"

#define BUTTON_PIN PB4

volatile uint8_t button_event = 0;
volatile uint8_t on = 0;

void Initialize(void)
{
    // Initialize TFT
    lcd_init();

    // Configure PB4 as input
    DDRB &= ~(1 << BUTTON_PIN);

    // Enable internal pull-up
    PORTB |= (1 << BUTTON_PIN);

    // Enable Pin Change Interrupt for PB4 (PCINT4)
    PCMSK0 |= (1 << PCINT4);

    // Clear pending Pin Change Interrupt flag
    PCIFR = (1 << PCIF0);

    // Enable Pin Change Interrupt Group 0
    PCICR |= (1 << PCIE0);

    // Enable global interrupts
    sei();
}

int main(void)
{
    Initialize();
    int button_pressed = PINB && (1 << BUTTON_PIN);
    if (button_pressed) {
        LCD_setScreen(WHITE);
        button_pressed != (PINB && (1 << BUTTON_PIN));
    }
    else {
        LCD_setScreen(BLACK);
        button_pressed != (PINB && (1 << BUTTON_PIN));
    }
    
    return 0;
}
