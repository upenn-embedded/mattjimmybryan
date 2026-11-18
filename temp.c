#define F_CPU 16000000UL

#include <xc.h>
#include <stdint.h>
#include <stdio.h>
#include <util/delay.h>
#include "i2c.h"
#include "uart.h"

static i2c_status_t TMP117_getTemp(float *temp_c)
{
    uint8_t data[2];
    i2c_status_t status = i2c_read_burst(0x48, 0x00, data, 2);

    if (status == I2C_OK) {
        int16_t raw = (int16_t)(((uint16_t)data[0] << 8) | data[1]);
        *temp_c = raw / 128.0f;
    }

    return status;
}

int main(void)
{
    uart_init();
    i2c_init(F_CPU, 100000UL);

    while (1) {
        float temp;
        i2c_status_t status = TMP117_getTemp(&temp);

        if (status == I2C_OK) {
            printf("Temp: %.2f C\r\n", temp);
        } else {
            printf("I2C read failed, status = %d\r\n", (int)status);
        }

        _delay_ms(100);
    }
}