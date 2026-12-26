// PIXEL OS 2.0 | The404Engineer
#include <Arduino.h>
#include "Config.h"
#include "Pad.h"
#include "Shell.h"
#ifdef ESP8266
#include <EEPROM.h>
#else
#include <Preferences.h>
#endif
#include <Wire.h>
px::Console os;
#ifndef ESP8266
Preferences store;
#endif
bool hasPanel = false;
bool saved = false;
void loadSettings() {
  px::Save s{};
  bool valid = false;
#ifdef ESP8266
  EEPROM.begin(512);
  EEPROM.get(0, s);
  valid = saved = true;
#else
  saved = store.begin("pixel404", false);
  size_t bytes = saved ? store.getBytesLength("slot") : 0;
  if (bytes == sizeof(s) || bytes == sizeof(s) - sizeof(s.extra))
    valid = store.getBytes("slot", &s, bytes) == bytes;
#endif
  if (valid && s.magic == os.save.magic && unsigned(s.light) < 4 && s.dead >= 10 && s.dead <= 30 &&
      unsigned(s.secret) < 2 && unsigned(s.profile) < 2 && unsigned(s.flipX) < 2 &&
      unsigned(s.flipY) < 2 && unsigned(s.swap) < 2)
    os.save = s;
}
bool saveSettings() {
#ifdef ESP8266
  EEPROM.put(0, os.save);
  return EEPROM.commit();
#else
  return saved && store.putBytes("slot", &os.save, sizeof(os.save)) == sizeof(os.save);
#endif
}
uint8_t address = 0;

