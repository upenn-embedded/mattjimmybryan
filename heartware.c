#define F_CPU 16000000UL

#include <util/delay.h>
#include <stdint.h>
#include "lcd.h"
#include "ledstatus.h"
#include "mode.h"
#include "buzzer.h"

int main(void)
{
    LCD_Init();
    Buzzer_Init();
    LED_Init();
    Mode_Init();
    
    uint16_t BPM = 101;
    
    
    while (1) {
        LED_StatusUpdate();
        UpdateBuzzer(BPM);
        LCD_Update();
        Mode_Update();
    }
}
