# StarVac — Vacuum Therapy Bench Prototype (2019 B.Sc. Graduation Project)

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Status](https://img.shields.io/badge/status-Bench%20prototype-yellow.svg)
![Platform](https://img.shields.io/badge/platform-PIC%20Microcontroller-green.svg)

**StarVac** is a 2019 B.Sc. graduation project by **Mohamed Mostafa Mohamed** and **Michael Emil**: a PIC-controlled bench prototype that pulses a vacuum pump and an air-release solenoid valve on a timer, to explore automated cupping-style suction patterns.

> **Not for use on people.** This is an uncertified student prototype. It has no pressure sensor, no pressure limit, and no medical certification of any kind. Do not apply it to a person.

---

## What it actually does

- A 12 V diaphragm vacuum pump (rated **-60 kPa**) evacuates the cups.
- A **normally closed** 12 V solenoid valve vents the cups when energised; de-energised, it seals them.
- The firmware pulses the valve in one of four timing patterns (or cycles through them in Auto) for a session of 5–45 minutes, with a vibration motor running alongside.
- `Vent_Cups()` opens the valve for three seconds when a session is stopped, when it ends, and at power-on, so stopping releases the vacuum instead of sealing it in.

## What it does not have

- **No pressure sensor.** Nothing on the board measures the vacuum, so nothing caps it. The pump's -60 kPa rating is the only ceiling, and it is roughly three times the -18 to -20 kPa that regulated moving-cupping work reports using, and twice the -30 kPa at which a photoacoustic study observed capillary rupture and tissue oedema. The actual cup pressure was never measured.
- **No safety interlock.** The STOP button is polled in the main loop; it is not an interrupt and does not cut power to the actuators.
- **No fail-safe on power loss.** The valve is normally closed, so losing power mid-session seals the vacuum in the cups. Only a normally open valve fixes that; see [docs/RISK_ANALYSIS.md](docs/RISK_ANALYSIS.md).
- **No watchdog, no fault detection, no calibration, no clinical testing, no certification** (no FDA, CE, or equivalent).

## Hardware

*   **Microcontroller**: Microchip **PIC16F877A** (8-bit, 8 MHz).
*   **Display**: 16x2 character LCD (mode, elapsed time).
*   **Input**: 4 tactile buttons (Start, Stop, Frequency, Time).
*   **Actuators**: 12 V vacuum pump, normally closed solenoid air-release valve (RC6), vibration motor, buzzer. The pin table in `hardware/HARDWARE_SPEC.md` puts the pump on RC5 and the motor on RC7; the schematics put the pump on RC7 and leave RC5 unwired, with the cooling fan across +12 V and no pin at all. Only the board settles it, and the firmware drives both pins together, so a session starts and stops the pump either way.
*   **Power**: 12 V DC in, regulated to 5 V for logic.

## Firmware

Embedded C (mikroC PRO for PIC), finite state machine, Timer0 1 ms tick.

Valve patterns — named by what the signal does, since energising the normally closed valve **vents** the cups and de-energising it **seals** them:

| Mode | Venting | Sealed |
|---|---|---|
| 1 Fast | 300 ms | 200 ms |
| 2 Slow | 1000 ms | 200 ms |
| 3 Rhythmic | 500 ms | 200 ms |
| 4 Deep | 2000 ms | 500 ms |
| A Auto | cycles modes 1–4 every 30 s | |

## Gallery

| **PCB Design** | **Internal Wiring** |
| :---: | :---: |
| ![PCB Top](images/pcb_top.jpg) <br> ![PCB Bottom](images/pcb_bottom.jpg) | ![Wiring](images/prototype_inside.jpg) |

| **Final Device** | **Bench Result** |
| :---: | :---: |
| ![Device](images/final_device.png) | ![Result](images/cupping_result_2.jpg) |

## Repository Structure
```
Vacuum-Therapy-PIC/
├── firmware/          # Embedded C source
├── hardware/          # BOM, schematics, hardware spec
├── docs/              # Architecture, data sheet, risk analysis, diagrams
├── images/            # Photos of the prototype
└── README.md
```

## License
MIT. The licence covers the code and documentation; it is not a statement that the device is safe or fit for any therapeutic purpose.
