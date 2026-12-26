PIXEL OS v2.0  |  @The404Engineer  |  Advanced flashing

Arduino IDE is the recommended route. These are the four unmodified
ESP32-C5 images for the supplied default pin map. Use only on a matching
C5 board with 4 MB flash, QIO 80 MHz, no PSRAM, USB CDC on boot and the
Huge APP partition layout. These images are NOT interchangeable.

Flashing replaces your bootloader, partition table, boot selection and
application. Back up anything you need first. Use source instead if you
need different pins, flash settings, USB mode or a different partition.
Do not apply these commands to devices with secure boot, encrypted flash
or a managed custom layout. Do not flash an individual app to offset 0.

Optional Windows example with Python 3.12, from this directory, in CMD.
Change COM10 to your own port, close Serial Monitor, then use the board's
download mode if needed. Run each command as one line.

py -3.12 -m venv .flash
.flash\Scripts\python -m pip install esptool==5.3.1
.flash\Scripts\python -m esptool --chip esp32c5 --port COM10 flash-id
.flash\Scripts\python -m esptool --chip esp32c5 --port COM10 write-flash 0x2000 PixelOS.ino.bootloader.bin 0x8000 PixelOS.ino.partitions.bin 0xe000 boot_app0.bin 0x10000 PixelOS.ino.bin

If flash-id does not match, stop and use Arduino IDE with the correct board settings.
After flashing, release BOOT, center the joystick and tap RESET.

Build target
esp32:esp32:esp32c5:PartitionScheme=huge_app,CDCOnBoot=cdc
Arduino-ESP32 3.3.13, Arduino CLI 1.6.1.
