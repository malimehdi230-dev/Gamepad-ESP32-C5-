# PIXEL OS 2.0 · ESP32-S3

This build targets an ESP32-S3 development board with a DevKitC-style pinout. Check your module's schematic, particularly on boards with built-in peripherals. Use [Config.h](PixelOS/Config.h) for changes. GPIO19 and GPIO20 are left free for native USB.

| Part | Connection |
| --- | --- |
| SSD1306 128 × 64 I²C | SDA GPIO8, SCL GPIO9 |
| Joystick | VRx GPIO1, VRy GPIO2, SW GPIO6 |
| Button A | GPIO4 to GND when pressed |
| Button B | GPIO5 to GND when pressed |
| Power | 3V3 to both modules, common GND |

Disconnect power before wiring. Use a 3.3 V compatible screen at 0x3C or 0x3D. Pull SDA and SCL up to 3V3 through 4.7 kΩ each if the module lacks pull-ups. Switches use the internal pull-ups. The sketch expects a spring-centered joystick.

1. Open [PixelOS/PixelOS.ino](PixelOS/PixelOS.ino) and select **ESP32S3 Dev Module**, Espressif core 3.3.13. Follow [upload settings](../README.md#upload). On a board with two USB connectors, use the native USB port for CDC or disable CDC On Boot for a UART bridge.
2. Boot centered and check Settings → Input Test. Flip, swap or recenter axes as needed. Hold B to return.
3. Select Gamepad or hold A on GPIO4 while tapping RESET. Release A and [pair Pixel404-S3](../README.md#bluetooth).
4. For up to four more buttons, wire switches to GND and assign the free GPIOs in Config.h. Avoid reusing the same GPIOs for optional score LEDs.

[Matching binaries](Prebuilt/Readme.txt) · [Espressif GPIO reference](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/gpio.html)
