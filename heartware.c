#define F_CPU 16000000UL

#include <avr/delay.h>
#include <stdint.h>
#include "lcd.h"
#include "ledstatus.h"
#include "buzzer.h"
#include "ecgfilter.h"
#include "ST7735.h"
#include "LCD_GFX.h"


int main(void)
{
    LCD_Init();
    Buzzer_Init();
    LED_Init();
    ECG_Init();
    
    uint16_t BPM = 90; // variable to hold the BPM value
    uint16_t sample = 0; // variable to hold the sample value
    
    
    while (1) {
        ECGDataCollection(&sample); 
        LED_StatusUpdate();
        UpdateBuzzer(BPM);
        LCD_Update();
    }
}
