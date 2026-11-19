#ifndef TEMP_H
#define TEMP_H

#include <stdint.h>
#include "i2c.h"

i2c_status_t TMP117_getTemp(float *temp_c);
int DisplayTemp(void);


#endif