#pragma once
namespace pad {
bool begin() {
  Serial.println("PIXEL404: USB serial gamepad ready");
  return true;
}
bool online() { return false; } // No link negotiation on a UART.
bool advertise() { return true; }
void send(int x, int y, int mask) { Serial.printf("G404,%d,%d,%d\n", x, y, mask & 127); }
} // namespace pad
