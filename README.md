# StarVac - Professional Vacuum Therapy System

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Status](https://img.shields.io/badge/status-Prototype-yellow.svg)
![Platform](https://img.shields.io/badge/platform-PIC%20Microcontroller-green.svg)

**StarVac** is an embedded medical prototype designed to provide automated vacuum therapy (cupping) for physiotherapy and cosmetic applications. It features a robust control system that manages suction pressure, rhythmic pulsing, and safety limits.

---

## 🔹 1. Project Concept
### What does it do?
The device creates controlled negative pressure (vacuum) on the skin using specialized cups. It alternates between "Suction" and "Release" phases to simulate manual massage.

### Problem Solved
Manual vacuum therapy (cupping) is labor-intensive and inconsistent. StarVac automates the process, ensuring precise timing, consistent rhythm, and safety, allowing therapists to treat multiple areas simultaneously.

### Why?
To provide a low-cost, open-source alternative to expensive commercial vacuum therapy machines for educational and prototype development.

---

## 🔹 2. Hardware Architecture
The system is built on a modular PCB design:

*   **Microcontroller**: Microchip **PIC16F877A** (8-bit, 8MHz).
*   **Display**: 16x2 Character LCD for real-time status (Mode, Timer, Alerts).
*   **Input**: 4 Tactile Buttons (Start, Stop, Frequency Select, Time Select).
*   **Actuators**:
    *   **Vacuum Pump (12V)**: Generates suction.
    *   **Solenoid Valve (12V)**: Controls the "Release" phase.
    *   **Vibration Motor**: Adds physical massage.
*   **Power**: 12V DC input regulated to 5V for logic circuits.

---

## 🔹 3. Firmware Logic
The firmware is written in **Embedded C** and utilizes a Finite State Machine (FSM):

*   **Timekeeping**: Uses **Timer0** interrupts (1ms precision) for accurate countdowns and solenoid timing.
*   **Solenoid Control**:
    *   The solenoid toggles ON/OFF based on the selected "Frequency Mode".
    *   Example (Fast Mode): 300ms Suction / 200ms Release.
*   **Safety Logic**:
    *   **Debouncing**: 200ms software delay prevents false button triggers.
    *   **Emergency Stop**: Immediate interrupt of all actuators via the "STOP" button.

---

## 🔹 4. How to Operate
1.  **Power On**: The LCD initializes and displays the "SET PARAMS" screen.
2.  **Select Frequency**: Press `BTN_FREQ` to cycle through modes:
    *   Mode 1: Fast (Surface)
    *   Mode 2: Slow (Deep)
    *   Mode 3: Rhythm
    *   Mode 4: Intense
    *   **Mode A**: Auto-Cycle (Changes pattern every 30s).
3.  **Select Time**: Press `BTN_TIME` to set duration (5 - 45 minutes).
4.  **Start**: Press `BTN_START`. The pump and solenoid will begin the selected pattern.
5.  **Stop**: Press `BTN_STOP` at any time to release pressure and end the session.

---

## 🔹 5. Gallery

| **PCB Design** | **Internal Wiring** |
| :---: | :---: |
| ![PCB Top](images/pcb_top.jpg) <br> ![PCB Bottom](images/pcb_bottom.jpg) | ![Wiring](images/prototype_inside.jpg) |

| **Final Device** | **In Action** |
| :---: | :---: |
| ![Device](images/final_device.png) | ![Result](images/cupping_result_2.jpg) |

---

## 🔹 6. Limitations & Disclaimer
*   **Educational Use Only**: This project is a prototype and has **not** been certified by the FDA or CE for medical use.
*   **Power Limits**: Designed for small 12V pumps; larger pumps require upgraded MOSFET drivers.
*   **Safety**: Ensure proper electrical isolation when handling 12V/24V components.

---

## 📂 Repository Structure
```
StarVac-Vacuum-Therapy/
│
├── firmware/          # Source Code (C) and Hex files
├── hardware/          # BOM, Schematics (PDF/Images)
├── docs/              # Flowcharts, Block Diagrams, Presentation
├── images/            # Photos of the prototype
└── README.md          # This file
```

## 📜 License
This project is licensed under the **MIT License**.
