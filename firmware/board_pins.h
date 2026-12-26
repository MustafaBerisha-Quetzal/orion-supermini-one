// Pin map taken from the "orion SU5" schematic V1.0. Written by Claude (AI).
#pragma once
#define PIN_UART_TX 0   // header U2 pin 3 ("GP1" net is GPIO0)
#define PIN_RST     3   // TP3
#define PIN_DC      4   // TP2
#define PIN_CS      5   // TP1
#define PIN_CLK     6   // TP8
#define PIN_BL      7   // TP4
#define PIN_DIN     8   // TP7  (screen data in = MCU out)
// TP5 = 3V3, TP6 = GND
