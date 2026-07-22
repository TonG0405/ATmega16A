#include "i2c_bb.h"
#include <util/delay.h>

/* open-drain gi? l?p: output low = kéo xu?ng, input = nh? (c?n pull-up) */
static inline void SDA_low(void)     { I2C_DDR |= (1<<SDA_PIN); I2C_PORT &= ~(1<<SDA_PIN); }
static inline void SDA_release(void) { I2C_DDR &= ~(1<<SDA_PIN); }
static inline void SCL_low(void)     { I2C_DDR |= (1<<SCL_PIN); I2C_PORT &= ~(1<<SCL_PIN); }
static inline void SCL_release(void) { I2C_DDR &= ~(1<<SCL_PIN); }
static inline uint8_t SDA_read(void) { return (I2C_PINREG & (1<<SDA_PIN)) ? 1 : 0; }

static void i2c_delay(void) { _delay_us(4); } // ~100kHz-ish

void i2c_bb_init(void)
{
	SDA_release();
	SCL_release();
	// N?u mu?n b?t pull-up n?i (không khuy?n ngh?), uncomment:
	// I2C_PORT |= (1<<SDA_PIN) | (1<<SCL_PIN);
}

void i2c_bb_start(void)
{
	SDA_release(); SCL_release(); i2c_delay();
	SDA_low(); i2c_delay();          // SDA 1->0 khi SCL=1
	SCL_low(); i2c_delay();
}

void i2c_bb_stop(void)
{
	SDA_low(); i2c_delay();
	SCL_release(); i2c_delay();
	SDA_release(); i2c_delay();      // SDA 0->1 khi SCL=1
}

bool i2c_bb_write(uint8_t data)
{
	for (uint8_t i=0; i<8; i++)
	{
		if (data & 0x80) SDA_release();
		else SDA_low();

		i2c_delay();
		SCL_release(); i2c_delay();
		SCL_low(); i2c_delay();

		data <<= 1;
	}

	// ACK bit (bit th? 9)
	SDA_release();
	i2c_delay();
	SCL_release(); i2c_delay();
	bool ack = (SDA_read() == 0);
	SCL_low(); i2c_delay();
	return ack;
}
