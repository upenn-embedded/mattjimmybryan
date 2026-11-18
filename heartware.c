#define F_CPU 16000000UL

#include <avr/io.h>
#include "ST7735.h"
#include "LCD_GFX.h"
#include <util/delay.h>
#include <stdlib.h>
#include <stdint.h>
#include "lcd.h"
#include "buzzer.h"
#include "ecgfilter.h"




int main(void)
{
    LCD_Init();
    Buzzer_Init();

    uint16_t BPM = 101;


    while (1) {
        LCD_Update();
        UpdateBuzzer(BPM);
    }

    return 0;
}