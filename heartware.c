#define F_CPU 16000000UL

#include <stdint.h>
#include "lcd.h"
#include "buzzer.h"

int main(void)
{
    LCD_Init();
    Buzzer_Init();

    while (1) {
        UpdateBuzzer(101);
        LCD_Update();
    }
}
