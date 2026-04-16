
#include "neopixel.h"

static inline void wait_cycles(uint32_t cycles)
{
    uint32_t start = DWT->CYCCNT;
    while ((DWT->CYCCNT - start) < cycles)
    {
        /* Wait until the specified number of cycles has elapsed */
    }
}

static inline void ws2812_send_bit(int bit)
{
    uint32_t start = DWT->CYCCNT;

    WS2812_HIGH(); // Set the pin high to start the bit

    if (bit)
    {
        while ((uint32_t)(DWT->CYCCNT - start) < 118U) {} // Hold high for 700ns for a '1' bit
    }
    else
    {
        while ((uint32_t)(DWT->CYCCNT - start) < 59U) {}  // Hold high for 300ns for a '0' bit
    }

    WS2812_LOW(); // Set the pin low to end the bit

    while ((uint32_t)(DWT->CYCCNT - start) < 210U) {} // Total bit time is 1.25us (1250ns)
}

static void ws2812_send_byte(uint8_t byte)
{
    for (int i = 7; i >= 0; i--)
    {
        ws2812_send_bit((byte >> i) & 0x01); // Send each bit, MSB first
    }
}

void ws2812_send_pixel(uint8_t r, uint8_t g, uint8_t b)
{
    ws2812_send_byte(g); // WS2812 expects GRB order
    ws2812_send_byte(r);
    ws2812_send_byte(b);
}

void ws2812_send_strip(const uint8_t *rgb, uint16_t num_pixels)
{
    for (uint16_t i = 0; i < num_pixels; i++)
    {
        ws2812_send_pixel(rgb[i * 3], rgb[i * 3 + 1], rgb[i * 3 + 2]);
    }
    ws2812_latch();
}

void ws2812_latch(void)
{
    WS2812_LOW();
    wait_cycles(10000U);
}

// h: 0-255 (full hue circle), s: 0-255 (saturation), v: 0-255 (brightness)
void hsv_to_rgb(uint8_t h, uint8_t s, uint8_t v, uint8_t *r, uint8_t *g, uint8_t *b)
{
    if (s == 0) {
        *r = *g = *b = v;
        return;
    }
    uint8_t region    = h / 43;               // 0..5 (six hue sectors, 256/6 ≈ 43)
    uint8_t remainder = (h - region * 43) * 6; // 0..255 within sector
    uint8_t p = (uint8_t)((v * (255U - s)) >> 8);
    uint8_t q = (uint8_t)((v * (255U - ((s * remainder) >> 8))) >> 8);
    uint8_t t = (uint8_t)((v * (255U - ((s * (255U - remainder)) >> 8))) >> 8);
    switch (region) {
        case 0:  *r = v; *g = t; *b = p; break;
        case 1:  *r = q; *g = v; *b = p; break;
        case 2:  *r = p; *g = v; *b = t; break;
        case 3:  *r = p; *g = q; *b = v; break;
        case 4:  *r = t; *g = p; *b = v; break;
        default: *r = v; *g = p; *b = q; break;
    }
}
