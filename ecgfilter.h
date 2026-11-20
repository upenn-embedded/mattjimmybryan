#ifndef ECGFILTER_H
#define ECGFILTER_H

#include <stdint.h>

extern volatile uint16_t beats_per_min;
void ECG_Init(void);
int ECGDataCollection(uint16_t *sample);

#endif