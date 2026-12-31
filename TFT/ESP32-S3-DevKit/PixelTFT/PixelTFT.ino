#include <Arduino.h>
#include "Config.h"
#include "Pad.h"
#include <SPI.h>
#ifdef ESP8266
#include <Wire.h>
#include <EEPROM.h>
#else
#include <Preferences.h>
#include <driver/spi_master.h>
#include <driver/i2s_std.h>
#endif
#include "Display.h"
#include "Effects.h"

px::Console console;
Display display;
#ifndef ESP8266
Preferences prefs;
#endif
int centerAxis[2], buttons, latched;
void sampleKeys() {
  static int raw = 0;
  static uint32_t since[3] = {};
  for (int i = 0; i < 3; i++) {
    int m = 1 << i;
    if (bool(raw & m) != (digitalRead(cfg::KEYS[i]) == LOW)) {
      raw ^= m;
      since[i] = millis();
    }
    if (millis() - since[i] >= 8 && ((buttons ^ raw) & m)) {
      buttons ^= m;
      latched |= buttons & m;
    }
  }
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
  return px::cap(int(int16_t(raw)) * 4095 / 26400, 0, 4095);
#else
  int a = 0;
  for (int j = 0; j < 4; ++j)
    a += analogRead(i ? cfg::Y_AXIS : cfg::X_AXIS);
  return a / 4;
#endif
}

void calibrate() {
  int sum[2] = {};
  for (int i = 0; i < 12; i++)
    for (int j = 0; j < 2; j++)
      sum[j] += sampleAxis(j);
  console.stickFail = false;
  for (int i = 0; i < 2; i++) {
    centerAxis[i] = sum[i] / 12;
    if (centerAxis[i] < 500 || centerAxis[i] > 3595) {
      console.stickFail = true;
      centerAxis[i] = 2048;
    }
  }
}
int axisRead(int i) {
  int v = sampleAxis(i);
  if (v < 0) {
    console.stickFail = true;
    return 0;
  }
  int d = v - centerAxis[i], dead = console.save.dead;
  int amount = px::mag(d) * 100 / (d > 0 ? 4095 - centerAxis[i] : centerAxis[i]);
  return px::sign(d) * px::cap((amount - dead) * 100 / (89 - dead), 0, 100);
}
void linkDuel() {
  static char data[32];
  static unsigned len = 0;
  for (int count = 0; count < 96 && Serial.available(); count++) {
    char ch = Serial.read();
    if (ch == '\n') {
      data[len] = 0;
      len = 0;
      int l, r, h;
      if (sscanf(data, "D,%d,%d,%d", &l, &r, &h) == 3 && unsigned(l) <= 3 && unsigned(r) <= 3 &&
          unsigned(h) < 2) {
        console.left = l;
        console.right = r;
        console.hand = h;
        console.link = 40;
      }
    } else if (len < 31)
      data[len++] = ch;
  }
}
void setup() {
  Serial.begin(115200);
  console.padName = cfg::NAME;
  px::Save s{};
#ifdef ESP8266
  console.serialOnly = true;
  Wire.begin(4, 5);
  Wire.setClock(400000);
  EEPROM.begin(512);
  EEPROM.get(256, s);
#else
  analogReadResolution(12);
  if (prefs.begin("pixel404tft", false) && prefs.getBytesLength("cart") == sizeof(s))
    prefs.getBytes("cart", &s, sizeof(s));
#endif
  if (s.valid())
    console.save = s;
  display.begin();
  for (int pin : cfg::KEYS)
    pinMode(pin, INPUT_PULLUP);
  calibrate();
  sound::begin();
  console.seed ^= micros();
}
void saveProfile() {
#ifdef ESP8266
  EEPROM.put(256, console.save);
  bool ok = EEPROM.commit();
#else
  bool ok = prefs.putBytes("cart", &console.save, sizeof(console.save)) == sizeof(console.save);
#endif
  if (!ok)
    Serial.println("TFT save failed");
  console.dirty = false;
}
void loop() {
  static uint32_t lastTick = 0, lastPaint = 0, checked = 0;
  static bool armed = false;
  sampleKeys();
  auto before = console.screen;
  if (before == px::Duel)
    linkDuel();
  bool padMode = before == px::Controller;
  uint32_t now = millis(), interval = padMode ? 16 : 40;
  if (now - lastTick < interval) {
    delay(1);
    return;
  }
  if (now - lastTick > 160)
    lastTick = now - interval;
  int x = axisRead(0), y = axisRead(1);
  if (console.save.swap) {
    int z = x;
    x = y;
    y = z;
  }
  if (console.save.flipX)
    x = -x;
  if (console.save.flipY)
    y = -y;
  int mask = buttons | latched;
  latched = 0;
  do {
    lastTick += interval;
    console.update({x, y, mask});
    sound::play(console.sfx, console.save.sound);
  } while (console.screen == before && now - lastTick >= interval);
  if (console.recenter) {
    calibrate();
    console.recenter = false;
  }
  if (console.dirty)
    saveProfile();
  if (console.screen == px::Controller) {
    if (!padMode) {
      console.error = !pad::begin();
      armed = false;
      lastTick = checked = millis();
    }
    console.connected = pad::online();
    if (!console.connected && millis() - checked >= 2000) {
      checked = millis();
      console.error = !pad::advertise();
    }
    if (!mask)
      armed = true;
    if (console.padExit) {
      pad::send(0, 0, 0);
      while (buttons & 3) {
        sampleKeys();
        delay(5);
      }
      delay(100);
      ESP.restart();
      return;
    }
    if (armed) {
      if (console.chord > 18)
        pad::send(0, 0, 0);
      else
        pad::send(x, y, mask);
    }
  }
  if (console.screen == px::Duel)
    Serial.printf("P404,%d,%d,%d\n", x, y, mask);
  if (padMode && now - lastPaint < 180)
    return;
  lastPaint = now;
  display.show(console, sampleKeys);
}
