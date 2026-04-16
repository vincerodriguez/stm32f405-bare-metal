
#ifndef NEOPIXEL_H
#define NEOPIXEL_H

#include "stm32f4xx.h"
#include <stdint.h>

#define WS2812_PORT GPIOC
#define WS2812_PIN  0U

#define WS2812_HIGH() (WS2812_PORT->BSRR = (1U << WS2812_PIN))
#define WS2812_LOW()  (WS2812_PORT->BSRR = (1U << (WS2812_PIN + 16U)))

void ws2812_send_pixel(uint8_t r, uint8_t g, uint8_t b);
void ws2812_send_strip(const uint8_t *rgb, uint16_t num_pixels);
void ws2812_latch(void);
void hsv_to_rgb(uint8_t h, uint8_t s, uint8_t v, uint8_t *r, uint8_t *g, uint8_t *b);

#endif /* NEOPIXEL_H */
