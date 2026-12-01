#define F_CPU 16000000UL

#include <avr/io.h>
#include "ST7735.h"
#include "LCD_GFX.h"
#include <util/delay.h>
#include <stdlib.h>
#include "uart.h"
#include "lcd.h"
#include <stdio.h>
#include "ecgfilter.h"
#include "mode.h"


//variables to track HR
volatile uint16_t R_peak_prev = 0; //track previous ADC of R peak
volatile uint16_t R_peak_curr = 0; //current ADC of R peak
volatile uint16_t R_R_peak = 0; //difference between R peaks in ADC samples
volatile uint16_t beats_per_min = 0; //BPM value 
volatile uint16_t sample_recorded = 0; //varaible to track samples recorded for R-R calculation
volatile uint16_t ecg_history[250] = {0}; //empty on startup, size 250
volatile uint8_t history_index = 0; //start of history tracker

void ECG_Init(void) {
    //setup for ADC (ECG Sampling)
    //select Vref = AVcc
    ADMUX |= (1 << REFS0);
    ADMUX &= ~(1 << REFS1);

    //clock div by 128 16M/128 = 125kHz
    ADCSRA |= (1 << ADPS0);
    ADCSRA |= (1 << ADPS1);
    ADCSRA |= (1 << ADPS2);

    //select channel ADC0 (pinC0)
    ADMUX &= ~(1 << MUX0);
    ADMUX &= ~(1 << MUX1);
    ADMUX &= ~(1 << MUX2);
    ADMUX &= ~(1 << MUX3);

    DIDR0 |= (1 << ADC0D); //disable digital input buffer on
    ADCSRA |= (1 << ADEN); //enable ADC

    DDRC &= ~(1 << PC0); //ADC input pin
    PORTC &= ~(1 << PC0); //pin C0 on for ADC reading (disable pull up)


    //sampling rate setup CTC mode

    //8 pre-scalar
    TCCR1B &= ~(1 << CS10);
    TCCR1B |= (1 << CS11);
    TCCR1B &= ~(1 << CS12);

    TCCR1B |= (1 << WGM12); //ctc mode

    TCNT1 = 0; //setting counter to 0
    OCR1A = 999; //16Mhz / 2MHz prescaler /2kHz sample ~ 1000 -> set to 999


}

void beatDetection(uint16_t adc_value)
{
    sample_recorded++; //collected samples for R-R calculation
    static uint8_t over_threshold = 0; //flag to track if the signal is over the threshold for our R peak detection
    
    if (adc_value > 450 && !over_threshold) //value over threshold and not already flagged
    {
        over_threshold = 1; //value is over threshold, set flag to 1

        // BEGIN R-PEAK REFRACTORY TEST
        // Ignore early crossings before they can replace the last accepted peak.
        // 500 samples is about 250 ms at the nominal 2 kHz sample rate.
        // const uint16_t refractory_samples = 10;
        // if (R_peak_curr != 0 &&
        //     (uint16_t)(sample_recorded - R_peak_curr) <= refractory_samples) {
        //     return;
        // }
        // END R-PEAK REFRACTORY TEST

        R_peak_prev = R_peak_curr; //store previous R peak value
        R_peak_curr = sample_recorded; //store current R peak value
        R_R_peak = R_peak_curr - R_peak_prev; //calculate the difference between R peaks in ADC samples
        
        if (R_peak_prev != 0 && R_R_peak >= 450) //skips first peak because no previous, make sure R-R is at least 500 samples apart to avoid false detection
        {
            beats_per_min = 106800UL / R_R_peak; //sampling rate is 2000Hz, previously seeing 135 at 120bpm so 2000 * 120/135 = 1780 * 60 bpm baseline 
        }
        uint8_t mode = Mode_GetMode(); //get the mode
        if (mode == 1 || mode == 2) //only update BPM in STAT or DUAL mode
        {
            char bpm_str[16]; //store the BPM in a string
            snprintf(bpm_str, sizeof(bpm_str), "BPM: %5u", beats_per_min); //
            LCD_drawString(8, 32, bpm_str, BLACK, WHITE);
        }
    }

    if (adc_value <= 450) {
        over_threshold = 0;
    }
}

void ECGPlotting(uint16_t sample) {

    if (sample < 300 || sample > 450) {
    return;
    }

    static uint8_t count = 0;
    if (count < 26) { 
    count++;
    return;
    }
    count = 0;
    
    
    //plotting the ECG waveform on the LCD using the ecg_history array
    static uint8_t xpos = 3; //starting x position for plotting inside the graph box
    static uint8_t ypos = 10 + 21 + (125 - 21) / 2; //starting y position for plotting inside the graph box (with the 21 pixel offset) (83)
    int16_t next_ypos = 83 - ((int32_t)sample - 512) * 104 /1023; //scaling the sample value to fit inside the graph box (with the 73 pixel offset)
    
    //clamp y limts to the graph box
    if (next_ypos < 40)
    {
        next_ypos = 40; 
    } 
    if (next_ypos > 125) {
        next_ypos = 125; 
    }
    if (xpos >= 119)
    {
        xpos = 3; //wrap around to the left edge of the graph box
        ypos = next_ypos; //reset y position to the current sample value
        // LCD_drawBlock(3, 21, 3, 125, WHITE); //clear old position
    }
    
    LCD_drawBlock(xpos + 1, 40, xpos + 1, 125, WHITE); //clear old position
    
    LCD_drawLine(xpos, ypos, xpos + 1, next_ypos, BLACK); //connect the dots
    
    ypos = next_ypos; //update the y position for the next sample
    xpos++; //inc x position for the next sample
    
}



int ECGDataCollection(uint16_t *sample) {
    
    if (TIFR1 & (1 << OCF1A)) //hit sample time for the ADC
    {
        TIFR1 = (1 << OCF1A); //clear flag for next use
        LCD_BatterySampleTick();
        ADCSRA |= (1 << ADSC); // start conversion
        while (ADCSRA & (1 << ADSC)); //wait for conversion to complete
        uint16_t adc_value = ADC; //adc value stored
        *sample = adc_value; //store the sample value in the provided pointer for heartware.c to use
        //printf("ADC Value: %u\n", adc_value); //print the ADC value to UART for debugging
        
        ecg_history[history_index] = adc_value;
        uint8_t mode = Mode_GetMode();
        if (mode == 0 || mode == 2) { //only plot in QRS or DUAL mode
        ECGPlotting(ecg_history[history_index]); //plotting the ECG waveform on the LCD using the ecg_history array
        }
        history_index++;

        if (history_index >= 250) //history array full
        {
            history_index = 0; //start over
        }
        beatDetection(adc_value);
        return 1; //data collected
    }
    return 0;
}
