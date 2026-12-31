#pragma once
// Short, synthesized effects. No filesystem access or blocking writes in play.
#ifdef ESP8266
namespace sound {
void begin() {}
void play(int, int) {}
} // namespace sound
#else
#include <atomic>
namespace sound {
i2s_chan_handle_t port = nullptr;
std::atomic<int> event{0};
void play(int type, int level) {
  if (type && level && port)
    event.store(level * 8 + type);
}
void synth(void *) {
  int16_t buf[256] = {};
  int remaining = 0, id = 0, gain = 0, duration = 1;
  unsigned phase = 0, noise = 404;
  for (;;) {
    int next = event.exchange(0);
    if (next && (!(remaining > 320 && next % 8 == 1))) {
      id = next % 8;
      gain = next / 8;
      phase = 0;
      remaining = duration = id == 1   ? 420
                             : id == 2 ? 1050
                             : id == 3 ? 2200
                             : id == 4 ? 2800
                                       : 5200;
    }
    for (int j = 0; j < 128; j++) {
      int v = 0;
      if (remaining > 0) {
        int age = duration - remaining;
        unsigned hz = id == 1   ? 1100 - age * 2
                      : id == 2 ? 480 + age
                      : id == 3 ? 180 + age / 2
                      : id == 4 ? 80 + remaining / 12
                                : 460 + age / 4;
        phase += hz * 65536 / 16000;
        noise = noise * 1664525u + 1013904223u;
        v = px::wave(phase >> 8, 1800);
        if (id == 4)
          v += int(noise >> 20) - 2048;
        v = v * gain * px::lo(remaining, age * 12) / duration;
        --remaining;
      }
      buf[j * 2] = buf[j * 2 + 1] = v;
    }
    size_t n = 0;
    if (i2s_channel_write(port, buf, sizeof(buf), &n, 100) != ESP_OK) {
      vTaskDelete(nullptr);
      return;
    }
  }
}
void begin() {
  if (cfg::LRC < 0 || cfg::BCLK < 0 || cfg::DIN < 0)
    return;
  i2s_chan_config_t ch = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
  ch.dma_desc_num = 4;
  ch.dma_frame_num = 128;
  ch.auto_clear_after_cb = true;
  if (i2s_new_channel(&ch, &port, nullptr) != ESP_OK)
    return;
  i2s_std_config_t c = {};
  c.clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(16000);
  c.slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO);
  c.gpio_cfg.mclk = c.gpio_cfg.din = I2S_GPIO_UNUSED;
  c.gpio_cfg.bclk = gpio_num_t(cfg::BCLK);
  c.gpio_cfg.ws = gpio_num_t(cfg::LRC);
  c.gpio_cfg.dout = gpio_num_t(cfg::DIN);
  if (i2s_channel_init_std_mode(port, &c) == ESP_OK && i2s_channel_enable(port) == ESP_OK) {
    if (xTaskCreate(synth, "sfx", 3072, nullptr, 3, nullptr) == pdPASS)
      return;
    i2s_channel_disable(port);
  }
  i2s_del_channel(port);
  port = nullptr;
}
} // namespace sound
#endif
