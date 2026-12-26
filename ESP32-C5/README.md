# PIXEL OS 2.0 · ESP32-C5 Mini

**Existing build?** The pin map is unchanged. Open [PixelOS/PixelOS.ino](PixelOS/PixelOS.ino) with its five headers. Select **ESP32C5 Dev Module** with Arduino-ESP32 3.3.13. Follow [upload and Bluetooth setup](../README.md#upload). Keep the same partition layout and leave full flash erase off to retain v1 scores.

Hold the **A button on GPIO6** as you tap RESET, then release A once Gamepad appears. Keep the stick centered during startup. Pair **Pixel404-C5**. BOOT and the joystick click are separate from the A button.

Use an ESP32-C5 Mini development board with USB, a 3.3 V regulator and at least 4 MB flash, a 3.3 V compatible four-pin I²C SSD1306 (128 × 64), a two-axis joystick with SW, two normally open push buttons, a breadboard, jumper wires and a USB data cable.

![Color-coded circuit with joystick, ESP32-C5 Mini, SSD1306 and A/B buttons](../Guide/Wiring.png)

**Disconnect USB before wiring.** Match GPIO numbers to your particular board's labels. The drawing shows logical connections. Mini header layouts vary. Remove any old PalmMirror LED connections first.

| Connection | ESP32-C5 |
| --- | --- |
| OLED and joystick supply | 3V3 and common GND |
| OLED SDA / SCL | GPIO4 / GPIO5 |
| Joystick VRx / VRy | GPIO1 / GPIO2 |
| Joystick SW | GPIO9 |
| Button A | GPIO6 to GND through the switch |
| Button B | GPIO8 to GND through the switch |

Use 3.3 V signals only. The buttons use internal pull-ups. If your display lacks I²C pull-ups, add a 4.7 kΩ resistor from each bus line to 3V3. Keep GPIO13 and GPIO14 available for USB. See [Config.h](PixelOS/Config.h) for remapping and [Espressif's pin table](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c5/api-reference/peripherals/gpio.html) for restrictions.


## Before pairing

1. Boot normally with no buttons held. Open Settings → Input Test. Confirm A, B and S and both axes. Hold B to go back.
2. Select Gamepad or use the A shortcut. The controller also starts if the OLED cannot be found. At 115200 baud look for `Pixel404-C5: advertising BLE HID`.
3. [Pair and test](../README.md#bluetooth). If an old device entry remains, forget it first.

The [prebuilt files](Prebuilt/Readme.txt) target a specific 4 MB board. For other USB interfaces, flash layouts or pins use the sketch. The [original illustrated manual](../Guide/C5-v1-manual.pdf) covers the original physical build. Use the v2 instructions above for firmware paths and pairing.
