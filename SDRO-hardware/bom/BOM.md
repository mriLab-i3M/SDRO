# Bill of Materials

| Item | Part | Qty | Function |
|---|---|---:|---|
| Digital step attenuator | Mini-Circuits ZX76-31A-PPS+ | 1 | 0–31 dB, 1 dB steps |
| Attenuator control cable | Mini-Circuits ZX76-WP+ | 1 | Attenuator J1 interface to Arduino |
| RF amplifier | Mini-Circuits ZFL-1000LN+ | 1 | Fixed gain, nominal +26 dB |
| Bias tee | Mini-Circuits ZFBT-4R2GW-FT+ | 4 | DC injection on the RF/DC lines |
| Microcontroller | Arduino Uno | 1 | Attenuator control |
| Linear power supply | +15 V / 0 V (−15 V output unused) | 1 | Main supply |
| DC-DC converter | +15 V → +3 V | 1 | Attenuator supply |
| Panel-mount connector | Carries +15 V, 0 V, +3 V, 0 V | 1 | Power entry to the SDRO enclosure |
| USB cable | Shielded, Arduino to computer | 1 | Serial control and chassis-ground reference |
| Enclosures | Die-cast aluminium | 2 | SDRO enclosure and power-supply enclosure |

Manufacturer part numbers and supplier references are listed for the RF and control components. The model of the linear supply, DC-DC converter, connectors, cabling and enclosures is not specified in this repository; use parts that provide the voltages and functions given in [`docs/hardware.md`](../docs/hardware.md).
