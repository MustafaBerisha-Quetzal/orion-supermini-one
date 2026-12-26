#pragma once
#include <stdint.h>

// Pick the controller on your screen add-on (set with cmake -DLCD=ST7735)
#if defined(LCD_ST7735)
#define LCD_W 128
#define LCD_H 160
#else   // ST7789
#define LCD_W 240
#define LCD_H 240
#endif
#define LCD_X_OFFSET 0   // adjust if the picture is shifted
#define LCD_Y_OFFSET 0

#define RGB565(r, g, b) ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

void lcd_init(void);
void lcd_backlight(uint8_t percent);
void lcd_fill_rect(int x, int y, int w, int h, uint16_t color);
void lcd_text(int x, int y, const char *s, int scale, uint16_t fg, uint16_t bg);
