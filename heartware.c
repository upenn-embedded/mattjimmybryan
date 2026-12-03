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

    uint16_t sample = 0; // variable to hold the ECG sample value

    uint16_t temp_count = 0;
    
    while (1) {
        uint8_t mode = Mode_GetMode(); //call mode.c to get the current mode

        switch (mode) { //mode case handling
            case 0: // QRS mode
                temp_count = 0; // reset temp_count when not in STAT or DUAL mode
                ECGDataCollection(&sample); //collect ECG samples and process
                break;
            case 1: // STAT mode
                if (ECGDataCollection(&sample)) { //collect ECG samples and process
                    temp_count++; // increment temp_count for every sample collected

                    if (temp_count >= 1000) { // if 1000 samples have been collected, display temperature
                        temp_count = 0; //reset temp_count
                        DisplayTemp(); //print to LCD
                    }
                }
                break;
            case 2: // DUAL mode
                if (ECGDataCollection(&sample)) { //collect ECG samples and process
                    temp_count++; // increment temp_count for every sample collected

                    if (temp_count >= 1000) { // if 1000 samples have been collected, display temperature  
                        temp_count = 0; //reset temp_count
                        DisplayTemp(); //print to LCD
                    }
                }
                break;
            default:
                break;
        }
        //UpdateBuzzer(beats_per_min); //use the current BPM to update the buzzer frequency (ON/OFF)
        LCD_Update(); //continuously update the LCD display with the latest information
        if (LCD_GetStatus() == 0) {
            UpdateBuzzer(0); //if the LCD is off, turn off the buzzer to save power
        }
        else {
            UpdateBuzzer(beats_per_min); //if the LCD is on, update the buzzer with the current BPM
        }
        Mode_Update(); //check for mode updates
        LED_StatusUpdate(); //update the LED with status information (connected/disconnected)
    }
}
