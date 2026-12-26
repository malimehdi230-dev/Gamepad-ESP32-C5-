#pragma once
#ifndef ESP8266
#error "Select NodeMCU 1.0 ESP-12E or use the matching ESP32 directory"
#endif
namespace cfg {
// NodeMCU v1.0 numbers are GPIOs. Use ADS1115 on the display bus.
constexpr int SDA_PIN = 4, SCL_PIN = 5, A_PIN = 12, B_PIN = 13, CLICK_PIN = 14;
constexpr unsigned char ADC = 0x48;
constexpr int KEYS[] = {A_PIN, B_PIN, CLICK_PIN, -1, -1, -1, -1};
constexpr int LIVES[] = {-1, -1, -1};
constexpr bool ROTATE = false;
constexpr unsigned I2C_HZ = 400000;
} // namespace cfg
