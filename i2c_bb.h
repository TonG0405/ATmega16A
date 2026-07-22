#ifndef I2C_BB_H_
#define I2C_BB_H_

#include "config.h"

void i2c_bb_init(void);
void i2c_bb_start(void);
void i2c_bb_stop(void);
bool i2c_bb_write(uint8_t data);

#endif
