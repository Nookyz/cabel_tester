# ESP32 24-Wire Flat Cable Tester

Automatic tester for 24-conductor flat cables, built with an ESP32 and four 74HC4067
analog multiplexers. PlatformIO project, Arduino framework.

> **Project status:** the logic tests pass on a PC, and the whole code base was compile-checked
> with g++ using stub libraries. It has **not** yet been built with the ESP32 toolchain or tested
> on hardware. The pinout is a proposal and must be checked against the real board.

## Features

| Mode | Command | What it does |
|---|---|---|
| Full test | `1` | Continuity, shorts, wiring, contact stability and resistance for all 24 wires |
| Short search | `2` | Lists groups of electrically connected wires |
| Wiring check | `3` | Shows where each A contact actually goes |
| Resistance | `4` | Measures each good wire (requires ADS1115) |
| Flex test | `5` | Monitors contacts while the cable is bent |

Statuses: `OK`, `OPEN`, `SHORT`, `MISWIRE`, `INTERMITTENT`, `RESISTANCE HIGH`,
`MEASURE ERROR` (the ADC reading failed).

## Hardware

Required:
- ESP32-WROOM DevKit (WROVER needs a different pinout because GPIO16/17 are used)
- 4 x 74HC4067 multiplexers (HC, not HCT), powered from 3.3 V only
- Two 24-contact connectors (side A and side B)
- Resistors: 330 ohm, 100 ohm 0.1 %, 1 kohm, 4 x 10 kohm

Recommended / optional:
- ADS1115 module (needed for resistance measurement)
- SSD1306 128x64 I2C OLED (address 0x3C)
- 3 push buttons and 3 x 10 kohm pull-up resistors
- A known-good reference cable

## Pinout (proposed)

| Signal | GPIO |
|---|---|
| Address S0, S1, S2, S3, side A (MUX1, MUX2) | 16, 17, 18, 19 |
| Address S0, S1, S2, S3, side B (MUX3, MUX4) | 25, 26, 27, 14 |
| EN MUX1, MUX2, MUX3, MUX4 | 4, 23, 32, 33 |
| DRIVE | 13 |
| SENSE (ADC1) | 34 |
| I2C SDA, SCL | 21, 22 |
| Buttons NEXT, OK, BACK | 35, 36 (VP), 39 (VN) |

The two sides **must** have separate address buses. With shared S0-S3 lines the tester cannot
detect shorts or swapped wires.

| Multiplexer | Board position | Channels | Cable contacts |
|---|---|---|---|
| MUX1 | top left | C0-C15 | A1-A16 |
| MUX2 | top right | C0-C7 | A17-A24 |
| MUX3 | bottom left | C0-C15 | B1-B16 |
| MUX4 | bottom right | C0-C7 | B17-B24 |

Leave C8-C15 of MUX2 and MUX4 unconnected.

## Measurement circuit

```
GPIO13 --[330R]-- SIG_A (SIG of MUX1 + MUX2)
SIG_B (SIG of MUX3 + MUX4) --[100R 0.1%]-- GND
SIG_B --[1k]-- GPIO34
```

| ADS1115 pin | Connect to |
|---|---|
| VDD / GND / ADDR | 3V3 / GND / GND |
| SDA / SCL | GPIO21 / GPIO22 |
| A0 | SIG_A |
| A1 | SIG_B |
| A2 | SIG_B (top lead of the 100 ohm resistor) |
| A3 | bottom lead of the 100 ohm resistor |

- Each EN line needs a 10 kohm pull-up to 3V3, so the multiplexers stay off during boot.
- The OLED shares the I2C bus.
- Each button connects its GPIO to GND, with a 10 kohm pull-up to 3V3. GPIO35/36/39 have no
  internal pull-ups. After wiring, set `kUseButtons = true` in `include/Settings.h`.

See `WIRING.md` (in Russian) for the point-to-point connection tables.

**Safety:** never connect a cable that is powered or attached to other equipment.

## Project structure

