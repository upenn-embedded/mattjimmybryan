#define F_CPU 16000000UL

#include <avr/io.h>
#include "ST7735.h"
#include "LCD_GFX.h"
#include <util/delay.h>
#include <stdlib.h>
#include "uart.h"
#include <stdio.h>
#include "ecgfilter.h"
#include "mode.h"


//variables to track HR
volatile uint16_t R_peak_prev = 0;
volatile uint16_t R_peak_curr = 0;
volatile uint16_t R_R_peak = 0;
volatile uint16_t beats_per_min = 0;
volatile uint16_t sample_recorded = 0;
volatile uint16_t ecg_history[250] = {0}; //empty on startup, size 250
volatile uint8_t history_index = 0; //start of history tracker

void ECG_Init(void) {
    //setup for ADC (matt code from lab 3 - theramin)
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

    //ADCSRA |= (1 << ADATE); //autotrigger ADC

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
    OCR1A = 999; //16Mhz / 2MHz prescaler /500Hz sample ~ 4000 -> set to 3999


}

void beatDetection(uint16_t adc_value)
{
    sample_recorded++;
    static uint8_t over_threshold = 0;
    
    if (adc_value > 500 && !over_threshold) //arbitrary threshold to see R peak
    {
        over_threshold = 1;

        R_peak_prev = R_peak_curr;
        R_peak_curr = sample_recorded;
        R_R_peak = R_peak_curr - R_peak_prev;
        
        if (R_peak_prev != 0 && R_R_peak >= 500)
        {
            beats_per_min = 106800UL / R_R_peak; //sampling rate is 2000Hz, previously seeing 135 at 120bpm so 2000 * 120/135 = 1780 * 60 bpm baseline 
            //printf("BPM: %u\r\n", beats_per_min);
        }
        uint8_t mode = Mode_GetMode();
        if (mode == 1 || mode == 2) //only update BPM in STAT or DUAL mode
        {
            char bpm_str[16];
            snprintf(bpm_str, sizeof(bpm_str), "BPM: %5u", beats_per_min);
            LCD_drawString(8, 32, bpm_str, BLACK, WHITE);
        }
    }

    if (adc_value <= 500) {
        over_threshold = 0;
    }
}

void ECGPlotting(uint16_t sample) {
    static uint8_t count = 0;
    if (count < 2) { 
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
    // uart_init();
    // ECG_Init();
    
    if (TIFR1 & (1 << OCF1A)) //hit sample time for the ADC
    {
        TIFR1 = (1 << OCF1A); //clear flag for next use
        ADCSRA |= (1 << ADSC); // start conversion
        while (ADCSRA & (1 << ADSC));
        uint16_t adc_value = ADC; //adc value stored
        *sample = adc_value; //store the sample value in the provided pointer for heartware.c to use
        //printf("%u\r\n", adc_value); //printing ADC to test ECG noise
        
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