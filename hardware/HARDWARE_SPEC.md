# Hardware Specification & Schematic Guide

## 1. System Overview
The StarVac system uses a **PIC Microcontroller** as the central processing unit. It interfaces with high-voltage (12V/24V) mechanical components via isolation and driver circuits, and provides a low-voltage (5V) user interface.

## 2. Microcontroller Connections (Pinout)

> **The pump and motor rows below disagree with the schematics.** Sheet 2
> shows the net that feeds the pump driver on sheet 4 leaving RC7, and nothing
> on RC5; sheet 5 shows the cooling fan wired straight across +12 V with no
> transistor and no pin. The table is kept as written because only the board
> can settle which is right. RC6, the solenoid, is the same in both.

| Pin | Name | Type | Connects To | Description |
| :--- | :--- | :--- | :--- | :--- |
| **RC0** | `BTN_STOP` | Input (Digital) | Push Button (N.O.) | Pulled down to GND (10kΩ). Active High. |
| **RC1** | `BTN_START` | Input (Digital) | Push Button (N.O.) | Pulled down to GND (10kΩ). Active High. |
| **RC2** | `BTN_FREQ` | Input (Digital) | Push Button (N.O.) | Pulled down to GND (10kΩ). Active High. |
| **RC3** | `BTN_TIME` | Input (Digital) | Push Button (N.O.) | Pulled down to GND (10kΩ). Active High. |
| **RC5** | `FAN_OUT` | Output (Digital) | Relay / MOSFET | Controls Main Vacuum Pump. |
| **RC6** | `SOL_OUT` | Output (Digital) | Relay / MOSFET | Controls Air Release Solenoid. |
| **RC7** | `MOT_OUT` | Output (Digital) | Relay / MOSFET | Controls Vibration Motor. |
| **RD0** | `BUZZER` | Output (Digital) | Piezo Buzzer | Audible Feedback (Active High). |
| **RB0-3** | `LCD_D4-7` | Output (Digital) | LCD Module | 4-bit Data Bus. |
| **RB4** | `LCD_RS` | Output (Digital) | LCD Module | Register Select. |
| **RB5** | `LCD_EN` | Output (Digital) | LCD Module | Enable Signal. |
| **OSC1/2**| `CRYSTAL` | Analog | 8MHz Crystal | With 22pF Capacitors to GND. |
| **MCLR** | `RESET` | Input | Reset Circuit | 10kΩ Pull-up to 5V. |

## 3. Circuit Descriptions

### A. Power Supply Unit (PSU)
*   **Input**: 12V DC Adapter (2A min).
*   **Regulation**: LM7805 Linear Regulator to provide +5V for MCU and LCD.
*   **Filtering**: 
    *   470µF / 25V Capacitor on 12V line.
    *   100µF / 16V Capacitor on 5V line.
    *   0.1µF Ceramic Capacitors near MCU VCC/GND pins.

### B. Driver Circuits (Pump, Solenoid, Motor)
*   **Type**: Low-Side Switching (N-Channel MOSFET or Relay).
*   **Protection**: Flyback Diode (1N4007) across the inductive load (Pump/Solenoid) to prevent back-EMF damage.
*   **Components**:
    *   Transistor: TIP122 (Darlington) or IRFZ44N (MOSFET).
    *   Base Resistor: 1kΩ (between MCU Pin and Transistor Base/Gate).
    *   Relay (Optional): 12V SPDT Relay if isolation is preferred.

### C. User Interface (UI)
*   **Buttons**: 
    *   Configuration: Active High.
    *   Resistors: 10kΩ Pull-down resistors required on RC0-RC3.
*   **LCD**:
    *   Standard 16x2 Character LCD (Blue/White).
    *   Potentiometer (10kΩ) on pin `V0` for contrast adjustment.
    *   Backlight (A/K) connected to 5V (via 220Ω resistor).

### D. Audio (Buzzer)
*   **Type**: Active Piezo Buzzer (5V).
*   **Connection**: Direct drive from RD0 (if <20mA) or via NPN transistor (BC547).

## 4. Bill of Materials (BOM) - Key Components

| Component | Quantity | Value/Rating | Notes |
| :--- | :--- | :--- | :--- |
| PIC MCU | 1 | PIC16F877A / PIC18F4550 | 40-Pin DIP |
| Crystal | 1 | 8.000 MHz | HC-49S |
| Capacitors | 2 | 22pF | Ceramic (for Crystal) |
| Regulator | 1 | LM7805 | +5V output |
| MOSFETs | 3 | IRFZ44N / TIP122 | Load Drivers |
| Diodes | 3 | 1N4007 | Flyback Protection |
| LCD | 1 | 16x2 Character | HD44780 Compatible |
| Resistors | 4 | 10kΩ | Pull-down |
| Buttons | 4 | Tactile Switch | 6x6mm |
| Connector | 1 | DC Jack | 2.1mm (Power) |
