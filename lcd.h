#ifndef LCD_H
#define LCD_H

#include <stdint.h>

uint8_t LCD_IsEnabled(void);
void LCD_BatterySampleTick(void);
void LCD_SetStatus(uint8_t status);
uint8_t LCD_GetStatus(void);
void drawMode(void);
void LCD_Init(void);
void LCD_Update(void);

#endif