// orion SU5 firmware: screen add-on demo + UART log. Written by Claude (AI).
#include <stdio.h>
#include "pico/stdlib.h"
#include "board_pins.h"
#include "lcd.h"

int main(void) {
    stdio_uart_init_full(uart0, 115200, PIN_UART_TX, -1);
    printf("orion SU5 boot\n");

    lcd_init();

    const uint16_t bars[] = {
        RGB565(255, 0, 0), RGB565(0, 255, 0), RGB565(0, 0, 255),
        RGB565(255, 255, 0), RGB565(0, 255, 255), RGB565(255, 0, 255),
    };
    int bw = LCD_W / 6;
    for (int i = 0; i < 6; i++)
        lcd_fill_rect(i * bw, 0, bw, LCD_H / 4, bars[i]);

    int s = LCD_W >= 240 ? 3 : 2;
    int y = LCD_H / 4 + 16;
    lcd_text(8, y, "ORION SU5", s, 0xFFFF, 0);
    lcd_text(8, y + 12 * s, "RP2350", s, RGB565(0, 200, 255), 0);

    absolute_time_t next = get_absolute_time();
    for (unsigned t = 0;; t++) {
        char line[24];
        snprintf(line, sizeof line, "UP %02u:%02u:%02u", t / 3600 % 100, t / 60 % 60, t % 60);
        lcd_text(8, y + 28 * s, line, 2, RGB565(0, 255, 120), 0);
        printf("%s\n", line);
        next = delayed_by_ms(next, 1000);
        sleep_until(next);
    }
}
