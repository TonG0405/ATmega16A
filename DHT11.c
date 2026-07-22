#include "dht11.h"
#include <util/delay.h>

static inline void dht_output(void)   { DHT_DDR |=  (1<<DHT_PIN); }
static inline void dht_input(void)    { DHT_DDR &= ~(1<<DHT_PIN); }
static inline void dht_low(void)      { DHT_PORT &= ~(1<<DHT_PIN); }
static inline void dht_release(void)  { DHT_PORT |=  (1<<DHT_PIN); } // h? tr? pull-up

bool dht11_read(uint8_t *rh_int, uint8_t *rh_dec, uint8_t *t_int, uint8_t *t_dec)
{
	uint8_t data[5] = {0,0,0,0,0};

	// START: kéo xu?ng >=18ms
	dht_output();
	dht_low();
	_delay_ms(20);

	// nh? lên 20-40us
	dht_input();
	dht_release();
	_delay_us(30);

	// Response: low ~80us, high ~80us
	uint16_t timeout = 0;

	while ( (DHT_PINREG & (1<<DHT_PIN)) && timeout < 2000 ) { _delay_us(1); timeout++; }
	if (timeout >= 2000) return false;

	timeout = 0;
	while ( !(DHT_PINREG & (1<<DHT_PIN)) && timeout < 2000 ) { _delay_us(1); timeout++; }
	if (timeout >= 2000) return false;

	timeout = 0;
	while ( (DHT_PINREG & (1<<DHT_PIN)) && timeout < 2000 ) { _delay_us(1); timeout++; }
	if (timeout >= 2000) return false;

	// Read 40 bits
	for (uint8_t i=0; i<40; i++)
	{
		timeout = 0;
		while ( !(DHT_PINREG & (1<<DHT_PIN)) && timeout < 3000 ) { _delay_us(1); timeout++; }
		if (timeout >= 3000) return false;

		_delay_us(30); // sample t?i ~30us ?? phân bi?t 0/1
		uint8_t bit = (DHT_PINREG & (1<<DHT_PIN)) ? 1 : 0;

		data[i/8] <<= 1;
		data[i/8] |= bit;

		timeout = 0;
		while ( (DHT_PINREG & (1<<DHT_PIN)) && timeout < 3000 ) { _delay_us(1); timeout++; }
		if (timeout >= 3000) return false;
	}

	uint8_t sum = data[0] + data[1] + data[2] + data[3];
	if (sum != data[4]) return false;

	*rh_int = data[0];
	*rh_dec = data[1];
	*t_int  = data[2];
	*t_dec  = data[3];
	return true;
}
