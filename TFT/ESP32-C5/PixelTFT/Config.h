#pragma once
// Pixel OS TFT | ESP32-C5. Edit these GPIO numbers for your board.
#ifndef CONFIG_IDF_TARGET_ESP32C5
#error "Select the matching Arduino board for ESP32-C5"
#endif
namespace cfg {
constexpr char NAME[] = "Pixel404-C5";
constexpr int CLOCK = 10;
constexpr int MOSI_PIN = 8;
constexpr int SELECT_PIN = 6;
constexpr int DC = 4;
constexpr int RESET_PIN = 5;
constexpr int X_AXIS = 1;
constexpr int Y_AXIS = 2;
constexpr int A_PIN = 23;
constexpr int B_PIN = 24;
constexpr int CLICK_PIN = 9;
constexpr int LRC = 0;
constexpr int BCLK = 3;
constexpr int DIN = 7;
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
