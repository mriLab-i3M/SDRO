# Firmware

Arduino firmware that sets the ZX76-31A-PPS+ digital step attenuator.

| Item | Value |
|---|---|
| Board | Arduino Uno |
| Source | [`SDRO_Arduino/SDRO_Arduino.ino`](SDRO_Arduino/SDRO_Arduino.ino) |
| Serial | USB, 115200 baud |
| Command | Integer attenuation 0–31 (values above 31 are clamped to 31), terminated by newline |
| Response | `Ready` |

## Operation

On each command the firmware:

1. converts the attenuation to a 5-bit binary value;
2. writes the bits to C16, C8, C4, C2, C1 (MSB first);
3. pulses LE high for 10 µs, then low, to latch the new state;
4. replies `Ready`.

The 10 µs latch pulse exceeds the attenuator's minimum LE pulse width and data setup time (10 ns each).

## Pin assignment

| Arduino pin | Function |
|---:|---|
| 7 | C16 (16 dB) |
| 6 | C8 (8 dB) |
| 5 | C4 (4 dB) |
| 4 | C2 (2 dB) |
| 8 | C1 (1 dB) |
| 9 | LE (Latch Enable) |

Full wiring (J1 pins and wire colours) is in [`docs/hardware.md`](../docs/hardware.md#5-arduino-control-interface).
