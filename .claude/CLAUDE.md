# ESP32 24-Wire Cable Tester

Firmware for testing 24-conductor flat cables: ESP32-WROOM, 4 x 74HC4067, optional ADS1115
and SSD1306. PlatformIO, Arduino framework. Full description: @../README.md

Reply to the user in Russian. Write code identifiers and README.md in English.
Code comments and WIRING.md are in Russian.

## Commands
- Build: `pio run -e esp32dev`
- Flash: `pio run -e esp32dev -t upload`
- Serial monitor: `pio device monitor`
- Tests on PC (needs g++): `pio test -e native`

## Layout
- `lib/core/` - pure C++ logic (analyzer, resistance, flex events)
- `lib/hal/` - hardware access (MuxBank, Meter, Storage, Display, Buttons)
- `lib/app/` - Scanner and App (modes, serial menu)
- `include/Settings.h` - the only place for GPIO numbers and thresholds

## Project status
- Not yet built with the ESP32 toolchain or tested on hardware. Never claim it works on
  hardware until the user confirms it.
- The pinout is a proposal. The real board wiring is unconfirmed: ask for photos or
  continuity results instead of assuming connections.
- The four multiplexers are already soldered. Do not suggest moving them.
- The ESP32 sits in sockets and must stay removable.