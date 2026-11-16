# SDRO Hardware

This document describes the SDRO hardware: RF chain, bias-tee DC distribution, power supply, Arduino control interface, grounding, and RF characterization.

> **Scope and safety.** SDRO is a research prototype developed at MRILab (i3M, CSIC–UPV) and is not a medical device. The power-supply enclosure contains mains-powered parts (IEC connector, linear supply); wiring and testing of mains-connected parts must be done by a suitably qualified person, and the output rails should be verified before any RF hardware is connected. The design is provided as is, without warranty (see [`LICENSE`](../LICENSE)).

## 1. System overview

The SDRO enclosure sits in the receive chain after the 45 dB low-noise preamplifier of the MRI system and before the Red Pitaya ADC:

```text
RF coil → Low-noise preamplifier (45 dB) → SDRO [attenuator 0–31 dB → amplifier +26 dB] → Red Pitaya ADC → MaRGE reconstruction
```

![MRI receive chain with the SDRO module](../images/fig01_receive_chain.png)

*Figure 1. SDRO within the MRI receive chain.*

The Red Pitaya is the acquisition board of the scanner, and MaRGE is its control and reconstruction software. SDRO only changes the gain of the analog signal before digitization; it can also be used independently of MaRGE (see the [replication guide](replication_guide.md#5-using-sdro-independently-serial-control)).

The hardware is split into two enclosures:

- **SDRO enclosure**: RF chain (attenuator, amplifier), bias tees, Arduino Uno.
- **Power-supply enclosure**: linear supply and DC-DC converter, feeding the SDRO enclosure through a terminal block / panel-mount connector.

![SDRO enclosure](../images/fig04_sdro_enclosure.png)

*Figure 2. SDRO enclosure interior: bias tees, attenuator, RF amplifier, ZX76-WP+ control cable and Arduino Uno.*

## 2. RF signal chain

The input RF signal passes through the digital step attenuator and then the fixed-gain amplifier. DC power for both devices is delivered over the RF/DC lines through bias tees.

![RF and DC connections](../images/fig02_rf_dc_connection.png)

*Figure 3. RF signal chain and DC bias distribution. The Arduino drives the attenuator; the computer controls the Arduino over USB.*

| Component | Part | Function |
|---|---|---|
| Digital step attenuator | Mini-Circuits ZX76-31A-PPS+ | 0–31 dB in 1 dB steps, parallel control |
| Control cable | Mini-Circuits ZX76-WP+ accessory cable | Seven conductors from the attenuator J1 interface to the Arduino |
| RF amplifier | Mini-Circuits ZFL-1000LN+ | Fixed gain, nominal +26 dB, powered continuously |
| Controller | Arduino Uno | Converts serial commands into attenuator control bits |

### Gain model

With attenuation *A* set on the attenuator (0 ≤ *A* ≤ 31 dB):

```text
G_nominal (dB) = 26 − A
```

| Attenuation (dB) | Nominal gain (dB) |
|---:|---:|
| 0 | +26 |
| 5 | +21 |
| 10 | +16 |
| 20 | +6 |
| 26 | 0 |
| 31 | −5 |

This nominal relation does not include the attenuator insertion loss (≈ 1.4 dB, Section 7), which is constant across all settings and therefore does not affect the relative gain steps.

## 3. Bias tees and DC distribution

Four bias-tee paths carry the DC supply lines into the RF/DC network. Each bias tee separates the RF path (AC-coupled, terminated to ground) from the DC path (inductive).

| Bias tee | Carries | Powers |
|---|---|---|
| 1 | +3 V | Attenuator supply |
| 2 | 0 V | Attenuator ground |
| 3 | +15 V | Amplifier supply (Vdd) |
| 4 | 0 V | Amplifier ground |

The RF port of each bias tee goes to ground (RF-GND); this is a termination, not a signal connection.

## 4. Power distribution

![Power distribution](../images/fig03_power_distribution.png)

*Figure 4. Power distribution from the linear supply to the SDRO enclosure.*

The linear power supply provides +15 V and 0 V (a −15 V output exists but is not used). The +15 V rail is used twice: directly for the amplifier, and through a DC-DC converter (+15 V → +3 V) for the attenuator. The 0 V rail serves as common reference. The four lines (+15 V, 0 V, +3 V, 0 V) are brought to a panel-mount connector and enter the SDRO enclosure.

![Power-supply enclosure](../images/fig05_power_supply_box.png)

*Figure 5. Power-supply enclosure: IEC connector, linear supply, DC-DC converter and terminal block.*

## 5. Arduino control interface

The attenuator is controlled through five binary-weighted bits (C16, C8, C4, C2, C1 = 16, 8, 4, 2, 1 dB) and a Latch Enable (LE) line. Any integer attenuation from 0 to 31 dB is set by writing the corresponding 5-bit value and pulsing LE.

| Arduino pin | Function | Wire colour | J1 pin |
|---:|---|---|---|
| 7 | C16 (16 dB) | Blue | J1-5 |
| 6 | C8 (8 dB) | Brown | J1-9 |
| 5 | C4 (4 dB) | Orange | J1-8 |
| 4 | C2 (2 dB) | Red | J1-10 |
| 8 | C1 (1 dB) | Yellow | J1-2 |
| 9 | LE (Latch Enable) | White | J1-1 |
| GND | Ground | Black | J1-6 |

![Arduino wiring](../images/fig06_arduino_wiring.png)

*Figure 6. ZX76-WP+ control cable wired to the Arduino terminal block.*

> **Pin assignment note.** Arduino pins 0 and 1 are the serial RX/TX lines of the Uno and must not be used for control signals while the USB serial link is active. In an early version C1 was assigned to pin 1; concurrent serial traffic corrupted the least significant bit, so every attenuation state appeared twice. Moving C1 to pin 8 and LE to pin 9 resolved this.

## 6. Grounding

Two ground references are used and should not be confused:

- **RF ground**: the grounded RF port of each bias tee, part of the RF path.
- **Chassis ground**: the enclosure ground, bonded to the shield of the USB cable between the Arduino and the host computer, giving a common reference between the enclosure and the computer.

## 7. RF characterization

The attenuation response of all 32 states was measured with a vector network analyzer (|S21|). Raw values are in [`characterization/vna_s21_attenuation_states.csv`](../characterization/vna_s21_attenuation_states.csv).

![VNA characterization](../images/fig08_vna_characterization.png)

*Figure 7. Measured attenuation versus setting (left) and deviation from the set value after removing the insertion loss (right).*

- A constant offset of about **−1.37 dB** is present in every state, including the 0 dB setting, consistent with the specified typical insertion loss of 1.4 dB. It is taken from the 0 dB state (|S21| = −1.38 dB measured).
- The applied attenuation at setting *n* is `A_n = −S21_n − IL`, with S21 in dB (negative values) and IL = 1.37 dB.
- After this correction every state is within **±0.05 dB** of the set value (mean absolute deviation 0.03 dB), inside the manufacturer's ±0.1 dB specification for DC–1 GHz.
