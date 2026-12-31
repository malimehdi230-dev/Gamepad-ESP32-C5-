# PIXEL OS 3.0 · TFT setup

[Games and controls](../README.md#tft-edition) · [Wiring](#wiring) · [Upload](#upload) · [Troubleshooting](#troubleshooting) · [Developer notes](#developer-notes)

Use the **2.8″ ST7789 SPI display** in landscape orientation. Its 240 × 320 panel becomes a 320 × 240 playfield. The driver sends RGB565 pixels to the entire panel. The 4:3 image needs no scaling, SD card or touch controller. Other controllers can share the same red PCB and pin labels. Check your working driver before choosing this firmware.

Each board directory includes a self-contained **PixelTFT** sketch with five games, Gamepad, Air Duel and Setup, plus a **Prebuilt** folder with flash images and SHA-256 checksums.

## Wiring

Disconnect power first. The values below are **GPIO numbers**. Check the header and any onboard peripherals against your specific board. Use common ground and 3.3 V logic. Power the joystick from 3V3. Wire each button and the stick switch between its GPIO and GND. The inputs use internal pull-ups.

| Signal | [C5 Mini](ESP32-C5/PixelTFT/Config.h) | [S3](ESP32-S3/PixelTFT/Config.h) | [S3 DevKit](ESP32-S3-DevKit/PixelTFT/Config.h) | [NodeMCU](ESP8266/PixelTFT/Config.h) |
| --- | --- | --- | --- | --- |
| TFT SCK | 10 | 12 | 12 | 14 · D5 |
| TFT SDI / MOSI | 8 | 11 | 11 | 13 · D7 |
| TFT CS | 6 | 10 | 10 | 15 · D8 |
| TFT DC | 4 | 8 | 13 | 16 · D0 |
| TFT RESET | 5 | 9 | 14 | RST, see below |
| Joystick VRx / VRy | 1 / 2 | 1 / 2 | 1 / 2 | ADS1115 A0 / A1 |
| Joystick SW | 9 | 6 | 6 | 2 · D4 |
| A button | 23 | 4 | 4 | 12 · D6 |
| B button | 24 | 5 | 5 | 0 · D3 |
| Amp LRC / WS | 0 | 7 | 15 | — |
| Amp BCLK | 3 | 13 | 16 | — |
| Amp DIN | 7 | 14 | 17 | — |

**TFT power and data.** Keep the supply and backlight wiring that worked on your module. For a new build check the module's rated VCC and LED current limiting. Use a regulated supply and connect TFT GND to board GND. Leave **SDO / MISO**, the touch header and SD connections disconnected. Connect SDI on the main TFT header. A lit backlight alone does not confirm SPI communication.

**C5 migration.** Keep the ST7789 animation sketch's SCK, SDI, CS, DC and RESET pins. Remove SDO from GPIO9 before connecting the joystick switch. Move MAX98357A LRC from GPIO2 to **GPIO0** so VRy can use GPIO2. When migrating from the OLED gamepad, move A and B from 6 and 8 to **23 and 24**. Check that your Mini exposes these pins. Remap missing pins in Config.h before building. Keep native USB pins free. See the [C5 pin table](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c5/api-reference/peripherals/gpio.html).

**S3 choice.** Both builds use an ESP32-S3. The first assumes a native USB connection. The DevKit profile uses the USB-to-UART port, different display DC and RESET pins, different audio pins and a separate BLE name. Choose by wiring and USB connection. Check flash and PSRAM settings for your exact module.

**ESP8266.** Power the ADS1115 at 3.3 V, wire ADDR to GND for 0x48, SDA to GPIO4 (D2), SCL to GPIO5 (D1) and the two joystick axes to A0 and A1 on the converter. Use I²C pull-ups to 3.3 V. RESET on the TFT can share the board's 3.3 V RST line if compatible, or use a 10 kΩ pull-up to 3V3 on TFT RESET. Firmware sends a software reset. Leave SDO disconnected so GPIO12 can read A. Release B and the stick while booting. GPIO0 and GPIO2 must be high and GPIO15 low during reset. Check for a pull-up on TFT CS if startup fails. Use a NodeMCU with the usual boot resistors. There is no I²S sound or BLE in this build.

**Optional sound on ESP32.** Connect a MAX98357A breakout as shown, with VIN from a suitable regulated 5 V supply and GND shared with the ESP. Connect a passive 4 or 8 Ω, 3 W speaker across the amplifier's + and − terminals. Keep both speaker wires isolated from GND. Leave GAIN and SD open on a breakout with default enable and gain bias. Start with low volume. Choose Sound 0–4 in Setup. For a build without an amplifier, the pins can remain open. Set LRC to −1 and rebuild to release the audio peripheral.

## Upload

1. Extract the [repository ZIP](https://github.com/malimehdi230-dev/Gamepad-ESP32/archive/refs/heads/main.zip). In Arduino IDE 2, add the [ESP32](https://espressif.github.io/arduino-esp32/package_esp32_index.json) or [ESP8266](https://arduino.esp8266.com/stable/package_esp8266com_index.json) index under Preferences → Additional Boards Manager URLs. Install the matching core from Boards Manager. All drivers are in the sketch or core.
2. Open the sketch in the matching folder with its headers. Review **Config.h**. On ESP32 the reference settings are **4 MB flash, Huge APP (3 MB No OTA), PSRAM disabled**. Set the correct flash size and mode for your module. Back up important flash data before changing layouts.
3. Choose the settings in the table, select your USB port, verify and upload. Leave full erase off. If an ESP32 waits at Connecting, hold BOOT, tap RESET and release BOOT when writing begins. Release the controls and center the joystick during startup.

| Sketch | Board selection | Core version | Reference setting |
| --- | --- | --- | --- |
| [C5](ESP32-C5/PixelTFT/PixelTFT.ino) | ESP32C5 Dev Module | Espressif 3.3.12 | USB CDC On Boot enabled |
| [S3](ESP32-S3/PixelTFT/PixelTFT.ino) | ESP32S3 Dev Module | Espressif 3.3.12 | USB CDC On Boot enabled |
| [S3 DevKit](ESP32-S3-DevKit/PixelTFT/PixelTFT.ino) | ESP32S3 Dev Module | Espressif 3.3.12 | USB CDC On Boot disabled |
| [ESP8266](ESP8266/PixelTFT/PixelTFT.ino) | NodeMCU 1.0 (ESP-12E Module) | ESP8266 Community 3.1.2 | 160 MHz, 4 MB flash with 2 MB FS |

### First run

- **Arcade** opens with a moving preview. Tilt left or right to choose a game, then tap A for its controls and A again to play. Click the stick to pause. A resumes or retries. B leaves a paused or completed run.
- **Setup** shows live stick movement. Use up/down to choose a setting and left/right or A to change it. Try Swap XY and Flip X/Y first. If the stick drifts, center it, select Recenter with A and increase Dead Zone if needed. B saves and exits. Calibration also runs on every boot.
- **Expert** starts with two health points instead of four. Expect tighter race and puzzle clocks and more frequent boss fire. Records are shared across difficulty levels and saved when a run ends in victory or defeat. Quitting early discards the run. TFT settings and records are separate from the OLED edition.
- **Gamepad** on ESP32 starts BLE HID advertising. Release the buttons, then pair Pixel404-C5, Pixel404-S3 or Pixel404-DK. Remove stale pairings if necessary. On Windows, run `joy.cpl` to test both axes and the three buttons. Hold A+B until the bar fills, then release to reboot into Arcade.
- **Gamepad** on ESP8266 sends G404 packets at 115200 baud over USB serial. Close Serial Monitor. From the repository root on Windows, install pyserial with `py -3.12 -m pip install pyserial` and run `py -3.12 PC/serial_pad.py COM10` using your port. Reselect Gamepad if opening the port resets the board. This prints keys for testing. Add `--play` to send keyboard input to the focused application. Press Esc to stop play mode.
- **Air Duel** uses the existing [Windows launcher](../PC/START-WINDOWS.bat) with Python 3.12 x64. Close Serial Monitor, open Air Duel and choose option 2 to test the joystick or 1 for webcam play. Enter the COM number. If USB resets the board, reopen Air Duel. The PC runs the match and the TFT shows scores and hand detection. Press A to serve, B to exit. First-time setup downloads dependencies and the hand model.

## Troubleshooting

| Symptom | First checks |
| --- | --- |
| White screen | Verify ST7789, CS, DC, RESET, SCK and SDI. Copy the SPI mode of your working sketch. If needed set MODE3 to true in Config.h and recompile. |
| Stripes or intermittent image | Shorten SPI leads and reduce SPI_HZ from 40000000 to 20000000. A lower clock reduces maximum frame rate. |
| Red and blue reversed | Toggle BGR. For negative colors toggle INVERT. For upside-down graphics toggle ROTATE_180. |
| CHECK AXES or drift | Center the stick and reset. Check 3V3, ground and both analog wires. On NodeMCU verify the ADS1115 address and pull-ups. |
| Reboots when sound starts | Disconnect power, check amplifier and speaker wiring, and verify supply capacity. Try Sound 0 or test without the amplifier. |
| BLE device missing | Open Gamepad and check the name on the TFT. Disconnect other hosts. Check serial logs at 115200 for advertising errors. |

## Prebuilt images

Use Arduino IDE for a first build or a custom pin layout. Prebuilt images assume the pin map above. They target 4 MB boards, with QIO 80 MHz, Huge APP and no PSRAM on ESP32, and the 4 MB / 2 MB FS NodeMCU layout on ESP8266. Back up data before flashing. Installing the full image replaces the application and can replace the bootloader and partition table. For a custom layout, secure boot or encrypted flash, use your board's own build and installation process.

The files in each Prebuilt folder go together. Check SHA256SUMS.txt before flashing. In that directory, `sha256sum -c SHA256SUMS.txt` checks all the files on Linux. On Windows, `Get-FileHash .\PixelTFT.ino.bin` gives the application hash in PowerShell.

| Profile | esptool chip | Bootloader | Partitions | boot_app0 | Application |
| --- | --- | --- | --- | --- | --- |
| [C5](ESP32-C5/Prebuilt/) | esp32c5 | 0x2000 | 0x8000 | 0xe000 | 0x10000 |
| [S3](ESP32-S3/Prebuilt/) | esp32s3 | 0x0 | 0x8000 | 0xe000 | 0x10000 |
| [S3 DevKit](ESP32-S3-DevKit/Prebuilt/) | esp32s3 | 0x0 | 0x8000 | 0xe000 | 0x10000 |
| [ESP8266](ESP8266/Prebuilt/) | esp8266 | included | — | — | 0x0 |

For esptool 5.3.1 use the matching folder's **flash_args** for filenames and addresses. The ESP32 application must go at 0x10000. For example, on a matching C5 in Windows Command Prompt, change COM10 to your own port and verify the chip and flash size before the final command.

```bat
py -3.12 -m pip install esptool==5.3.1
py -3.12 -m esptool --chip esp32c5 --port COM10 flash-id
py -3.12 -m esptool --chip esp32c5 --port COM10 write-flash 0x2000 PixelTFT.ino.bootloader.bin 0x8000 PixelTFT.ino.partitions.bin 0xe000 boot_app0.bin 0x10000 PixelTFT.ino.bin
```

## Developer notes

The game simulation advances in 40 ms steps and can catch up before drawing another frame. **25 frames per second is a target.** Transferring a full RGB565 frame takes at least 30.72 ms over ideal 40 MHz SPI. The ESP32 driver overlaps drawing and SPI DMA using two 320 × 20 strips, 25,600 bytes total. ESP8266 reuses one 12,800-byte strip and yields between transfers. Performance depends on the board and SPI wiring. Controller mode refreshes its screen less frequently to prioritize input.

The standard build uses Arduino CLI 1.6.1 with [Arduino-ESP32 3.3.12](https://github.com/espressif/arduino-esp32/tree/3.3.12) or [ESP8266 Arduino 3.1.2](https://github.com/esp8266/Arduino/tree/3.1.2). Run the matching command from the repository root with the board core installed.

```sh
arduino-cli compile --fqbn esp32:esp32:esp32c5:PartitionScheme=huge_app,CDCOnBoot=cdc --export-binaries TFT/ESP32-C5/PixelTFT
arduino-cli compile --fqbn esp32:esp32:esp32s3:PartitionScheme=huge_app,CDCOnBoot=cdc --export-binaries TFT/ESP32-S3/PixelTFT
arduino-cli compile --fqbn esp32:esp32:esp32s3:PartitionScheme=huge_app,CDCOnBoot=default --export-binaries TFT/ESP32-S3-DevKit/PixelTFT
arduino-cli compile --fqbn esp8266:esp8266:nodemcuv2:xtal=160 --export-binaries TFT/ESP8266/PixelTFT
```

- The [C5 sketch](ESP32-C5/PixelTFT/) is the source for common code. [sync.py](tools/sync.py) copies it into the other sketches and **regenerates all four Config.h files**. Make shared pin changes in the generator. Users customizing just one sketch can edit that sketch without running the generator.
- Run `sh TFT/tests/run.sh` on a C++17 host. Tests cover navigation, pause, record updates, 60,000 randomized updates, strip versus full-frame pixels, 720 generated circuits and 12 scripted Standard wins across the four action games. The puzzle test uses each board's generated solution to check connectivity and rotations.
- Rebuild [Play.html](Play.html) with `python -m pip install ziglang==0.13.0` and `python TFT/tools/preview.py`. The preview compiles the C++ game code to embedded WebAssembly. The touch and keyboard paths bypass the physical ADC. Enable audio in portrait or on desktop before rotating to landscape.
- Software validation includes all four Arduino builds and Chromium keyboard and touch simulations. Physical performance, pin availability, BLE pairing, sound and PC integration still need testing on your hardware.

See the [project license](../LICENSE) and [component notices](../Guide/Notices/). The TFT edition uses the ESP32 core version specified above, including its SPI, I²S, Preferences and BLE support, or the ESP8266 core with SPI, Wire and EEPROM. Use the build commands above to relink with a modified core.
