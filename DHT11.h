#ifndef DHT11_H_
#define DHT11_H_

#include "config.h"

bool dht11_read(uint8_t *rh_int, uint8_t *rh_dec, uint8_t *t_int, uint8_t *t_dec);

#endif
