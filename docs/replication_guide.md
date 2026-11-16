# Replication Guide

Procedure for building, testing and using the SDRO hardware. Follow the steps in order; each stage should pass before moving on.

## 1. Required items

- SDRO components listed in the [bill of materials](../bom/BOM.md)
- Linear +15 V supply and +15 V → +3 V DC-DC converter
- Vector network analyzer with SMA cables (for characterization)
- Multimeter
- A computer with the Arduino IDE and a USB port

## 2. Build

1. **Prepare the power-supply enclosure.** Mount the linear supply and DC-DC converter; wire +15 V, 0 V and +3 V to the output terminal block ([Figure 5 in hardware.md](hardware.md#4-power-distribution)).
2. **Verify the rails** with a multimeter before connecting any RF hardware: +15 V, +3 V and 0 V.
3. **Assemble the RF chain** in the SDRO enclosure: input → attenuator → amplifier → output, with the four bias-tee paths supplying the attenuator (+3 V / 0 V) and the amplifier (+15 V / 0 V) as in [Figure 3](hardware.md#2-rf-signal-chain).
4. **Wire the Arduino** to the attenuator J1 interface using the pin table in [hardware.md](hardware.md#5-arduino-control-interface). Do not use Arduino pins 0 or 1.
5. **Ground.** Connect the enclosure chassis and the USB cable shield as described in [hardware.md](hardware.md#6-grounding).

## 3. Firmware

1. Open [`firmware/SDRO_Arduino/SDRO_Arduino.ino`](../firmware/SDRO_Arduino/SDRO_Arduino.ino) in the Arduino IDE.
2. Select board *Arduino Uno* and the correct port, then upload.
3. Open the serial monitor at **115200 baud**, line ending *Newline*.
4. Send `0`, `1`, `5`, `10`, `31`. Each command must return `Ready`.

## 4. Characterization

1. Calibrate the VNA over the measurement band.
2. For each setting 0–31 dB, send the command and record |S21| of the full attenuator path.
3. Compare with [`characterization/vna_s21_attenuation_states.csv`](../characterization/vna_s21_attenuation_states.csv). Expect a constant offset of about −1.4 dB (insertion loss) and 1 dB steps within ±0.1 dB.

## 5. Using SDRO independently (serial control)

Once built and characterized, SDRO works on its own: any computer that can open a USB serial port can set the attenuation, and no other software is required.

### 5.1 Connect

1. **Power.** Switch on the power-supply enclosure and confirm that the +15 V, +3 V and 0 V lines reach the SDRO enclosure (Section 2).
2. **RF path.** Insert SDRO into the signal path: signal source (or preamplifier output) → SDRO RF input; SDRO RF output → receiver or measurement instrument.
3. **USB serial.** Connect the Arduino Uno to the computer with the shielded USB cable. The cable provides both the serial link and the chassis-ground bond ([Grounding](hardware.md#6-grounding)).
4. **Find the serial port.**

| System | Where to look | Typical name |
|---|---|---|
| Windows | Device Manager → Ports (COM & LPT) | `COM3` (Arduino Uno) |
| Linux | `ls /dev/ttyACM*` | `/dev/ttyACM0` |
| macOS | `ls /dev/cu.usbmodem*` | `/dev/cu.usbmodem1101` |

Only one program can hold the port at a time. Close the Arduino IDE serial monitor and any other serial program before connecting from another tool.

### 5.2 Serial settings

| Parameter | Value |
|---|---|
| Baud rate | 115200 |
| Format | 8 data bits, no parity, 1 stop bit (8N1) |
| Command | Integer attenuation `0`–`31` in dB, followed by a newline |
| Response | `Ready` after the new setting has been applied |

The gain follows `gain (dB) = 26 − attenuation (dB)`, so the usable range is +26 dB (command `0`) to −5 dB (command `31`). To obtain a desired gain, send `attenuation = 26 − gain`.

### 5.3 Send commands from a serial terminal

In the Arduino IDE serial monitor (or any terminal program such as PuTTY or CoolTerm): select the port, set **115200 baud** and line ending **Newline**, type an integer from 0 to 31 and press *Send*. The board answers `Ready`.

### 5.4 Send commands from Python

```python
import time
import serial  # pip install pyserial

PORT = "COM3"  # Linux: "/dev/ttyACM0"; macOS: "/dev/cu.usbmodem1101"

with serial.Serial(PORT, 115200, timeout=2) as sdro:
    time.sleep(2)                    # the Arduino resets when the port is opened
    sdro.reset_input_buffer()

    attenuation = 10                 # dB, integer 0-31  ->  gain = 26 - 10 = +16 dB
    sdro.write(f"{attenuation}\n".encode())
    print(sdro.readline().decode().strip())   # expected: Ready
```

### 5.5 Operating notes

- **Wait after connecting.** Opening the port resets the Arduino. Wait about 2 s before the first command, otherwise it is lost.
- **Re-send the setting on every connection.** Do not assume the attenuation set in a previous session is still applied after the port was reopened.
- **Send each command as a single line** (integer plus newline in one write).
- **Send only integers.** Values above 31 are clamped to 31. Text that is not a number is read as `0`, which selects the *highest* gain (+26 dB) and can saturate the receiver.
- **`Ready` confirms that the command was latched by the Arduino**, not that the RF path is powered. If the attenuation does not change at the output, check the +3 V attenuator supply and the J1 wiring.
- **Start with high attenuation** (e.g. `31`) when connecting an unknown signal, then reduce it step by step.

### 5.6 Quick functional check

1. Connect a signal source and a measurement instrument (VNA, spectrum analyzer or oscilloscope) to the SDRO input and output.
2. Send `0`, `10` and `31` in turn.
3. The output level must drop by 10 dB and then by a further 21 dB, on top of the constant ≈ 1.4 dB insertion loss and the +26 dB amplifier gain.

## 6. Checklist

- [ ] +15 V, +3 V and 0 V rails verified
- [ ] Arduino ground verified
- [ ] C16, C8, C4, C2, C1 and LE wiring verified against the pin table
- [ ] Arduino returns `Ready` for commands 0–31
- [ ] RF path characterized with a VNA
- [ ] Serial port identified and attenuation set from a terminal or Python script
- [ ] Output level changes by the expected amount for commands 0, 10 and 31
- [ ] Complete RF chain confirmed before connecting to a receiver

## 7. Troubleshooting

| Symptom | Likely cause | Action |
|---|---|---|
| Each attenuation state appears twice | C1 wired to Arduino pin 1 (serial TX) | Use pin 8 for C1 and pin 9 for LE |
| Port not found, or "access denied" when opening it | Port in use by another program, wrong port, or charge-only USB cable | Close other serial programs; recheck the port name; use a data-capable USB cable |
| No `Ready` response | Wrong baud rate, or no newline sent | Use 115200 baud and a newline-terminated command |
| First command lost after connecting | Arduino auto-reset on serial open | Wait about 2 s after opening the port before sending |
| `Ready` received but output level does not change | Attenuator not powered or J1 wiring fault | Check the +3 V and 0 V attenuator supply and the pin table |
| Output unexpectedly high | A non-numeric command was read as `0` (+26 dB) | Send integers only; start from `31` |
