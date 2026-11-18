#define F_CPU 16000000UL

#include <stdint.h>
#include "lcd.h"
#include "buzzer.h"

int main(void)
{
    LCD_Init();
    Buzzer_Init();
    
    uint16_t BPM = 101;

    while (1) {
        UpdateBuzzer(BPM);
        LCD_Update();
    }
}
