#ifndef LED_H_
#define LED_H_

#include "config.h"
#include <stdbool.h>

void led_init(void);
void led_set_alert(bool on);

#endif
