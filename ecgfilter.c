#define F_CPU 16000000UL

#include <avr/io.h>
#include "ST7735.h"
#include "LCD_GFX.h"
#include <util/delay.h>
#include <stdlib.h>


//variables to track HR
volatile uint16_t R_peak_prev = 0;
volatile uint16_t R_peak_curr = 0;
volatile uint16_t R_R_peak = 0;
volatile uint16_t beats_per_min = 0;
volatile uint16_t sample_recorded = 0;
volatile uint32_t ecg_history[250] = {0}; //empty on startup, size 250
volatile uint8_t history_index = 0; //start of history tracker

void Initialize(void) {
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
    OCR1A = 3999; //16Mhz / 2MHz prescaler /500Hz sample ~ 4000 -> set to 3999


}

void beatDetection(uint16_t adc_value)
{
    sample_recorded++;
    
    if (adc_value > 512) //arbitrary threshold to see R peak
    {
        
        R_peak_prev = R_peak_curr;
        R_peak_curr = sample_recorded;
        R_R_peak = R_peak_curr - R_peak_prev;
        
        if (R_R_peak != 0)
        {
            beats_per_min = 30000 / R_R_peak; 
        }
    }
}

int main(void) {
    Initialize();
    while (1) {
        if (TIFR1 & (1 << OCF1A)) //hit sample time for the ADC
        {
            TIFR1 |= (1 << OCF1A); //clear flag for next use
            ADCSRA |= (1 << ADSC); // start conversion
            while (ADCSRA & (1 << ADSC));
            uint16_t adc_value = ADC; //adc value stored
            ecg_history[history_index] = adc_value;
            history_index++;
            if (history_index >= 250) //history array full
            {
                history_index = 0; //start over
            }
            beatDetection(adc_value);
        }


    }
    return 0;
}