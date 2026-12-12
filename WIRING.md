# Wiring (PROPOSED layout, ESP32-WROOM DevKit)

The existing connections on your board are unknown. Before soldering, check with a multimeter
what is already wired and remove anything that contradicts these tables, especially S0-S3
links between side A and side B.
Follow the GPIO labels printed on the board, not the physical pin numbers.
ESP32-WROVER does not fit without changes (GPIO16/17 are taken). Power the modules from 3.3 V only.
The chips must be 74HC4067 (not HCT).

## Components
4 x 74HC4067, ADS1115, resistors: 330 ohm, 100 ohm 0.1 %, 1 kohm, 4 x 10 kohm.
Optional: SSD1306 128x64 I2C OLED, 3 buttons and 3 more 10 kohm resistors.

## Measurement circuit

    GPIO13 --[330]-- SIG_A (SIG of MUX1 + MUX2)
    SIG_B (SIG of MUX3 + MUX4) --[100 0.1%]-- GND
    SIG_B --[1k]-- GPIO34

| From | To |
|---|---|
| ADS1115 VDD / GND / ADDR | 3V3 / GND / GND |
| ADS1115 SDA / SCL | GPIO21 / GPIO22 |
| ADS1115 A0 | SIG_A |
| ADS1115 A1 | SIG_B |
| ADS1115 A2 | SIG_B (top lead of the 100 ohm resistor) |
| ADS1115 A3 | bottom lead of the 100 ohm resistor (right at the resistor) |
| OLED VCC / GND / SDA / SCL | 3V3 / GND / GPIO21 / GPIO22 |

Buttons: NEXT GPIO35, OK GPIO36 (VP), BACK GPIO39 (VN). Each button connects its input to GND,
and each input has a 10 kohm pull-up to 3V3. Then set `kUseButtons = true` in Settings.h.

## MUX1 (top left), side A

| From | To |
|---|---|
| MUX1 VCC | ESP32 3V3 |
| MUX1 GND | ESP32 GND |
| MUX1 S0 | GPIO16 |
| MUX1 S1 | GPIO17 |
| MUX1 S2 | GPIO18 |
| MUX1 S3 | GPIO19 |
| MUX1 EN | GPIO4, plus 10 kohm to 3V3 |
| MUX1 SIG | SIG_A |
| MUX1 C0 | connector A, contact 1 |
| MUX1 C1 | connector A, contact 2 |
| MUX1 C2 | connector A, contact 3 |
| MUX1 C3 | connector A, contact 4 |
| MUX1 C4 | connector A, contact 5 |
| MUX1 C5 | connector A, contact 6 |
| MUX1 C6 | connector A, contact 7 |
| MUX1 C7 | connector A, contact 8 |
| MUX1 C8 | connector A, contact 9 |
| MUX1 C9 | connector A, contact 10 |
| MUX1 C10 | connector A, contact 11 |
| MUX1 C11 | connector A, contact 12 |
| MUX1 C12 | connector A, contact 13 |
| MUX1 C13 | connector A, contact 14 |
| MUX1 C14 | connector A, contact 15 |
| MUX1 C15 | connector A, contact 16 |

## MUX2 (top right), side A

| From | To |
|---|---|
| MUX2 VCC | ESP32 3V3 |
| MUX2 GND | ESP32 GND |
| MUX2 S0 | GPIO16 |
| MUX2 S1 | GPIO17 |
| MUX2 S2 | GPIO18 |
| MUX2 S3 | GPIO19 |
| MUX2 EN | GPIO23, plus 10 kohm to 3V3 |
| MUX2 SIG | SIG_A |
| MUX2 C0 | connector A, contact 17 |
| MUX2 C1 | connector A, contact 18 |
| MUX2 C2 | connector A, contact 19 |
| MUX2 C3 | connector A, contact 20 |
| MUX2 C4 | connector A, contact 21 |
| MUX2 C5 | connector A, contact 22 |
| MUX2 C6 | connector A, contact 23 |
| MUX2 C7 | connector A, contact 24 |
| MUX2 C8-C15 | do not connect |

## MUX3 (bottom left), side B

