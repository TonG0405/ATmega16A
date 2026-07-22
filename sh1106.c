#include "sh1106.h"
#include "i2c_bb.h"
#include "font5x7.h"
#include <util/delay.h>
#include <avr/pgmspace.h>

#define OLED_CTRL_CMD   0x00
#define OLED_CTRL_DATA  0x40

static void oled_cmd(uint8_t cmd)
{
	i2c_bb_start();
	i2c_bb_write((OLED_ADDR<<1) | 0);
	i2c_bb_write(OLED_CTRL_CMD);
	i2c_bb_write(cmd);
	i2c_bb_stop();
}

static void oled_data(uint8_t data)
{
	i2c_bb_start();
	i2c_bb_write((OLED_ADDR<<1) | 0);
	i2c_bb_write(OLED_CTRL_DATA);
	i2c_bb_write(data);
	i2c_bb_stop();
}

static void oled_data_burst(const uint8_t *buf, uint16_t n)
{
	i2c_bb_start();
	i2c_bb_write((OLED_ADDR<<1) | 0);
	i2c_bb_write(OLED_CTRL_DATA);
	for (uint16_t i=0; i<n; i++) i2c_bb_write(buf[i]);
	i2c_bb_stop();
}

void sh1106_set_pos(uint8_t x, uint8_t page)
{
	// SH1106 th??ng l?ch 2 c?t
	uint8_t col = x + 2;

	oled_cmd(0xB0 | (page & 0x0F));
	oled_cmd(0x00 | (col & 0x0F));
	oled_cmd(0x10 | ((col >> 4) & 0x0F));
}

void sh1106_clear(void)
{
	uint8_t zeros[16];
	for (uint8_t i=0; i<16; i++) zeros[i] = 0x00;

	for (uint8_t page=0; page<8; page++)
	{
		sh1106_set_pos(0, page);
		for (uint8_t c=0; c<8; c++) // 8*16 = 128 bytes
		oled_data_burst(zeros, 16);
	}
}

void sh1106_init(void)
{
	i2c_bb_init();
	_delay_ms(50);

	oled_cmd(0xAE);                 // display OFF
	oled_cmd(0xD5); oled_cmd(0x80); // clock
	oled_cmd(0xA8); oled_cmd(0x3F); // multiplex 1/64
	oled_cmd(0xD3); oled_cmd(0x00); // display offset
	oled_cmd(0x40);                 // start line 0
	oled_cmd(0xAD); oled_cmd(0x8B); // DC-DC ON
	oled_cmd(0xA1);                 // segment remap
	oled_cmd(0xC8);                 // COM scan dir
	oled_cmd(0xDA); oled_cmd(0x12); // COM pins
	oled_cmd(0x81); oled_cmd(0x7F); // contrast
	oled_cmd(0xD9); oled_cmd(0x22); // pre-charge
	oled_cmd(0xDB); oled_cmd(0x35); // VCOM
	oled_cmd(0xA4);                 // resume RAM
	oled_cmd(0xA6);                 // normal
	oled_cmd(0xAF);                 // display ON

	sh1106_clear();
}

void sh1106_putc(uint8_t x, uint8_t page, char ch)
{
	if (ch < 32 || ch > 127) ch = '?';
	uint8_t idx = (uint8_t)ch - 32;

	sh1106_set_pos(x, page);
	for (uint8_t i=0; i<5; i++)
	{
		uint8_t col = pgm_read_byte(&font5x7[idx][i]);
		oled_data(col);
	}
	oled_data(0x00); // 1 c?t tr?ng
}

void sh1106_puts(uint8_t x, uint8_t page, const char *s)
{
	while (*s)
	{
		sh1106_putc(x, page, *s++);
		x += 6;
		if (x > 122) break;
	}
}
