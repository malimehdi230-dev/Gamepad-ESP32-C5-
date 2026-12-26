# PIXEL OS · ESP32-C5

**A pocket arcade, a Bluetooth gamepad and a hand-versus-joystick game on one board.** Built for [@The404Engineer](https://www.instagram.com/the404engineer/) with a 128 × 64 OLED, one analog stick and two buttons.

[Download the full project](https://github.com/malimehdi230-dev/Gamepad-ESP32-C5-/archive/refs/heads/main.zip) · [Illustrated build guide](Start-Here.pdf) · [Wiring PDF](Guide/Wiring.pdf) · [Firmware](PixelOS/PixelOS.ino)

| Select on the OLED | What you can do | What you need |
| --- | --- | --- |
| Arcade | Play ten games, pause, retry and save records | Console and power |
| Gamepad | Control a game with two axes and up to seven buttons | Bluetooth LE host with generic HID support |
| Air Duel | Compete against a friend moving a hand in front of a webcam | USB data cable, laptop, camera and [PC app](PC/) |

**Try it without hardware.** Extract the ZIP and open [Play-Preview.html](Play-Preview.html) locally in a desktop browser. GitHub displays the source. Use the arrows to move, Z or Enter for A, X for B and Space for stick click. The offline preview runs the arcade logic in WebAssembly. It resets scores on reload and does not emulate Bluetooth, USB or the camera.

## Build the console

Use an ESP32-C5 Mini development board with USB, a 3.3 V regulator and at least 4 MB flash, a 3.3 V compatible four-pin I²C SSD1306 (128 × 64), a two-axis joystick with SW, two normally open push buttons, a breadboard, jumper wires and a USB data cable.

![Color-coded circuit with joystick, ESP32-C5 Mini, SSD1306 and A/B buttons](Guide/Wiring.png)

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

## Upload with Arduino IDE 2

1. Save your old sketch. Uploading replaces the running firmware. Extract the whole project.
2. Under Preferences, add the [Espressif board index](https://espressif.github.io/arduino-esp32/package_esp32_index.json) to Additional Boards Manager URLs. Install **esp32 by Espressif Systems 3.3.13**. The OLED driver is included. Wire, Preferences and BLE come with the core.
3. Open **PixelOS/PixelOS.ino** with its five headers alongside it. Check [Config.h](PixelOS/Config.h) before flashing.
4. Select **ESP32C5 Dev Module**, your port and the flash settings that match your board. The supplied build uses 4 MB flash, Huge APP (3 MB No OTA), PSRAM disabled and USB CDC On Boot enabled for native USB. For a USB-to-UART bridge, disable CDC On Boot and rebuild.
5. Verify and upload. If stuck at Connecting, hold BOOT, tap RESET and release BOOT when writing starts. After upload, center the stick and tap RESET.
6. Open **Settings → Input Test**. Move both axes and check A, B and S. Hold B to return. Adjust Swap XY, Flip X/Y, Recenter, Dead Zone and Bright as needed.

Advanced users can follow the [CLI build and verification notes](Guide/Development.md) or [prebuilt image instructions](Prebuilt/Readme.txt). Only use the binaries with matching hardware and settings.

## Arcade

Tilt the stick to browse. A selects. B or a stick click pauses. From Pause, A resumes and B returns to the list. Finish a run to save a new record. A retries after game over.

| Game | How to play |
| --- | --- |
| Coil | Steer around your tail and collect flashing pixels. |
| Star Drift | Dodge asteroids in two dimensions. The third hit ends the run. |
| Night Run | Weave between cars. Hold A to boost. |
| Pulse | Move your paddle vertically. Angle the return off the edge and score five first. |
| Shatter | Move horizontally, press A to serve and clear three brick layouts. |
| Orbit Raid | Move and hold A to shoot before the invaders get through. |
| Sky Hop | Tap A to flap through narrow gaps. |
| Dune Dash | A jumps over posts. Hold down to duck under drones. |
| Labyrinth | Find the flashing exit in three timed, procedurally generated mazes. |
| Core Zero | Hold A to fire at the moving boss while dodging its volleys. |

<details><summary>Find the hidden 404 cartridge</summary>

Click the stick four times on Home without moving it. Catch the 4s, avoid the 0s and aim for 404 points.

</details>

## Pair the Bluetooth controller

1. Power the Mini, choose **Gamepad** and release the buttons.
2. In Windows, go to **Settings → Bluetooth & devices → Add device → Bluetooth**. Select **Pixel404**.
3. When the display says LINKED, press Win + R, enter `joy.cpl`, choose the pad and open Properties → Test. Check both axes and each button before starting a game.
4. Hold the stick click for about a second to switch between proportional and digital axes. Hold A + B for about 1.2 seconds to reboot to Home.

The PC receives a generic BLE HID gamepad report. No Python helper is needed here. XInput-only titles may require remapping. USB supplies power. The battery indicator is fixed at 100%.

Buttons 1–3 are A, B and stick click. To enable buttons 4–7, assign EXTRA_X, EXTRA_Y, START_PIN and SELECT_PIN in Config.h to available GPIOs such as 0, 10, 23 and 24. Each switch goes to ground. Rebuild after changes.

## Air Duel · hand vs stick

![Air Duel gameplay with a cyan hand paddle and red joystick paddle](Guide/Air-Duel.png)

1. Install 64-bit Python 3.12 with the Windows launcher. It can coexist with Python 3.14. Check using `py -0p`.
2. Close Serial Monitor, connect USB and select **Air Duel**. Launch [PC/START-WINDOWS.bat](PC/START-WINDOWS.bat) from the extracted folder. Internet access is needed for initial dependencies and the first hand-model download.
3. Choose **3** for a no-hardware preview, **2** for a joystick test without a camera or **1** for a webcam match. Enter only the port number, e.g. 10 for COM10. Reselect Air Duel if opening the port resets the Mini.
4. Show one palm. Press A or Space to serve. Palm height controls the left paddle, stick Y controls the right. First to three wins. R resets and Esc exits. B leaves Air Duel on the Mini.

The OLED shows the score. Camera processing stays local. Three optional LEDs can show the stick player's remaining lives. See page 9 of the [manual](Start-Here.pdf) before enabling them because those pins overlap the extra button example.

## Testing and troubleshooting

The firmware compiled for ESP32-C5 with Arduino-ESP32 3.3.13. Software checks covered the game engine, browser preview, generated mazes, serial loopback, scoring and model inference. **Physical wiring, wireless pairing and live webcam gameplay still need a hardware test.**

- **Blank screen** — check power, pin order, 0x3C or 0x3D and the 128 × 64 SSD1306 controller. Try 100000 Hz in Config.h.
- **Stick drifts** — reset with the stick centered, then increase Dead Zone.
- **Paired but no response** — check joy.cpl, remove stale pairings and test a generic HID game.
- **No scoreboard** — close competing serial programs and confirm the port and USB mode.
- **Camera unavailable** — close other camera apps or try camera 1 using the [manual commands](Guide/Development.md).

[Apache 2.0 license](LICENSE) · [Dependency notices](Guide/Notices/Components.txt)
