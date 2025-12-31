# Bill of Materials (BOM)

## Core Components

| Item | Component | Specification | Quantity | Notes |
| :--- | :--- | :--- | :--- | :--- |
| 1 | **Microcontroller** | PIC16F877A / PIC18F4550 | 1 | 40-Pin DIP Package |
| 2 | **Crystal Oscillator** | 8.000 MHz | 1 | HC-49S Profile |
| 3 | **Capacitors** | 22pF | 2 | Ceramic (for Crystal) |
| 4 | **LCD Display** | 16x2 Character LCD | 1 | HD44780 Compatible, Blue Backlight |
| 5 | **Voltage Regulator** | LM7805 | 1 | +5V Output, TO-220 |

## Power & Actuation

| Item | Component | Specification | Quantity | Notes |
| :--- | :--- | :--- | :--- | :--- |
| 6 | **Vacuum Pump** | 12V DC Diaphragm Pump | 1 | High Torque, -60kPa suction |
| 7 | **Solenoid Valve** | 12V DC, Normally Closed | 1 | Air release valve |
| 8 | **Power Transistor** | IRFZ44N (MOSFET) or TIP122 | 3 | For Pump, Solenoid, Motor |
| 9 | **Flyback Diode** | 1N4007 | 3 | Protection for inductive loads |
| 10 | **Vibration Motor** | 12V DC Eccentric Mass | 1 | Optional (for massage) |
| 11 | **Power Supply** | 12V / 3A DC Adapter | 1 | External brick |

## User Interface & Passive

| Item | Component | Specification | Quantity | Notes |
| :--- | :--- | :--- | :--- | :--- |
| 12 | **Push Buttons** | 6x6mm Tactile Switch | 4 | Start, Stop, Freq, Time |
| 13 | **Resistors** | 10kΩ | 5 | Pull-down (Buttons) + Reset |
| 14 | **Resistors** | 1kΩ | 3 | Base/Gate Resistors |
| 15 | **Potentiometer** | 10kΩ Trimpot | 1 | LCD Contrast |
| 16 | **Buzzer** | 5V Active Piezo | 1 | Audio feedback |
| 17 | **Capacitor** | 470µF / 25V | 1 | Power filtering |
