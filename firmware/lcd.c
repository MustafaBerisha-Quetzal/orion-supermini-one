// Small SPI TFT driver (ST7789 / ST7735). Written by Claude (AI).
#include "lcd.h"
#include "board_pins.h"
#include "font5x7.h"
#include "pico/stdlib.h"
#include "hardware/pio.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"
#include "spi_tx.pio.h"

#define SPI_HZ 15000000   // conservative for wires/pogo pins; raise if stable

static PIO pio = pio0;
static uint sm;

static void spi_wait_idle(void) {
    uint32_t stall = 1u << (PIO_FDEBUG_TXSTALL_LSB + sm);
    pio->fdebug = stall;
    while (!(pio->fdebug & stall)) tight_loop_contents();
}

static inline void spi_put(uint8_t b) {
    pio_sm_put_blocking(pio, sm, (uint32_t)b << 24);
}

static void cmd(uint8_t c, const uint8_t *data, int n) {
    gpio_put(PIN_CS, 0);
    gpio_put(PIN_DC, 0);
    spi_put(c);
    spi_wait_idle();
    gpio_put(PIN_DC, 1);
    for (int i = 0; i < n; i++) spi_put(data[i]);
    spi_wait_idle();
    gpio_put(PIN_CS, 1);
}

void lcd_backlight(uint8_t percent) {
    if (percent > 100) percent = 100;
    pwm_set_gpio_level(PIN_BL, percent * 10);
}

void lcd_init(void) {
    const uint outs[] = {PIN_CS, PIN_DC, PIN_RST};
    for (int i = 0; i < 3; i++) {
        gpio_init(outs[i]);
        gpio_put(outs[i], 1);
        gpio_set_dir(outs[i], GPIO_OUT);
    }

    gpio_set_function(PIN_BL, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(PIN_BL);
    pwm_set_clkdiv(slice, 150.f);
    pwm_set_wrap(slice, 999);
    lcd_backlight(0);
    pwm_set_enabled(slice, true);

    sm = pio_claim_unused_sm(pio, true);
    uint off = pio_add_program(pio, &spi_tx_program);
    spi_tx_init(pio, sm, off, PIN_DIN, PIN_CLK, (float)clock_get_hz(clk_sys) / (2.f * SPI_HZ));

    sleep_ms(10);
    gpio_put(PIN_RST, 0); sleep_ms(20);
    gpio_put(PIN_RST, 1); sleep_ms(150);

    cmd(0x01, NULL, 0); sleep_ms(150);                 // software reset
    cmd(0x11, NULL, 0); sleep_ms(150);                 // sleep out
    cmd(0x3A, (const uint8_t[]){0x05}, 1);             // 16-bit colour
    cmd(0x36, (const uint8_t[]){0x00}, 1);             // orientation
#ifndef LCD_ST7735
    cmd(0x21, NULL, 0);                                // inversion on (IPS ST7789)
#endif
    cmd(0x13, NULL, 0);                                // normal mode
    lcd_fill_rect(0, 0, LCD_W, LCD_H, 0);
    cmd(0x29, NULL, 0); sleep_ms(50);                  // display on
    lcd_backlight(80);
}

void lcd_fill_rect(int x, int y, int w, int h, uint16_t color) {
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > LCD_W) w = LCD_W - x;
    if (y + h > LCD_H) h = LCD_H - y;
    if (w <= 0 || h <= 0) return;

    int x0 = x + LCD_X_OFFSET, x1 = x0 + w - 1;
    int y0 = y + LCD_Y_OFFSET, y1 = y0 + h - 1;
    cmd(0x2A, (const uint8_t[]){x0 >> 8, x0 & 0xFF, x1 >> 8, x1 & 0xFF}, 4);
    cmd(0x2B, (const uint8_t[]){y0 >> 8, y0 & 0xFF, y1 >> 8, y1 & 0xFF}, 4);

    gpio_put(PIN_CS, 0);
    gpio_put(PIN_DC, 0);
    spi_put(0x2C);
    spi_wait_idle();
    gpio_put(PIN_DC, 1);
    for (int i = 0; i < w * h; i++) {
        spi_put(color >> 8);
        spi_put(color & 0xFF);
    }
    spi_wait_idle();
    gpio_put(PIN_CS, 1);
}

void lcd_text(int x, int y, const char *s, int scale, uint16_t fg, uint16_t bg) {
    for (; *s; s++, x += 6 * scale) {
        const uint8_t *g = font_glyph(*s);
        for (int col = 0; col < 6; col++)
            for (int row = 0; row < 8; row++) {
                int on = col < 5 && (g[col] >> row & 1);
                lcd_fill_rect(x + col * scale, y + row * scale, scale, scale, on ? fg : bg);
            }
    }
}
