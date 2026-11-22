#define F_CPU 16000000UL

#include <xc.h>
#include <stdint.h>
#include <stdio.h>
#include <util/delay.h>
#include "i2c.h"
#include "uart.h"
#include "LCD_GFX.h"

i2c_status_t TMP117_getTemp(float *temp_c)
{
    uint8_t data[2]; //2 bytes of temp data
    i2c_status_t status = i2c_read_burst(0x48, 0x00, data, 2); //read 2 bytes from TMP117 temp register

    if (status == I2C_OK) { //successfully read data from TMP117
        int16_t raw = (int16_t)(((uint16_t)data[0] << 8) | data[1]); //convert the two bytes to a signed 16-bit integer
        *temp_c = raw / 128.0f; //convert to celsius
    }

    return status; //return the temperature reading 
}

int DisplayTemp(void)
{
    float temp; // variable to hold the temperature value
    i2c_status_t status = TMP117_getTemp(&temp); // get the temperature from the TMP117 sensor

    if (status == I2C_OK) { // successfully read temperature
        
        //drawing to the LCD
        LCD_drawString(8, 24, "Temp: ", BLACK, WHITE);
        char temp_str[10]; // buffer to hold the temperature string
        snprintf(temp_str, sizeof(temp_str), "%.2f C", temp); //convert float to string with 2 decimal places
        LCD_drawString(44, 24, temp_str, BLACK, WHITE);
        return 0; // Indicate success
    } else {
        return -1; // Indicate error
    }
}