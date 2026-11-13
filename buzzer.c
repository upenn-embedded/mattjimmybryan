#define F_CPU 16000000UL

#include <avr/io.h>
#include <stdint.h>

volatile uint8_t BPM = 101;

void Initialize(void)
{
    DDRD |= (1 << PD3);       // PD3 is buzzer pin
    PORTD &= ~(1 << PD3);    

    TCCR2B = 0;               // stop timer 2
    TIMSK2 = 0;               // disable interrupts
    TCNT2 = 0;

    TCCR2A = (1 << WGM21) | (1 << WGM20); 
    OCR2A = 77;               // 200 Hz freq
    OCR2B = 38;               // 50% duty cycle

    // Fast PWM with OCR2A as TOP, prescaler = 1024
    TCCR2B = (1 << WGM22) | (1 << CS22) | (1 << CS21) | (1 << CS20);
}

void updateBuzzer(uint8_t bpm)
{
    if (bpm <= 60 && bpm > 0) { //200hz
        OCR2A = 77;
        OCR2B = 38;
    } else if (bpm >= 100 && bpm > 0) { // 400hz
        OCR2A = 38;
        OCR2B = 19;
    } else {
        TCCR2A &= ~(1 << COM2B1);  // disconnect
        return;
    }

    TCCR2A |= (1 << COM2B1);       // turn on
}

int main(void)
{
    Initialize();

    while (1) {
        updateBuzzer(BPM);
    }
}