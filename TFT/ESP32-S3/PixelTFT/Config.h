#pragma once
// Pixel OS TFT | ESP32-S3. Edit these GPIO numbers for your board.
#ifndef CONFIG_IDF_TARGET_ESP32S3
#error "Select the matching Arduino board for ESP32-S3"
#endif
namespace cfg {
constexpr char NAME[] = "Pixel404-S3";
constexpr int CLOCK = 12;
constexpr int MOSI_PIN = 11;
constexpr int SELECT_PIN = 10;
constexpr int DC = 8;
constexpr int RESET_PIN = 9;
constexpr int X_AXIS = 1;
constexpr int Y_AXIS = 2;
constexpr int A_PIN = 4;
constexpr int B_PIN = 5;
constexpr int CLICK_PIN = 6;
constexpr int LRC = 7;
constexpr int BCLK = 13;
constexpr int DIN = 14;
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
