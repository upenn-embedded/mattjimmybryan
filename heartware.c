#define F_CPU 16000000UL

#include <util/delay.h>
#include <stdint.h>
#include "lcd.h"
#include "ledstatus.h"
#include "mode.h"
#include "buzzer.h"
#include "ecgfilter.h"
#include "ST7735.h"
#include "LCD_GFX.h"
#include "temp.h"
#include "i2c.h"
#include <avr/io.h>
#include "uart.h"


int main(void)
{
    uart_init();
    i2c_init(F_CPU, 100000UL);
    LCD_Init();
    Buzzer_Init();
    LED_Init();
    ECG_Init();
    Mode_Init();
    
    //uint16_t BPM = 90; // variable to hold the BPM value
    uint16_t sample = 0; // variable to hold the sample value

    //DDRC |= (1 << PC1); //ADC input pin to check sampling rate

    uint16_t temp_count = 0;
    
    while (1) {
        uint8_t mode = Mode_GetMode();

        // if (ECGDataCollection(&sample)) {
        //         PORTC |= (1 << PC1);       // pulse begins
        //         _delay_us(100);
        //         PORTC &= ~(1 << PC1);      // pulse ends
        //     }

        switch (mode) {
            case 0: // QRS mode
                temp_count = 0;
                ECGDataCollection(&sample);
                break;
            case 1: // STAT mode
                if (ECGDataCollection(&sample)) {
                    temp_count++;

                    if (temp_count >= 1000) {
                        temp_count = 0;
                        DisplayTemp();
                    }
                }
        break;
            case 2: // DUAL mode
                if (ECGDataCollection(&sample)) {
                    temp_count++;

                    if (temp_count >= 1000) {
                        temp_count = 0;
                        DisplayTemp();
                    }
                }
                break;
            default:
                break;
        }
        UpdateBuzzer(beats_per_min);
        LCD_Update();
        Mode_Update();
        LED_StatusUpdate();
    }
}
