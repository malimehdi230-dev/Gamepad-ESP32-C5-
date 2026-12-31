# PIXEL OS · The404Engineer

Turn a joystick, two buttons and an ESP board into a pocket arcade. Choose your display before wiring anything.

| Display | Firmware | Start here |
| --- | --- | --- |
| **2.8″ ST7789 SPI TFT** | **3.0** · 320 × 240 landscape · 5 full-color games | [Wiring and upload](TFT/README.md) · [Offline preview](TFT/Play.html) |
| SSD1306 I²C OLED | 2.0 · 128 × 64 monochrome · 13 games + secret | [Original OLED guide](#oled-edition) · [Offline preview](Play-Preview.html) |

[Download the project ZIP](https://github.com/malimehdi230-dev/Gamepad-ESP32/archive/refs/heads/main.zip) · [@The404Engineer](https://www.instagram.com/the404engineer/)

## TFT edition

![Pixel OS launcher with Apex Run, Starlance, Mossfall, Prism Grid and Cinder Keep](TFT/Arcade.png)

*Scenes rendered from the game code at native resolution. The montage includes a staged boss encounter.*

**One upload gives you all five games.** Scroll through live scenes, check your best scores and open a short controls card before each run. Choose Standard or Expert, tune the joystick in Setup and connect a MAX98357A for optional sound effects on ESP32.

| Game | Your objective | Controls |
| --- | --- | --- |
| **Apex Run** | Beat three sector clocks on a winding coastal road. Skim traffic to build a combo and collect blue orbs for fuel. | Steer left or right, hold A for nitro, B to brake. |
| **Starlance** | Fight through three flagships. Break formations for upgrades and time your shield to clear barrages. | Fly in two dimensions, hold A to fire, tap B for a shield. |
| **Mossfall** | Cross four forests with moving ledges, enemies and checkpoints. Stomp enemies or dash through them. | Move sideways, hold A to jump higher, B to dash. |
| **Prism Grid** | Light every tile from the gold star. Six randomized circuits grow from 3 × 3 to 6 × 6. | Select a tile, A rotates clockwise, B counterclockwise. |
| **Cinder Keep** | Survive seven chambers. Choose between upgrading your weapon and restoring health after each fight. | Move freely, hold A for aimed shots, B to dash. |

### Choose your TFT build

| Board | Sketch folder | Compiled files | Controller |
| --- | --- | --- | --- |
| ESP32-C5 Mini | [PixelTFT](TFT/ESP32-C5/PixelTFT/) | [C5 images](TFT/ESP32-C5/Prebuilt/) | BLE · Pixel404-C5 |
| ESP32-S3 | [PixelTFT](TFT/ESP32-S3/PixelTFT/) | [S3 images](TFT/ESP32-S3/Prebuilt/) | BLE · Pixel404-S3 |
| ESP32-S3 DevKit | [PixelTFT](TFT/ESP32-S3-DevKit/PixelTFT/) | [DevKit images](TFT/ESP32-S3-DevKit/Prebuilt/) | BLE · Pixel404-DK |
| ESP8266 NodeMCU | [PixelTFT](TFT/ESP8266/PixelTFT/) | [NodeMCU image](TFT/ESP8266/Prebuilt/) | USB serial · ADS1115 required · silent |

1. Extract the ZIP. For a quick trial, open **TFT/Play.html** locally in a browser. GitHub shows the source. Use touch controls or the arrow keys, Z or Enter for A, X for B and Space for stick click. Scores reset on reload. The preview runs the game engine with simulated inputs and sound. Bluetooth, serial and joystick calibration require hardware.
2. Check the [TFT pin table](TFT/README.md#wiring) and upload **PixelTFT.ino** with all its headers. The S3 builds have different wiring and USB defaults. The original top-level board folders below are for OLEDs.
3. Center the stick during startup. Left and right browse games. Up and down switch between **Arcade**, **Gamepad**, **Air Duel** and **Setup**. Press A twice to see instructions and start. Click the stick to pause. From Pause or Results, A resumes or retries and B returns to the menu.

**Build status** · All four targets compile. Software tests cover menu navigation, full runs, generated puzzles and rendering. Physical frame rates, panel colors, audio, Bluetooth and wiring still need device testing. See [setup, troubleshooting and tests](TFT/README.md).

---

## OLED edition

### PIXEL OS 2.0 · SSD1306

**13 arcade games, a secret cartridge and a webcam duel** on a pocket console with a joystick, two buttons and a 128 × 64 SSD1306. Switch to Gamepad to play on your computer.

[Download project ZIP](https://github.com/malimehdi230-dev/Gamepad-ESP32/archive/refs/heads/main.zip) · [Bluetooth help](#bluetooth) · [Build notes](Guide/Development.md) · [@The404Engineer](https://www.instagram.com/the404engineer/)

![High Rise, Rush Hour and Echo cartridge screens and gameplay](Guide/Arcade.png)

*New games captured from the firmware renderer. The colors are for this preview. The OLED is monochrome.*

### Pick your board

Each folder is a complete Arduino project with its own pin map, source, compiled firmware and checksums. Open only the sketch for your board.

| Board and wiring | Arduino sketch | Controller mode |
| --- | --- | --- |
| [ESP32-C5 Mini](ESP32-C5/) | [C5 sketch](ESP32-C5/PixelOS/PixelOS.ino) | Bluetooth LE · **Pixel404-C5** |
| [ESP32-S3](ESP32-S3/) | [S3 sketch](ESP32-S3/PixelOS/PixelOS.ino) | Bluetooth LE · **Pixel404-S3** |
| [ESP8266 NodeMCU](ESP8266/) | [ESP8266 sketch](ESP8266/PixelOS/PixelOS.ino) | [USB serial to Windows keys](ESP8266/#upload-and-play) · requires ADS1115 |

**Upgrading a C5?** Keep your wiring. The old root sketch moved to `ESP32-C5/PixelOS`. Keep the same flash partition layout and leave full erase off. The loader accepts v1 scores, settings and the unlocked secret. Back up any important flash data before uploading.

**Try it without hardware.** Extract the ZIP and open [Play-Preview.html](Play-Preview.html) locally in a desktop browser. GitHub displays the source. Use the arrows to move, Z or Enter for A, X for B and Space for stick click. The offline preview runs the arcade logic in WebAssembly. It resets scores on reload and does not emulate Bluetooth, USB or the camera.

### Upload

1. Download and extract the ZIP. Follow the board-specific wiring link above with power disconnected. Check the GPIO numbers against your exact board. Use a USB data cable.
2. In Arduino IDE 2, add the relevant [Espressif ESP32 index](https://espressif.github.io/arduino-esp32/package_esp32_index.json) or [ESP8266 index](https://arduino.esp8266.com/stable/package_esp8266com_index.json) under Preferences → Additional Boards Manager URLs. Install **esp32 by Espressif Systems 3.3.13** or **esp8266 by ESP8266 Community 3.1.2**. Drivers are included in the sketch and board cores.
3. Open the matching `PixelOS.ino` with all five headers in its folder. Select **ESP32C5 Dev Module**, **ESP32S3 Dev Module** or **NodeMCU 1.0 (ESP-12E Module)**. Choose the correct port and flash size.
4. ESP32 reference builds use 4 MB, Huge APP (3 MB No OTA), PSRAM disabled and USB CDC On Boot enabled for native USB. For USB-to-UART use CDC On Boot disabled and compile from source. NodeMCU defaults are 4 MB, 2 MB filesystem, 80 MHz.
5. Verify and upload. If an ESP32 stays at Connecting, hold BOOT, tap RESET and release BOOT when writing begins. Center the stick and reset. In Settings → Input Test check A, B, S and both axes. Hold B to return. Use Flip X/Y, Swap XY, Recenter or Dead Zone to tune the stick.

### Bluetooth

On C5 and S3 the radio runs in **Gamepad** mode. Home, Arcade and Air Duel do not advertise a controller.

1. Choose **Gamepad** and release all buttons. For a shortcut, hold **A** while tapping RESET, then release A when the controller screen appears. If the OLED is missing, the controller starts automatically.
2. On Windows, remove any stale **Pixel404** pairing. Open Settings → Bluetooth & devices → Add device → Bluetooth. Select **Pixel404-C5** or **Pixel404-S3**. If another host has already connected, disconnect it first.
3. With LINKED on screen, press Win + R, run `joy.cpl` and open the controller's Properties → Test. Check both axes and buttons. LINKED indicates a BLE connection. The host still has to recognize the HID reports.
4. Hold the stick click for one second to toggle analog and digital axes. Hold A+B for about 1.2 seconds, then release both to reboot Home. With a missing OLED the fallback returns to Gamepad.

**Still invisible?** Confirm the pairing name on the OLED. If you see BLE ERROR, reset and check Serial Monitor at 115200 before opening Gamepad. Look for `advertising BLE HID` or `advertising failed`. The new firmware puts the name, gamepad appearance and HID service into the primary advertisement. It checks every two seconds while disconnected and retries stopped advertising. If a BLE scanner sees the name but the host does not, try a second BLE-capable host and check the first host's Bluetooth settings and driver.

The ESP32s send generic BLE HID reports. No Python app is needed for Bluetooth. Game and mobile OS support varies. XInput-only games may require a remapper. Battery level is fixed at 100% for USB power. Buttons 1–3 are A, B and stick click. See your ESP32 Config.h for optional buttons 4–7.

### Arcade

Tilt the stick to browse. A selects. B or a stick click pauses. From Pause, A resumes and B returns to the list. Finish a run to save a new record. A retries after game over.

| Game | How to play |
| --- | --- |
| **High Rise** | Tap A to stack 25 floors. Perfect drops preserve width and build a combo. |
| **Rush Hour** | Cross five moving lanes four times. Find safe gaps and earn a time bonus. |
| **Echo** | Watch the arrows, then repeat the sequence. Center the stick between directions. Reach 12 steps. |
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

### Air Duel · hand vs stick

![Air Duel gameplay with a cyan hand paddle and red joystick paddle](Guide/Air-Duel.png)

1. Install 64-bit Python 3.12 with the Windows launcher. It can coexist with Python 3.14. Check using `py -0p`.
2. Close Serial Monitor, connect USB and select **Air Duel**. Launch [PC/START-WINDOWS.bat](PC/START-WINDOWS.bat) from the extracted folder. Internet access is needed for initial dependencies and the first hand-model download.
3. Choose **3** for a no-hardware preview, **2** for a joystick test without a camera or **1** for a webcam match. Enter only the port number, e.g. 10 for COM10. Reselect Air Duel if opening the port resets the board.
4. Show one palm. Press A or Space to serve. Palm height controls the left paddle, stick Y controls the right. First to three wins. R resets and Esc exits. B leaves Air Duel on the board.

The OLED shows the score. Camera processing stays local. Optional score LEDs on ESP32 are configured in the board's Config.h. Use one 330 Ω series resistor per LED. Leave any GPIO assigned to a button free of LEDs.

### Verification

Compiled for all three targets. Browser navigation, game simulations, generated mazes and the Windows bridge's logic were checked in software. Physical pairing, joystick wiring, Windows key delivery and live webcam play still need device testing. See [development and tests](Guide/Development.md).

[Original C5 wiring PDF](Guide/Wiring.pdf) · [Apache 2.0 license](LICENSE) · [Component notices](Guide/Notices/Components.txt)
