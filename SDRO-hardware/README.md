# SDRO: Hardware Replication Guide

**Single-channel dynamic range optimizer (SDRO) for low-field MRI receiver systems. Hardware build, Arduino firmware and standalone serial use.**

MRILab · Institute for Instrumentation in Molecular Imaging (i3M) · CSIC – Universitat Politècnica de València · Valencia, Spain

---

SDRO is an RF gain-adjustment module placed in the receive chain of a low-field MRI scanner, between the low-noise preamplifier and the digitizer. A digital step attenuator (0–31 dB) followed by a fixed-gain amplifier is set by an Arduino over a USB serial link, so that the acquired signal can be placed well inside the range of the analog-to-digital converter.

This repository contains **the hardware replication material only**: the RF chain, power distribution, Arduino wiring and firmware, characterization, and how to control the device from any computer over a serial port. The MaRGE software that drives SDRO automatically (gain algorithm, sequence, MaRGE integration) is documented separately: [SDRO software documentation](https://github.com/Maria602/Single-channel-Dynamic-Range-Optimizer-for-low-field-MRI-receiver-systems-SDRO-/tree/SDRO/sdro-documentation).

![MRI receive chain with the SDRO module](images/fig01_receive_chain.png)

*Figure 1. SDRO within the MRI receive chain.*

> SDRO is a research prototype and not a medical device. The design is provided as is, without warranty. The power-supply enclosure contains mains-powered parts; see the safety note in [`docs/hardware.md`](docs/hardware.md).

## Key specifications

| | |
|---|---|
| Digital step attenuator | Mini-Circuits ZX76-31A-PPS+, 0–31 dB, 1 dB steps |
| Fixed-gain amplifier | Mini-Circuits ZFL-1000LN+, nominal +26 dB |
| Controller | Arduino Uno, USB serial, 115200 baud |
| Nominal gain range | −5 dB to +26 dB (`gain = 26 − attenuation`) |
| Measured step accuracy | Within ±0.05 dB of the set value after insertion-loss correction (VNA, all 32 states) |

## Documentation

| Document | Contents |
|---|---|
| [`docs/hardware.md`](docs/hardware.md) | RF chain, bias tees, power distribution, Arduino wiring, grounding, characterization |
| [`docs/replication_guide.md`](docs/replication_guide.md) | Build, firmware, characterization, standalone serial use, checklist, troubleshooting |
| [`bom/BOM.md`](bom/BOM.md) | Bill of materials |
| [`firmware/`](firmware/) | Arduino firmware and serial protocol |
| [`characterization/`](characterization/) | VNA S21 measurements for all 32 attenuation states |
| [`schematics/`](schematics/) | Index of the system diagrams |

## Repository structure

```text
SDRO/
├── README.md
├── LICENSE
├── docs/
│   ├── hardware.md
│   └── replication_guide.md
├── images/
├── bom/
├── schematics/
├── characterization/
└── firmware/
    └── SDRO_Arduino/
```

## Quick start

1. Build the hardware following the [replication guide](docs/replication_guide.md#2-build).
2. Upload [`firmware/SDRO_Arduino/SDRO_Arduino.ino`](firmware/SDRO_Arduino/SDRO_Arduino.ino) to the Arduino Uno.
3. Connect the Arduino by USB and send integers 0–31 at 115200 baud; the board answers `Ready` ([serial control](docs/replication_guide.md#5-using-sdro-independently-serial-control)).

## Questions and feedback

For questions, corrections or build reports, please open an issue in this repository.

## License

Released under the MIT License; see the `LICENSE` file in the repository root.
