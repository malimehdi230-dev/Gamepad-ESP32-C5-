#pragma once
// Pixel OS TFT | ESP8266. Edit these GPIO numbers for your board.
#ifndef ESP8266
#error "Select the matching Arduino board for ESP8266"
#endif
namespace cfg {
constexpr char NAME[] = "Pixel404-66";
constexpr int CLOCK = 14;
constexpr int MOSI_PIN = 13;
constexpr int SELECT_PIN = 15;
constexpr int DC = 16;
constexpr int RESET_PIN = -1;
constexpr int X_AXIS = -1;
constexpr int Y_AXIS = -1;
constexpr int A_PIN = 12;
constexpr int B_PIN = 0;
constexpr int CLICK_PIN = 2;
constexpr int LRC = -1;
constexpr int BCLK = -1;
constexpr int DIN = -1;
constexpr unsigned SPI_HZ = 40000000;
constexpr bool MODE3 = false;
constexpr bool INVERT = true;
constexpr bool BGR = false;
constexpr bool ROTATE_180 = false;
constexpr unsigned char ADC = 0x48;
constexpr int KEYS[] = {A_PIN, B_PIN, CLICK_PIN};
constexpr int PINS[] = {CLOCK, MOSI_PIN, SELECT_PIN, DC, RESET_PIN, X_AXIS, Y_AXIS, A_PIN, B_PIN, CLICK_PIN, LRC, BCLK, DIN};
constexpr bool uniquePins() {
  for (int i=0; i<13; ++i) for (int j=0; j<i; ++j)
    if (PINS[i]>=0 && PINS[i]==PINS[j]) return false;
  return true;
}
static_assert(uniquePins(), "GPIO conflict in Config.h");
}