```
platformio.ini          build environments and libraries
include/Settings.h      GPIO numbers, thresholds, reference resistor
lib/core/               pure C++ logic, testable on a PC
  Types.h               matrix, wiring, statuses
  Analyzer.*            OK / OPEN / SHORT / MISWIRE
  Resistance.*          resistance calculation and calibration
  FlexMonitor.*         intermittent contact events
lib/hal/                MuxBank, Meter, Storage, Display, Buttons
lib/app/                Scanner (builds the 24x24 matrix), App (modes and menu)
src/main.cpp            entry point
test/test_analyzer/     unit tests
```

## Build and upload

Install VS Code with the PlatformIO extension, open the project folder, then run:

```
pio run -e esp32dev               # build
pio run -e esp32dev -t upload     # flash
pio device monitor                # serial monitor, 115200
```

If the upload stops at `Connecting...`, hold the BOOT button until writing starts.

## Unit tests

```
pio test -e native      # on the PC, no ESP32 needed, requires g++
pio test -e esp32dev    # on the board
```

There are 7 tests: good cable, open, swapped pair, short, short with a break, resistance
calculation and flex monitoring. They check the logic only, not the wiring or the hardware.
Upload the main firmware again after running tests on the board.

## First start

1. Check the board with a multimeter: no short between 3V3 and GND.
2. Flash the firmware with no cable connected and open the serial monitor.
3. Run `d` and bridge A1-B1 ... A24-B24 with a jumper. Only the bridged pair should be reported.
4. Connect the reference cable, run `l` to store its wiring, then `c` to calibrate.
5. Connect the cable under test and run modes `1`-`5`.

The default expected wiring is straight (A1-B1 ... A24-B24).

## Serial commands

Type a command and press Enter.

| Command | Action |
|---|---|
| `1`-`5` | Run a mode |
| `l` | Learn the expected wiring from the connected cable (erases calibration) |
| `c` | Calibrate resistance with the reference cable (it must pass the wiring check) |
| `r` | Clear stored wiring and calibration |
| `d` | Probe mode: report connections as they change |
| `h a5` / `h b17` | Hold one channel for multimeter checks |
| `q` | Stop the current mode |
| `?` | Help |

In flex mode, type a wire number to monitor only that wire, `0` to return to all wires, and
`q` to stop and print the summary.

With buttons: NEXT selects a mode, OK starts it, BACK stops.

## How it works

The scanner drives one A contact at a time and reads every B contact, producing a 24x24
connection matrix. The analyzer groups connected contacts: a single matching pair is `OK`,
no connection is `OPEN`, a single wrong pair is `MISWIRE`, and a group with several contacts
on either side is `SHORT`. The full test scans three times to catch unstable contacts.

Resistance is calculated ratiometrically: `R = Vwire / Vref * Rref`. Readings with the drive
off are subtracted to remove offsets.

## Limitations

- With four multiplexers the measured path includes their on-resistance. Expect accuracy of
  a few ohms (an estimate). After calibration, `R` is the excess over the reference cable,
  not the absolute wire resistance.
- In flex mode, breaks shorter than one scan cycle can be missed. Focus on a single wire
  to catch shorter ones.
- A short between two wires that are both broken may not be detected; both show as `OPEN`.
- Cables with intentionally bridged conductors are not supported.
- Flex results are printed in their own summary, not in the full test table.

Possible upgrade: four more 74HC4067 for 4-wire (Kelvin) voltage sensing. Their address and
EN lines go in parallel with the existing ones, and ADS1115 A0/A1 move to their SIG pins.

## Settings

| Parameter (`include/Settings.h`) | Default | Meaning |
|---|---|---|
| `kSenseThresholdMv` | 250 | Level that counts as connected |
| `kSettleUs` | 20 | Delay after switching channels |
| `kRefOhm` | 100.0 | Enter the measured value of the reference resistor |
| `kHighOhm` | 5.0 | Limit for `RESISTANCE HIGH` |
| `kUseButtons` | false | Enable the push buttons |

These values are starting points and should be tuned on the real hardware.

## Troubleshooting

| Symptom | Check |
|---|---|
| All wires `OPEN` | Power, GND, EN, SIG, 330 ohm resistor, threshold |
| Every 2nd or 4th channel wrong | S0-S3 swapped or broken |
| Half of a connector fails | EN and SIG of that multiplexer |
| `ADS1115: NOT FOUND` | Power, SDA/SCL, ADDR to GND |
| Unstable resistance | Connector contact, reference resistor joints, recalibrate |
