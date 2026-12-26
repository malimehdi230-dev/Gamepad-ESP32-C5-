# Build and verification

Run commands from the extracted repository root. The sketch folder and main .ino file must both be named PixelOS.

## Arduino CLI

The tested CLI is 1.6.1. Set up Espressif's board index as described in the [README](../README.md), or run the following commands.

```sh
arduino-cli core update-index --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core install esp32:esp32@3.3.13 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli board list
arduino-cli compile --fqbn esp32:esp32:esp32c5:PartitionScheme=huge_app,CDCOnBoot=cdc --export-binaries PixelOS
```

For matching native USB boards only, replace COM10 with your actual port. Uploading replaces the current application.

```sh
arduino-cli upload -p COM10 --fqbn esp32:esp32:esp32c5:PartitionScheme=huge_app,CDCOnBoot=cdc PixelOS
```

The reference build reported 886,321 bytes of program storage and 30,292 bytes of static RAM. The [binary manifest](../Prebuilt/SHA256SUMS.txt) covers the supplied images. To verify on Linux, run `cd Prebuilt && sha256sum -c SHA256SUMS.txt`. Rebuilds can differ due to toolchain and build metadata.

## Firmware layout

| File | Responsibility |
| --- | --- |
| [PixelOS.ino](../PixelOS/PixelOS.ino) | I²C driver, calibration, debounce, flash settings, serial interface and frame pacing |
| [Config.h](../PixelOS/Config.h) | GPIO selection, optional controls, rotation and I²C speed |
| [Ink.h](../PixelOS/Ink.h) | 1,024-byte display buffer, fonts and pixel art |
| [Shell.h](../PixelOS/Shell.h) | Launcher, settings, scoring, pause and device screens |
| [Arcade.h](../PixelOS/Arcade.h) | Game rules, animation and collision logic |
| [Pad.h](../PixelOS/Pad.h) | BLE HID report and pairing setup |

The target is 30 frames per second. A slower I²C bus can reduce the actual frame rate. The offline HTML preview is a snapshot of the game engine and menu, independent of later changes to the sketch.

## Air Duel from Windows Command Prompt

```bat
cd PC
py -3.12 -m venv .venv
.venv\Scripts\python -m pip install -r requirements.txt
.venv\Scripts\python air_duel.py --self-test
.venv\Scripts\python air_duel.py --list
.venv\Scripts\python air_duel.py --demo
.venv\Scripts\python air_duel.py --demo --port COM10
.venv\Scripts\python air_duel.py --check-model
.venv\Scripts\python air_duel.py --port COM10 --camera 0
```

Quit each demo with Esc before launching another. Replace COM10 and the camera index as needed. The first model check or webcam launch downloads a Google MediaPipe model to PC and checks its SHA-256 digest. A matching model from PalmMirror can also be copied to PC/hand_landmarker.task.

## Serial protocol

Air Duel uses 115200 baud and newline-terminated ASCII. Do not run the old PalmMirror sender on the same port.

| Direction | Example | Fields |
| --- | --- | --- |
| Mini to laptop | `P404,0,-72,1` | X and Y from −100 to 100, then a button bitmask from 0 to 127 |
| Laptop to Mini | `D,2,1,1` | Left and right scores from 0 to 3, then tracking 0 or 1 |

In ascending bit order the buttons are A, B, stick click, X, Y, Start and Select. The PC pauses on tracking loss or a stale connection. The Mini clears its link indicator after roughly 30 missed display frames. The BLE path uses a separate three-byte input report with signed X and Y and seven button bits.

## Hardware acceptance checklist

- [ ] Boot with no controls held. Confirm the logo, creator signature and correct screen orientation.
- [ ] Check both axes and all fitted keys in Input Test. Confirm centering after a reset.
- [ ] Finish a scored run, power-cycle and verify the record. Check pause and resume.
- [ ] Pair Pixel404 and check axes, buttons, both profiles, disconnect and reconnect in Windows.
- [ ] Play a USB demo. Check the OLED after each point, then play with a hand and confirm tracking loss pauses the match.
