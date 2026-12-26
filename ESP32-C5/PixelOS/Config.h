#pragma once
// The404Engineer | PIXEL OS v2.0
// Logical GPIO numbers. Match the silkscreen and schematic of your own Mini.
#if !defined(CONFIG_IDF_TARGET_ESP32C5)
#error "Choose ESP32C5 Dev Module or use the matching board directory"
#endif
namespace cfg {
constexpr char NAME[] = "Pixel404-C5";
constexpr int SDA_PIN = 4, SCL_PIN = 5, X_AXIS = 1, Y_AXIS = 2;
constexpr int A_PIN = 6, B_PIN = 8, CLICK_PIN = 9;
// Leave these at -1 if you have only two face buttons. Enable individually.
// Suggested if available: X=0, Y=10, START=23, SELECT=24.
constexpr int EXTRA_X = -1, EXTRA_Y = -1, START_PIN = -1, SELECT_PIN = -1;
// Optional remaining-round lights for Air Duel, each with 330 ohms to an LED.
// Example: {10,23,24}. Never share pins with buttons. First light = one life.
constexpr int LIVES[3] = {-1, -1, -1};
constexpr int KEYS[] = {A_PIN, B_PIN, CLICK_PIN, EXTRA_X, EXTRA_Y, START_PIN, SELECT_PIN};
constexpr int PINS[] = {SDA_PIN, SCL_PIN, X_AXIS,    Y_AXIS,     A_PIN,    B_PIN,    CLICK_PIN,
                        EXTRA_X, EXTRA_Y, START_PIN, SELECT_PIN, LIVES[0], LIVES[1], LIVES[2]};
constexpr bool valid() {
  for (int i = 0; i < 14; i++) {
    int n = PINS[i];
    if (i >= 7 && n == -1)
      continue;
    if (n < 0 || n > 28 || n == 13 || n == 14 || (n >= 16 && n <= 22) || (n >= 26))
      return false;
    for (int j = 0; j < i; j++)
      if (n == PINS[j])
        return false;
  }
  return X_AXIS >= 1 && X_AXIS <= 6 && Y_AXIS >= 1 && Y_AXIS <= 6;
}
static_assert(valid(), "Check Config.h for duplicated, reserved, or non-ADC pins");
constexpr bool ROTATE = false;
constexpr unsigned I2C_HZ = 400000;
} // namespace cfg
