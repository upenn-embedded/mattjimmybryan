#define F_CPU 16000000UL

#include <avr/delay.h>
#include <stdint.h>
#include "lcd.h"
#include "ledstatus.h"
#include "buzzer.h"

int main(void)
{
    LCD_Init();
    Buzzer_Init();
    LED_Init();
    
    uint16_t BPM = 101;
    
    
    while (1) {
        LED_StatusUpdate();
        UpdateBuzzer(BPM);
        LCD_Update();
    }
}