int center[2], filtered[2], buttonState = 0;
unsigned lastFrame = 0;
int lastLight = -1;
bool busWrite(uint8_t type, const uint8_t *p, int n) {
  Wire.beginTransmission(address);
  Wire.write(type);
  Wire.write(p, n);
  return Wire.endTransmission() == 0;
}
void contrast() {
  static const uint8_t levels[] = {7, 42, 120, 218};
  uint8_t s[] = {0x81, levels[os.save.light]};
  busWrite(0, s, 2);
  lastLight = os.save.light;
}
bool panel() {
#ifdef ESP8266
  Wire.begin(cfg::SDA_PIN, cfg::SCL_PIN);
  Wire.setClock(cfg::I2C_HZ);
#else
  if (!Wire.begin(cfg::SDA_PIN, cfg::SCL_PIN, cfg::I2C_HZ))
    return false;
#endif
  delay(80);
  for (address = 60; address <= 61; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0)
      break;
  }
  if (address > 61)
    return false;
  const uint8_t cmds[] = {0xae,
                          0xd5,
                          0x80,
                          0xa8,
                          0x3f,
                          0xd3,
                          0,
                          0x40,
                          0x8d,
                          0x14,
                          0x20,
                          0,
                          uint8_t(cfg::ROTATE ? 0xa0 : 0xa1),
                          uint8_t(cfg::ROTATE ? 0xc0 : 0xc8),
                          0xda,
                          0x12,
                          0xd9,
                          0xf1,
                          0xdb,
                          0x40,
                          0xa4,
                          0xa6,
                          0x2e,
                          0xaf};
  return busWrite(0, cmds, sizeof(cmds));
}
void refresh() {
  if (!hasPanel)
    return;
  if (lastLight != os.save.light)
    contrast();
  const uint8_t region[] = {0x21, 0, 127, 0x22, 0, 7};
  busWrite(0, region, 6);
  for (int i = 0; i < 1024; i += 64)
    busWrite(0x40, px::fb + i, 64);
}
int sampleAxis(int i) {
#ifdef ESP8266
  // ADS1115 AIN0/1, single ended, +/-4.096 V, 860 SPS, comparator off.
  Wire.beginTransmission(cfg::ADC);
  Wire.write(uint8_t(1));
  Wire.write(uint8_t(i ? 0xD3 : 0xC3));
  Wire.write(uint8_t(0xE3));
  if (Wire.endTransmission() != 0)
    return -1;
  delay(2);
  Wire.beginTransmission(cfg::ADC);
  Wire.write(uint8_t(0));
  if (Wire.endTransmission() != 0 || Wire.requestFrom(int(cfg::ADC), 2) != 2)
    return -1;
  int raw = Wire.read() << 8;
  raw |= Wire.read();
  return px::clampi(int(int16_t(raw)) * 4095 / 26400, 0, 4095);
#else
  int a = 0;
  for (int j = 0; j < 4; ++j)
    a += analogRead(i ? cfg::Y_AXIS : cfg::X_AXIS);
  return a / 4;
#endif
}
void calibrate() {
  center[0] = center[1] = 0;
  os.noCenter = false;
  for (int j = 0; j < 48; j++) {
    center[0] += sampleAxis(0);
    center[1] += sampleAxis(1);
    delay(2);
  }
  for (int i = 0; i < 2; i++) {
    center[i] /= 48;
    if (center[i] < 600 || center[i] > 3500) {
      os.noCenter = true;
      center[i] = 2048;
    }
    filtered[i] = center[i];
  }
}
int readStick(int i) {
  int a = sampleAxis(i);
  if (a < 0) {
    os.noCenter = true;
    return 0;
  }
  filtered[i] = (filtered[i] + a) / 2;
  int diff = filtered[i] - center[i];
  int percent = px::mag(diff) * 100 / (diff > 0 ? 4095 - center[i] : center[i]);
  return px::signum(diff) *
         px::clampi((percent - os.save.dead) * 100 / (88 - os.save.dead), 0, 100);
}
void pollKeys() {
  static uint32_t changed[7] = {};
  static int raw = 0;
  for (int i = 0; i < 7; i++) {
    int pin = cfg::KEYS[i];
    if (pin < 0)
      continue;
    int mask = 1 << i;
    int val = digitalRead(pin) == LOW ? mask : 0;
    if ((raw & mask) != val) {
      raw ^= mask;
      changed[i] = millis();
    }
    if (millis() - changed[i] >= 9)
      buttonState = (buttonState & ~mask) | val;
  }
}
void serialScore() {
  static char buf[30];
  static unsigned n = 0;
  for (int i = 0; i < 96 && Serial.available(); i++) {
    char b = Serial.read();
    if (b == '\n') {
      buf[n] = 0;
      int l, r, t;
      if (os.screen == px::DUEL && sscanf(buf, "D,%d,%d,%d", &l, &r, &t) == 3 && unsigned(l) <= 3 &&
          unsigned(r) <= 3 && unsigned(t) <= 1) {
        os.left = l;
        os.right = r;
        os.hand = t;
        os.link = 30;
      }
      n = 0;
    } else if (n < sizeof(buf) - 1)
      buf[n++] = b;
  }
}
void startPad() {
  px::clear();
  px::mid(20, "PIXEL404", 2);
  px::mid(46, px::linkMode);
  refresh();
  os.bleError = !pad::begin();
  if (os.bleError)
    Serial.println("PIXEL404: controller failed to start");
}
void setup() {
  Serial.begin(115200);
  for (int pin : cfg::KEYS)
    if (pin >= 0)
      pinMode(pin, INPUT_PULLUP);
  for (int pin : cfg::LIVES)
    if (pin >= 0) {
      pinMode(pin, OUTPUT);
      digitalWrite(pin, LOW);
    }
  loadSettings();
#ifndef ESP8266
  analogReadResolution(12);
#endif
  hasPanel = panel();
  calibrate();
  px::seed ^= micros();
  if (!hasPanel)
    Serial.println("PIXEL404: no OLED, starting Gamepad");
  if (!hasPanel || (digitalRead(cfg::A_PIN) == LOW && digitalRead(cfg::B_PIN) == HIGH)) {
    os.go(px::PAD);
    startPad();
  }
}
void loop() {
  pollKeys();
  serialScore();
  if (uint32_t(micros() - lastFrame) < 33333) {
    delay(1);
    return;
  }
  lastFrame = micros();
  int x = readStick(0), y = readStick(1);
  os.rawX = filtered[0];
  os.rawY = filtered[1];
  if (os.save.swap) {
    int q = x;
    x = y;
    y = q;
  }
  if (os.save.flipX)
    x = -x;
  if (os.save.flipY)
    y = -y;
  auto before = os.screen;
  os.connected = pad::online();
  static uint32_t checked = 0;
  if (before == px::PAD && !os.connected && millis() - checked >= 2000) {
    checked = millis();
    os.bleError = !pad::advertise();
  }
  os.next({x, y, buttonState, 0});
  if (os.recenter) {
    os.recenter = false;
    calibrate();
  }
  if (os.dirty) {
    if (!saveSettings())
      Serial.println("PIXEL404: save failed");
    os.dirty = false;
  }
  if (before != px::PAD && os.screen == px::PAD) {
    startPad();
    return;
  }
  if (before == px::PAD && os.screen != px::PAD) {
    pad::send(0, 0, 0);
    // Wait for release so the exit chord cannot trigger the boot shortcut.
    while (digitalRead(cfg::A_PIN) == LOW || digitalRead(cfg::B_PIN) == LOW)
      delay(10);
    delay(120);
    ESP.restart();
    return;
  }
  if (os.screen == px::PAD && os.armed) {
    if (os.save.profile) {
      x = px::mag(x) > 36 ? px::signum(x) * 100 : 0;
      y = px::mag(y) > 36 ? px::signum(y) * 100 : 0;
    }
    if ((buttonState & 3) == 3 && os.hold > 25)
      pad::send(0, 0, 0);
    else
      pad::send(x, y, buttonState);
  }
  if (os.screen == px::DUEL)
    Serial.printf("P404,%d,%d,%d\n", x, y, buttonState);
  for (int i = 0; i < 3; i++)
    if (cfg::LIVES[i] >= 0)
      digitalWrite(cfg::LIVES[i], os.screen == px::DUEL && os.link && i < 3 - os.left);
  refresh();
}
