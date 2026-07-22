#include "config.h"
#include <util/delay.h>

#include "sh1106.h"
#include "dht11.h"
#include "utils.h"
#include "led.h"

static void oled_alarm_show(bool on)
{
	if (on)
	{
		// Hi?n c?nh báo (ghi kèm kho?ng tr?ng ?? xóa ph?n th?a)
		sh1106_puts(0, 5, "!!! ALARM !!!      ");
		sh1106_puts(0, 6, "TEMP OVER LIMIT    ");
	}
	else
	{
		// Xóa vùng c?nh báo
		sh1106_puts(0, 5, "                 ");
		sh1106_puts(0, 6, "                 ");
	}
}

int main(void)
{
	uint8_t rh_i, rh_d, t_i, t_d;
	char buf2[3];

	// C? c?nh báo: v??t ng??ng 1 l?n thì gi? ON ??n khi reset
	bool alert_latched = false;

	// Pull-up cho chân DHT (t?t nh?t v?n nên có ?i?n tr? kéo lên ngoài 4.7k-10k)
	DHT_PORT |= (1<<DHT_PIN);

	led_init();
	sh1106_init();

	sh1106_puts(0, 0, "DHT11 + SH1106");
	sh1106_puts(0, 2, "TEMP:");
	sh1106_puts(0, 3, "HUM :");

	oled_alarm_show(false);

	while (1)
	{
		bool ok = dht11_read(&rh_i, &rh_d, &t_i, &t_d);

		if (!ok)
		{
			sh1106_puts(0, 1, "DHT11 ERR      ");
			// Không thay ??i alert_latched khi l?i ??c
		}
		else
		{
			sh1106_puts(0, 1, "DHT11 OK       ");

			// TEMP: xxC
			u8_to_2digits(t_i, buf2);
			sh1106_puts(36, 2, buf2);
			sh1106_putc(48, 2, 'C');

			// HUM : xx%
			u8_to_2digits(rh_i, buf2);
			sh1106_puts(36, 3, buf2);
			sh1106_putc(48, 3, '%');

			// ===== B?T C?NH BÁO 1 L?N R?I GI? =====
			if (!alert_latched && (t_i > TEMP_ALERT_C))
			{
				alert_latched = true;
			}
		}

		// LED c?nh báo (gi? sáng liên t?c theo alert_latched)
		led_set_alert(alert_latched);

		// OLED c?nh báo (gi? hi?n liên t?c theo alert_latched)
		oled_alarm_show(alert_latched);

		_delay_ms(1000);
	}
}
