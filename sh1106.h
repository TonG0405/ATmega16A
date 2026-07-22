#ifndef SH1106_H_
#define SH1106_H_

#include "config.h"

void sh1106_init(void);
void sh1106_clear(void);

void sh1106_set_pos(uint8_t x, uint8_t page);
void sh1106_putc(uint8_t x, uint8_t page, char ch);
void sh1106_puts(uint8_t x, uint8_t page, const char *s);

#endif
