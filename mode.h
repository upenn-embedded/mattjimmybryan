#ifndef MODE_H
#define MODE_H

#include <stdint.h>

void Mode_Init(void);
uint8_t Mode_GetMode(void);
void Mode_SetMode(uint8_t mode);
void Mode_Update(void);

#endif