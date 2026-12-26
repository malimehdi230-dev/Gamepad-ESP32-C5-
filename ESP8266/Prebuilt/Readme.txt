PIXEL OS 2.0 | NodeMCU 1.0 ESP-12E only
This is the complete ESP8266 Arduino image for the default 4 MB board,
2 MB filesystem, 80 MHz CPU, ESP8266 core 3.1.2 and the adjacent Config.h.
Use the source in ../PixelOS if your board, pins or flash layout differ.
Back up your board first. Flashing overwrites the running application.

For experienced users with esptool 5.x and a matching NodeMCU only,
replace COM10 with your port and close the Arduino Serial Monitor.
Check the board and flash capacity before writing.

python -m esptool --chip esp8266 --port COM10 flash-id
python -m esptool --chip esp8266 --port COM10 write-flash 0x0 PixelOS.ino.bin

The ESP32 images and offsets do not apply to the ESP8266.
