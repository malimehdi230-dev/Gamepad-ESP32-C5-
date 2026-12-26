PIXEL OS   /   The404Engineer   /   v1.0
=======================================

1. Extract this entire ZIP. Start with Start-Here.pdf.
2. Play-Preview.html runs the same arcade logic offline with touch or keys.
   Preview only. Reloading resets progress. Use a desktop browser if your
   phone's file viewer cannot run scripts.
3. Unplug USB and disconnect your old PalmMirror LEDs. Wiring is in Guide.
   Confirm the chip is an ESP32-C5 and the screen is a 128x64 SSD1306.
4. Open PixelOS/PixelOS.ino with all five headers beside it. Check Config.h.
   Use Arduino-ESP32 3.3.13. Flashing replaces the previous application.
   The Prebuilt directory is optional and for matching hardware only.
5. Power up with the joystick centered. Try Settings > Input Test first.
6. Gamepad uses Bluetooth LE. Pair Pixel404. No PC helper is needed.
7. For Air Duel only, use the PC folder, USB data cable and laptop webcam.
   PC/START-WINDOWS.bat needs the 64-bit Python 3.12 launcher. Downloading
   packages and the model requires internet access during initial setup.

Testing
-------
C5 build checked. Application and bootloader verified with esptool.
Host-side arcade, maze, browser, model and serial loopback tests passed.
A physical C5, BLE host, camera and your exact wiring were not available
for a complete end-to-end test.
