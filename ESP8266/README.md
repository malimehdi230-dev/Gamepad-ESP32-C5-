# PIXEL OS 2.0 · ESP8266 NodeMCU

Arcade runs on the board. Gamepad sends controls over USB serial to a Windows keyboard helper. Air Duel still uses the webcam companion. The ESP8266 has no Bluetooth radio and only [one analog input](https://arduino-esp8266.readthedocs.io/en/latest/reference.html#analog-input), so this version uses a **3.3 V ADS1115** for the two joystick axes. A standard ADS1015 scales readings differently.

## Wiring

Unplug USB first. Use 3.3 V power and common ground throughout. The OLED and ADC share the same I²C bus. Route the joystick outputs to the ADS1115. Leave the NodeMCU A0 pin unused.

| Module pin | Wire to |
| --- | --- |
| SSD1306 SDA and ADS1115 SDA | D2 / GPIO4 |
| SSD1306 SCL and ADS1115 SCL | D1 / GPIO5 |
| ADS1115 ADDR | GND for 0x48 |
| ADS1115 A0, A1 | Joystick VRx, VRy respectively |
| ADS1115 VDD, joystick supply, OLED VCC | 3V3 |
| All module grounds | GND |
| Button A, button B | D6 / GPIO12, D7 / GPIO13 respectively, each switched to GND |
| Joystick SW | D5 / GPIO14 |

Use a 128 × 64 SSD1306 at 0x3C or 0x3D and 3.3 V I²C pull-ups. [Config.h](PixelOS/Config.h) uses GPIO values. To change the ADC address or slow the bus, edit this file. No separate ADC library is required.

## Upload and play

1. Open [PixelOS/PixelOS.ino](PixelOS/PixelOS.ino). Select **NodeMCU 1.0 (ESP-12E Module)** with ESP8266 core 3.1.2 and a matching flash layout. Follow [upload](../README.md#upload). [Binaries](Prebuilt/Readme.txt) are also available.
2. Center the joystick and reset. Open Settings → Input Test. Raw readings are scaled to 0–4095. If both axes are stuck, check ADS1115 address, power, SDA and SCL. A and B should work even without an ADC.
3. Close Serial Monitor and Air Duel. From the extracted repository folder open Command Prompt. Replace COM10 with the NodeMCU port. Use your default Python 3, including an existing 3.14 installation.

```bat
cd PC
py -m pip install pyserial==3.5
py serial_pad.py COM10
```

4. Select **Gamepad** on the board after the port opens. Some NodeMCUs reset when serial opens. With no display, Gamepad starts automatically. Check for direction and key names in the terminal. Ctrl+C stops the test.
5. Start a game that supports keyboard controls. Run the command below and switch focus to the game. The helper begins after three seconds. Reselect Gamepad after any board reset.

```bat
py serial_pad.py COM10 --play
```

The stick sends arrows, A sends Z, B sends X and the stick click sends Space. **Keys go to the foreground window** while play mode runs. Press Esc to stop before switching apps. The helper releases its keys after 300 ms without valid input. This mode works with keyboard games and does not register as a native controller in joy.cpl. Hold A+B on the board for about 1.2 seconds and release both to return Home.
