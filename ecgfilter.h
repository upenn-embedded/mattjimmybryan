#ifndef ECGFILTER_H
#define ECGFILTER_H

#include <stdint.h>

void ECG_Init(void);
int ECGDataCollection(uint16_t *sample);

#endif