| From | To |
|---|---|
| MUX3 VCC | ESP32 3V3 |
| MUX3 GND | ESP32 GND |
| MUX3 S0 | GPIO25 |
| MUX3 S1 | GPIO26 |
| MUX3 S2 | GPIO27 |
| MUX3 S3 | GPIO14 |
| MUX3 EN | GPIO32, plus 10 kohm to 3V3 |
| MUX3 SIG | SIG_B |
| MUX3 C0 | connector B, contact 1 |
| MUX3 C1 | connector B, contact 2 |
| MUX3 C2 | connector B, contact 3 |
| MUX3 C3 | connector B, contact 4 |
| MUX3 C4 | connector B, contact 5 |
| MUX3 C5 | connector B, contact 6 |
| MUX3 C6 | connector B, contact 7 |
| MUX3 C7 | connector B, contact 8 |
| MUX3 C8 | connector B, contact 9 |
| MUX3 C9 | connector B, contact 10 |
| MUX3 C10 | connector B, contact 11 |
| MUX3 C11 | connector B, contact 12 |
| MUX3 C12 | connector B, contact 13 |
| MUX3 C13 | connector B, contact 14 |
| MUX3 C14 | connector B, contact 15 |
| MUX3 C15 | connector B, contact 16 |

## MUX4 (bottom right), side B

| From | To |
|---|---|
| MUX4 VCC | ESP32 3V3 |
| MUX4 GND | ESP32 GND |
| MUX4 S0 | GPIO25 |
| MUX4 S1 | GPIO26 |
| MUX4 S2 | GPIO27 |
| MUX4 S3 | GPIO14 |
| MUX4 EN | GPIO33, plus 10 kohm to 3V3 |
| MUX4 SIG | SIG_B |
| MUX4 C0 | connector B, contact 17 |
| MUX4 C1 | connector B, contact 18 |
| MUX4 C2 | connector B, contact 19 |
| MUX4 C3 | connector B, contact 20 |
| MUX4 C4 | connector B, contact 21 |
| MUX4 C5 | connector B, contact 22 |
| MUX4 C6 | connector B, contact 23 |
| MUX4 C7 | connector B, contact 24 |
| MUX4 C8-C15 | do not connect |

## Assembly and checks
1. Remove the ESP32 from its sockets. Solder on the back of the board, to the socket pins.
2. Solder power first, then address lines, EN, the measurement circuit and the connectors.
3. Check with a multimeter: no short between 3V3 and GND or between neighbouring joints.
4. Check whether the modules have their own EN pull-down to GND (between EN and GND there
   should be many kohm or an open circuit). If they do, 10 kohm to 3V3 may not be enough:
   resolve this before powering up.
5. Insert the ESP32 without a cable, flash it and open the serial monitor at 115200.
6. Command `d`: bridge A1-B1 ... A24-B24 with a jumper. Exactly that pair must be reported.
7. Command `h a5`: contact A5 reads about 3.3 V (a voltmeter barely loads the circuit).
8. Command `h b5`: DRIVE is off, contact B5 is connected to GND through the multiplexer
   and 100 ohm.

## Operation
1. Connect a known-good cable: `l` (store the wiring), then `c` (calibrate).
2. Connect the cable under test and run modes 1-5. Exit a mode with `q`.
3. Never connect a powered cable.

After calibration, R is the excess over the reference cable, not the absolute resistance.
In flex mode, breaks shorter than the scan period can be missed. Typing a wire number in
this mode monitors only that wire continuously.

## Troubleshooting
| Symptom | Check |
|---|---|
| All wires OPEN | GND, VCC, EN, SIG, 330 ohm resistor, 250 mV threshold |
| Every 2nd or 4th channel fails | S0-S3 lines swapped or broken |
| Half of a connector does not work | EN and SIG of that multiplexer |
| ADS1115: NOT FOUND | power, SDA/SCL, ADDR to GND |
| R jumps around | connector contact, Rref solder joints, recalibrate |

## Level 2 (accurate ohms, later)
Four more 74HC4067 for voltage sensing: C pins to the same connector contacts, address and EN
lines in parallel with the drive multiplexers of the same side, A0/A1 moved to the SIG pins of
these new multiplexers. No code changes.