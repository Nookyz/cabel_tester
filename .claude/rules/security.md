# Electrical safety
- 3.3 V only for multiplexers and ESP32 inputs. Never connect 5 V to them.
- Never test a cable that is powered or attached to other equipment.
- Keep the 330 ohm series resistor on DRIVE. Channel current must stay well below 25 mA.
- Switching order: DRIVE off, all EN off, set address, enable, DRIVE on.
- Multiplexers must stay disabled at boot (10 kohm pull-ups on EN).
- Do not use ESP32 strapping pins (0, 2, 5, 12, 15) or flash pins (6-11).
- Any pinout change must update `Settings.h`, `WIRING.md` and `README.md` together.

# Working rules
- Ask before flashing the board or erasing stored calibration (`r`).
