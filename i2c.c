#include <avr/io.h>
#include "i2c.h"

#define TWI_ENABLE (1u << TWEN0)
#define TWI_DONE   (1u << TWINT0)

static uint8_t transfer(uint8_t command)
{
    TWCR0 = TWI_DONE | TWI_ENABLE | command;
    while (!(TWCR0 & TWI_DONE)) {}
    return TWSR0 & 0xF8;
}

void i2c_init(uint32_t cpu_freq, uint32_t scl_freq)
{
    TWSR0 = 0;
    TWBR0 = (uint8_t)((cpu_freq / scl_freq - 16UL) / 2UL);
    TWCR0 = TWI_ENABLE;
}

static i2c_status_t check_status(uint8_t actual, uint8_t expected)
{
    if (actual == expected) return I2C_OK;
    switch (actual) {
        case 0x20:
        case 0x48:
            return I2C_ERROR_ADDR_NACK;
        case 0x30: return I2C_ERROR_DATA_NACK;
        case 0x38: return I2C_ERROR_ARBITRATION;
        default:   return I2C_ERROR_START;
    }
}

i2c_status_t i2c_read_burst(uint8_t address, uint8_t reg,
                            uint8_t *data, uint8_t length)
{
    if (!data || !length || address > 0x7F) return I2C_ERROR_START;

    i2c_status_t status = check_status(transfer(1u << TWSTA0), 0x08);
    if (status != I2C_OK) goto finish;
    TWDR0 = (uint8_t)(address << 1);
    status = check_status(transfer(0), 0x18);
    if (status != I2C_OK) goto finish;
    TWDR0 = reg;
    status = check_status(transfer(0), 0x28);
    if (status != I2C_OK) goto finish;

    status = check_status(transfer(1u << TWSTA0), 0x10);
    if (status != I2C_OK) goto finish;
    TWDR0 = (uint8_t)((address << 1) | I2C_READ);
    status = check_status(transfer(0), 0x40);
    if (status != I2C_OK) goto finish;

    for (uint8_t i = 0; i < length; ++i) {
        uint8_t more = i + 1 < length;
        status = check_status(transfer(more ? (1u << TWEA0) : 0),
                              more ? 0x50 : 0x58);
        if (status != I2C_OK) break;
        data[i] = TWDR0;
    }

finish:
    if (status != I2C_ERROR_ARBITRATION) {
        TWCR0 = TWI_DONE | TWI_ENABLE | (1u << TWSTO0);
        while (TWCR0 & (1u << TWSTO0)) {}
    }
    return status;
}

