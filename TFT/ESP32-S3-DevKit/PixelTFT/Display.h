#pragma once
#include "Config.h"
#include "Arcade.h"
// No retained framebuffer. Each call renders a stable snapshot into strips.
class Display {
  static constexpr int rows = 20, bytes = 320 * rows * 2;
#ifdef ESP8266
  alignas(4) uint16_t buf[1][320 * rows];
#else
  alignas(4) uint16_t buf[2][320 * rows];
  spi_device_handle_t device = nullptr;
  spi_transaction_t tx[2]{};
  void wait() {
    spi_transaction_t *done = nullptr;
    ESP_ERROR_CHECK(spi_device_get_trans_result(device, &done, portMAX_DELAY));
  }
#endif
  void start(int hz) {
#ifdef ESP8266
    SPI.beginTransaction(SPISettings(hz, MSBFIRST, cfg::MODE3 ? SPI_MODE3 : SPI_MODE0));
#else
    if (!device) {
      spi_device_interface_config_t d = {};
      d.spics_io_num = -1;
      d.mode = cfg::MODE3 ? 3 : 0;
      d.queue_size = 2;
      d.clock_speed_hz = hz;
      d.flags = SPI_DEVICE_HALFDUPLEX | SPI_DEVICE_NO_DUMMY;
      ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &d, &device));
    }
    ESP_ERROR_CHECK(spi_device_acquire_bus(device, portMAX_DELAY));
#endif
    digitalWrite(cfg::SELECT_PIN, LOW);
  }
  void stop() {
    digitalWrite(cfg::SELECT_PIN, HIGH);
#ifdef ESP8266
    SPI.endTransaction();
#else
    spi_device_release_bus(device);
#endif
  }
  void write(const uint8_t *b, int n) {
#ifdef ESP8266
    for (int i = 0; i < n; i++)
      SPI.transfer(b[i]);
#else
    spi_transaction_t q = {};
    q.flags = SPI_TRANS_USE_TXDATA;
    q.length = n * 8;
    memcpy(q.tx_data, b, n);
    ESP_ERROR_CHECK(spi_device_polling_transmit(device, &q));
#endif
  }
  void cmd(uint8_t op, const uint8_t *p = nullptr, int n = 0) {
    digitalWrite(cfg::DC, LOW);
    write(&op, 1);
    digitalWrite(cfg::DC, HIGH);
    if (n)
      write(p, n);
  }

public:
  void begin() {
    pinMode(cfg::SELECT_PIN, OUTPUT);
    digitalWrite(cfg::SELECT_PIN, HIGH);
    pinMode(cfg::DC, OUTPUT);
    digitalWrite(cfg::DC, HIGH);
#ifdef ESP8266
    SPI.begin(); // Reclaim the unused MISO pad for A afterwards.
#else
    spi_bus_config_t b = {};
    b.sclk_io_num = cfg::CLOCK;
    b.mosi_io_num = cfg::MOSI_PIN;
    b.miso_io_num = b.quadwp_io_num = b.quadhd_io_num = -1;
    b.data4_io_num = b.data5_io_num = b.data6_io_num = b.data7_io_num = -1;
    b.max_transfer_sz = bytes;
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &b, SPI_DMA_CH_AUTO));
#endif
    if (cfg::RESET_PIN >= 0) {
      pinMode(cfg::RESET_PIN, OUTPUT);
      digitalWrite(cfg::RESET_PIN, LOW);
      delay(50);
      digitalWrite(cfg::RESET_PIN, HIGH);
    }
    delay(180);
    start(2000000);
    cmd(1);
    stop();
    delay(160);
    start(2000000);
    cmd(0x11);
    stop();
    delay(150);
    uint8_t fmt = 0x55, rot = (cfg::ROTATE_180 ? 0xa0 : 0x60) | (cfg::BGR ? 8 : 0);
    start(2000000);
    cmd(0x3a, &fmt, 1);
    cmd(0x36, &rot, 1);
    cmd(cfg::INVERT ? 0x21 : 0x20);
    cmd(0x13);
    stop();
    delay(20);
    start(2000000);
    cmd(0x29);
    stop();
    delay(100);
#ifndef ESP8266
    ESP_ERROR_CHECK(spi_bus_remove_device(device));
    device = nullptr;
#endif
  }
  template <class Poll> void show(px::Console &os, Poll poll) {
    static const uint8_t xx[] = {0, 0, 1, 63}, yy[] = {0, 0, 0, 239};
    start(cfg::SPI_HZ);
    cmd(0x2a, xx, 4);
    cmd(0x2b, yy, 4);
    cmd(0x2c);
    for (int j = 0; j < 240 / rows; j++) {
#ifdef ESP8266
      int i = 0;
#else
      int i = j % 2;
      if (j >= 2)
        wait();
#endif
      auto p = buf[i];
      os.render({p, j * rows, (j + 1) * rows});
      for (int k = 0; k < rows * 320; k += 2) {
        uint32_t w;
        memcpy(&w, p + k, 4);
        w = ((w & 0xff00ff) << 8) | ((w >> 8) & 0xff00ff);
        memcpy(p + k, &w, 4);
      }
#ifdef ESP8266
      SPI.writeBytes(reinterpret_cast<uint8_t *>(p), bytes);
      yield();
#else
      tx[i].tx_buffer = p;
      tx[i].length = bytes * 8;
      ESP_ERROR_CHECK(spi_device_queue_trans(device, &tx[i], portMAX_DELAY));
#endif
      poll();
    }
#ifndef ESP8266
    wait();
    wait();
#endif
    stop();
  }
};
