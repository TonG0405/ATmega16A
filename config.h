#ifndef CONFIG_H_
#define CONFIG_H_

#define F_CPU 8000000UL

#include <avr/io.h>
#include <stdint.h>
#include <stdbool.h>

/* ===== DHT11 pin (DATA on PD2) ===== */
#define DHT_PIN         PD2
#define DHT_PORT        PORTD
#define DHT_DDR         DDRD
#define DHT_PINREG      PIND

/* ===== I2C bit-bang pins ===== */
#define I2C_PORT        PORTC
#define I2C_DDR         DDRC
#define I2C_PINREG      PINC
#define SDA_PIN         PC1
#define SCL_PIN         PC0

/* ===== OLED ===== */
#define OLED_ADDR       0x3C

/* ===== Temperature alert ===== */
#define TEMP_ALERT_C    20
#define TEMP_CLEAR_C    19
#define LED_ACTIVE_LOW  1
/* ===== LEDs on PORTD PD0..PD7 (but PD2 reserved for DHT) ===== */
#define LED_PORT        PORTD
#define LED_DDR         DDRD
#define LED_MASK_NO_DHT (uint8_t)(0xFFu & (uint8_t)~(1u<<DHT_PIN))  // PD0..PD7 tr? PD2

#endif
