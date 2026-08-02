# Akshara (Arduino)

Arduino library for [Akshara](https://github.com/vagarthgaurav/akshara), a lightweight Indic script rendering library for microcontrollers. It renders Kannada, Tamil, Hindi, Telugu, Malayalam, Bengali, and Gujarati correctly on any C99 target, including conjuncts and vowel signs, using pre-shaped `.aks` font files generated on the host. Zero malloc, no OS dependency, ~100 bytes of RAM per font context.

This repo packages the runtime as an Arduino library. For the C source, the font generator, the format spec, and everything else, see the [main Akshara repo](https://github.com/vagarthgaurav/akshara).

## Install

Download the latest release ZIP from the [Releases](https://github.com/vagarthgaurav/Akshara-arduino/releases) page, then in the Arduino IDE go to **Sketch → Include Library → Add .ZIP Library** and select it.

## Getting a `.aks` font file

This library doesn't include or generate fonts; it only renders pre-shaped ones. No `.aks` files are shipped in this repo. To get one, use the [`akshara-generator`](https://github.com/vagarthgaurav/akshara-generator) tool to produce a `.aks` file for your script and font, or grab one of the pre-generated Noto Sans fonts from [`fonts/generated/<script>/`](https://github.com/vagarthgaurav/akshara/tree/main/fonts/generated) in the [main repo](https://github.com/vagarthgaurav/akshara).

## Load from SD card

Copy the generated `.aks` file to the root of a FAT-formatted SD card, then wire up two callbacks (one to read the font file, one to draw bitmaps) and call `akshara_render`. See `examples/akshara_gxepd2_sd/` for a complete GxEPD2 example including multi-size rendering.

## Bake the font into firmware flash (no SD card)

For boards without an SD card, convert the `.aks` file to a C header using `aks2h.py`, then include it in your sketch and pass `NULL` as the read callback with the array pointer as `read_ud`. See `examples/akshara_gxepd2_flash/` for a complete example.

## Supported languages

| Script | Language | Pre-generated font |
| ------ | -------- | ------------------- |
| Kannada | ಕನ್ನಡ | Noto Sans Kannada |
| Tamil | தமிழ் | Noto Sans Tamil |
| Devanagari | Several | Noto Sans Devanagari |
| Telugu | తెలుగు | Noto Sans Telugu |
| Malayalam | മലയാളം | Noto Sans Malayalam |
| Bengali | বাংলা | Noto Sans Bengali |
| Gujarati | ગુજરાતી | Noto Sans Gujarati |

Pre-generated headers for all seven scripts, at five sizes each (16–24 px), are bundled in [`src/fonts/`](src/fonts/).

## Supported display libraries

Akshara uses a blit callback, so it works with any display library. The included examples cover:

- GxEPD2 (e-paper)
- U8g2 (monochrome OLEDs and LCDs)
- ST7789 and Adafruit GFX (colour TFT)
- ILI9341 (colour TFT)

## License

Apache License 2.0 — see [LICENSE](LICENSE).
