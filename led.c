#include "led.h"

void led_init(void)
{
	// Output cho t?t c? LED tr? PD2 (DHT)
	LED_DDR |= LED_MASK_NO_DHT;

	#if LED_ACTIVE_LOW
	// active-low: mu?n T?T thì kéo lên 1
	LED_PORT |= LED_MASK_NO_DHT;
	#else
	// active-high: mu?n T?T thì kéo xu?ng 0
	LED_PORT &= (uint8_t)~LED_MASK_NO_DHT;
	#endif
}

void led_set_alert(bool on)
{
	#if LED_ACTIVE_LOW
	if (on)
	{
		// active-low: b?t = kéo xu?ng 0
		LED_PORT &= (uint8_t)~LED_MASK_NO_DHT;
	}
	else
	{
		// t?t = kéo lên 1
		LED_PORT |= LED_MASK_NO_DHT;
	}
	#else
	if (on)
	{
		// active-high: b?t = 1
		LED_PORT |= LED_MASK_NO_DHT;
	}
	else
	{
		// t?t = 0
		LED_PORT &= (uint8_t)~LED_MASK_NO_DHT;
	}
	#endif
}
