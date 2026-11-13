/*
 * LCD_GFX.c
 *
 * Created: 9/20/2021 6:54:25 PM
 *  Author: You
 */ 

#include "LCD_GFX.h"
#include "ST7735.h"
#include <stdlib.h>

/******************************************************************************
* Local Functions
******************************************************************************/



/******************************************************************************
* Global Functions
******************************************************************************/

/**************************************************************************//**
* @fn			uint16_t rgb565(uint8_t red, uint8_t green, uint8_t blue)
* @brief		Convert RGB888 value to RGB565 16-bit color data
* @note
*****************************************************************************/
uint16_t rgb565(uint8_t red, uint8_t green, uint8_t blue)
{
	return ((((31*(red+4))/255)<<11) | (((63*(green+2))/255)<<5) | ((31*(blue+4))/255));
}

/**************************************************************************//**
* @fn			void LCD_drawPixel(uint8_t x, uint8_t y, uint16_t color)
* @brief		Draw a single pixel of 16-bit rgb565 color to the x & y coordinate
* @note
*****************************************************************************/
void LCD_drawPixel(uint8_t x, uint8_t y, uint16_t color) {
	LCD_setAddr(x,y,x,y);
	SPI_ControllerTx_16bit(color);
}

/**************************************************************************//**
* @fn			void LCD_drawChar(uint8_t x, uint8_t y, uint16_t character, uint16_t fColor, uint16_t bColor)
* @brief		Draw a character starting at the point with foreground and background colors
* @note
*****************************************************************************/
void LCD_drawChar(uint8_t x, uint8_t y, uint16_t character, uint16_t fColor, uint16_t bColor){
	uint16_t row = character - 0x20;		//Determine row of ASCII table starting at space
	int i, j;
	if ((LCD_WIDTH-x>7)&&(LCD_HEIGHT-y>7)){
		for(i=0;i<5;i++){
			uint8_t pixels = ASCII[row][i]; //Go through the list of pixels
			for(j=0;j<8;j++){
				if ((pixels>>j)&1==1){
					LCD_drawPixel(x+i,y+j,fColor);
				}
				else {
					LCD_drawPixel(x+i,y+j,bColor);
				}
			}
		}
	}
}


/******************************************************************************
* LAB 4 TO DO. COMPLETE THE FUNCTIONS BELOW.
* You are free to create and add any additional files, libraries, and/or
*  helper function. All code must be authentically yours.
******************************************************************************/

/**************************************************************************//**
* @fn			void LCD_drawCircle(uint8_t x0, uint8_t y0, uint8_t radius,uint16_t color)
* @brief		Draw a colored circle of set radius at coordinates
* @note
*****************************************************************************/
void LCD_drawCircle(uint8_t x0, uint8_t y0, uint8_t radius,uint16_t color)
{
	// Fill this out
    short x = 0;
    short y = radius;
    short d = 1 - radius;

    while (x <= y) {
        LCD_drawPixel(x0 + x, y0 + y, color);
        LCD_drawPixel(x0 - x, y0 + y, color);
        LCD_drawPixel(x0 + x, y0 - y, color);
        LCD_drawPixel(x0 - x, y0 - y, color);

        LCD_drawPixel(x0 + y, y0 + x, color);
        LCD_drawPixel(x0 - y, y0 + x, color);
        LCD_drawPixel(x0 + y, y0 - x, color);
        LCD_drawPixel(x0 - y, y0 - x, color);

        x = x + 1;

        if (d < 0) {
            d = d + 2*x + 1;
        } else {
            y = y - 1;
            d = d + 2*(x - y) + 1;
        }
    }
}

void LCD_drawSolidCircle(uint8_t x0, uint8_t y0, uint8_t radius, uint16_t color) {
    for (uint16_t x_pos = 0; x_pos <= 2 * radius; ++x_pos) {
        for (uint16_t y_pos = 0; y_pos <= 2 * radius; ++y_pos){
            uint16_t x_length;
            if (x_pos >= radius) {
                x_length = x_pos - radius;
            } else {
                x_length = radius - x_pos;
            }

            uint16_t y_length;
            if (y_pos >= radius) {
                y_length = y_pos - radius;
            } else {
                y_length = radius - y_pos;
            }

            if ((x_length * x_length) + (y_length * y_length) <= (radius * radius)) {
                LCD_drawPixel(x0 + x_pos - radius, y0 + y_pos - radius, color);
            }
        }
    }
}




/**************************************************************************//**
* @fn			void LCD_drawLine(short x0,short y0,short x1,short y1,uint16_t c)
* @brief		Draw a line from and to a point with a color
* @note
*****************************************************************************/
void LCD_drawLine(short x0,short y0,short x1,short y1,uint16_t c)
{
	// Fill this out
    short dx = abs(x1 - x0);
    short dy = abs(y1 - y0);
    short sx = 0;
    short sy = 0;
    short e2 = 0;

    if (x0 < x1) {sx = 1;}
    else {sx = -1;}

    if (y0 < y1) {sy = 1;}
    else {sy = -1;}
    short error = dx - dy;

    while (1) {
        LCD_drawPixel(x0, y0, c);
        if (x0 == x1 && y0 == y1) {
            break;
        }
        e2 = 2 * error;
        if (e2 > -dy) {
            error = error - dy;
            x0 = x0 + sx;
        }
        if (e2 < dx) {
            error = error + dx;
            y0 = y0 + sy;
        }
    }
}



/**************************************************************************//**
* @fn			void LCD_drawBlock(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,uint16_t color)
* @brief		Draw a colored block at coordinates
* @note
*****************************************************************************/
void LCD_drawBlock(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,uint16_t color)
{
	// Fill this out
    LCD_setAddr(x0, y0, x1, y1);
    for (uint8_t row = y0; row <= y1; row++) {
        for (uint8_t col = x0; col <= x1; col++) {
            // Send one pixel's color
            SPI_ControllerTx_16bit(color);
        }
    }
}

/**************************************************************************//**
* @fn			void LCD_setScreen(uint16_t color)
* @brief		Draw the entire screen to a color
* @note
*****************************************************************************/
void LCD_setScreen(uint16_t color) 
{
	// Fill this out
    LCD_setAddr(0, 0, LCD_WIDTH - 1, LCD_HEIGHT - 1);
    for (uint8_t row = 0; row < LCD_HEIGHT; row++) {
        for (uint8_t col = 0; col < LCD_WIDTH; col++) {
            // Send one pixel's color
            SPI_ControllerTx_16bit(color);
        }
    }
}

/**************************************************************************//**
* @fn			void LCD_drawString(uint8_t x, uint8_t y, char* str, uint16_t fg, uint16_t bg)
* @brief		Draw a string starting at the point with foreground and background colors
* @note
*****************************************************************************/
void LCD_drawString(uint8_t x, uint8_t y, char* str, uint16_t fg, uint16_t bg)
{
	// Fill this out
    while (*str != '\0') {
        LCD_drawChar(x, y, *str, fg, bg);
        x += 6;
        str++;
    }
}