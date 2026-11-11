#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include "ST7735.h"
#include "LCD_GFX.h"

#define BUTTON_PIN PB4

volatile uint16_t color = GREEN;
volatile uint8_t buzzerTicks = 0;
volatile uint8_t buzzerFreq = 0;

void Initialize()
{
    
    lcd_init();
  
    DDRB  &= ~(1 << BUTTON_PIN);  
    PORTB |=  (1 << BUTTON_PIN); 

    LCD_setScreen(GREEN);
    
    DDRD |= (1 << PD3); // Buzzer
    PORTD &= ~(1 << PD3);

    TIMSK2 = 0; // disables interrupts
    TCCR2A = (1 << WGM21) | (1 << WGM20);
    TCCR2B = 0;
    TCNT2 = 0;

    OCR2A = 99;
    OCR2B = 49;
    
    TIFR2 = (1 << TOV2);
    TCCR2B = (1 << WGM22) | (1 << CS22);
}

void beep()
{
    TIMSK2 &= ~(1 << TOIE2);
    buzzerTicks = 50; // 50 cycles of 2.5khz = 20ms
    TCCR2A |= (1 << COM2B1);
    TIFR2 = (1 << TOV2);
    TIMSK2 |= (1 << TOIE2);
}

int main(void)
{
    Initialize();
    while (1) {
        if ((PINB & (1 << BUTTON_PIN)) == 0) {
            _delay_ms(20);

            if ((PINB & (1 << BUTTON_PIN)) == 0) {
                color = (color == GREEN) ? WHITE : GREEN;
                LCD_setScreen(color);

                while ((PINB & (1 << BUTTON_PIN)) == 0) {}
                _delay_ms(20);
            }
        }
    }
}