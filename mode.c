#define F_CPU 16000000UL

#include "mode.h"
#include "lcd.h"
#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include "LCD_GFX.h"


#define MODE_PIN PD2

volatile uint8_t currentMode = 0;

void Mode_Init(void) {
    DDRD  &= ~(1 << MODE_PIN);  
    PORTD |=  (1 << MODE_PIN);
}

uint8_t Mode_GetMode(void) {
    return currentMode;
}

void Mode_SetMode(uint8_t mode) {
    currentMode = mode;
}

void Mode_Update(void) {
    //0 = QRS, 1 = STAT, 2 = DUAL
    if ((PIND & (1 << MODE_PIN)) == 0) { 
        _delay_ms(20);

        if ((PIND & (1 << MODE_PIN)) == 0) { 
            currentMode++;
            if (currentMode > 2) currentMode = 0;
            LCD_drawBlock(3,21,119,125,WHITE); //clear old position
            drawMode();

            while ((PIND & (1 << MODE_PIN)) == 0) {}
            _delay_ms(20);
        }
    }
}