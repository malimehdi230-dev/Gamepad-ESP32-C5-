#pragma once
#ifdef ESP8266

namespace pad {
bool begin() {
  Serial.println("PIXEL404: USB serial gamepad ready");
  return true;
}
bool online() { return false; } // No link negotiation on a UART.
bool advertise() { return true; }
void send(int x, int y, int mask) { Serial.printf("G404,%d,%d,%d\n", x, y, mask & 127); }
} // namespace pad

#else

#include "Config.h"
#include <BLEDevice.h>
#include <BLEHIDDevice.h>
#include <BLESecurity.h>
namespace pad {
BLEServer *server = nullptr;
BLECharacteristic *report = nullptr;
uint8_t mapBytes[] = {0x05, 0x01, 0x09, 0x05, 0xa1, 0x01, 0x85, 0x01, 0x09, 0x30, 0x09, 0x31,
                      0x15, 0x81, 0x25, 0x7f, 0x75, 0x08, 0x95, 0x02, 0x81, 0x02, 0x05, 0x09,
                      0x19, 0x01, 0x29, 0x07, 0x15, 0x00, 0x25, 0x01, 0x75, 0x01, 0x95, 0x07,
                      0x81, 0x02, 0x75, 0x01, 0x95, 0x01, 0x81, 0x03, 0xc0};
BLEAdvertising *ad = nullptr;
bool advertise() {
  if (!ad)
    return false;
  if (ad->isAdvertising() || server->getConnectedCount())
    return true;
  // Flags, appearance, 16-bit HID service and full name fit in the primary 24 bytes.
  BLEAdvertisementData packet;
  packet.setFlags(0x06);
  packet.setAppearance(HID_GAMEPAD);
  packet.setCompleteServices(BLEUUID(uint16_t(0x1812)));
  packet.setName(cfg::NAME);
  ad->setScanResponse(false);
  bool ok = packet.getPayload().length() <= 31 && ad->setAdvertisementData(packet) && ad->start();
  Serial.printf("%s: %s\n", cfg::NAME, ok ? "advertising BLE HID" : "advertising failed");
  return ok;
}
bool begin() {
  if (!BLEDevice::init(cfg::NAME))
    return false;
  server = BLEDevice::createServer();
  if (!server)
    return false;
  server->advertiseOnDisconnect(true);
  static BLESecurity security;
  security.setAuthenticationMode(true, false, true);
  security.setForceAuthentication(true);
  auto h = new BLEHIDDevice(server);
  report = h->inputReport(1);
  if (!report)
    return false;
  uint8_t empty[3] = {};
  report->setValue(empty, 3);
  h->manufacturer("The404Engineer");
  h->pnp(1, 0, 0x0404, 0x0001);
  h->hidInfo(0, 2);
  h->reportMap(mapBytes, sizeof(mapBytes));
  h->setBatteryLevel(100); // externally powered, fixed HID compatibility field
  h->startServices();
  ad = BLEDevice::getAdvertising();
  return advertise();
}
bool online() { return server && report && server->getConnectedCount() > 0; }
void send(int x, int y, int mask) {
  if (!online())
    return;
  uint8_t msg[3] = {uint8_t(x * 127 / 100), uint8_t(y * 127 / 100), uint8_t(mask & 127)};
  report->setValue(msg, 3);
  report->notify();
}
} // namespace pad

#endif
