"""Regenerate the self-contained Arduino sketches from the C5 sources."""
from pathlib import Path
import shutil
tft=Path(__file__).resolve().parents[1]
# SPI clock, MOSI, CS, DC, reset | X Y A B stick | LRC BCLK DIN
boards={
 "ESP32-C5":("CONFIG_IDF_TARGET_ESP32C5","Pixel404-C5",[10,8,6,4,5, 1,2,23,24,9, 0,3,7]),
 "ESP32-S3":("CONFIG_IDF_TARGET_ESP32S3","Pixel404-S3",[12,11,10,8,9, 1,2,4,5,6, 7,13,14]),
 "ESP32-S3-DevKit":("CONFIG_IDF_TARGET_ESP32S3","Pixel404-DK",[12,11,10,13,14, 1,2,4,5,6, 15,16,17]),
 "ESP8266":("ESP8266","Pixel404-66",[14,13,15,16,-1, -1,-1,12,0,2, -1,-1,-1])}
for board,(chip,name,pins) in boards.items():
    src=tft/'ESP32-C5'/'PixelTFT'
    dst=tft/board/'PixelTFT'
    dst.mkdir(parents=True,exist_ok=True)
    if dst!=src:
        for file in src.iterdir():
            if file.suffix in ('.ino','.h') and file.name!='Config.h':
                shutil.copyfile(file,dst/file.name)
    fields='CLOCK MOSI_PIN SELECT_PIN DC RESET_PIN X_AXIS Y_AXIS A_PIN B_PIN CLICK_PIN LRC BCLK DIN'.split()
    defs=''.join(f'constexpr int {key} = {value};\n' for key,value in zip(fields,pins))
    (dst/'Config.h').write_text(f'''#pragma once
// Pixel OS TFT | {board}. Edit these GPIO numbers for your board.
#ifndef {chip}
#error "Select the matching Arduino board for {board}"
#endif
namespace cfg {{
constexpr char NAME[] = "{name}";
{defs}constexpr unsigned SPI_HZ = 40000000;
constexpr bool MODE3 = false;
constexpr bool INVERT = true;
constexpr bool BGR = false;
constexpr bool ROTATE_180 = false;
constexpr unsigned char ADC = 0x48;
constexpr int KEYS[] = {{A_PIN, B_PIN, CLICK_PIN}};
constexpr int PINS[] = {{{', '.join(fields)}}};
constexpr bool uniquePins() {{
  for (int i=0; i<13; ++i) for (int j=0; j<i; ++j)
    if (PINS[i]>=0 && PINS[i]==PINS[j]) return false;
  return true;
}}
static_assert(uniquePins(), "GPIO conflict in Config.h");
}}
''')
