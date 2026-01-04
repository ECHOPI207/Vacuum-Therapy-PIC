# Technical Data Sheet: StarVac V1.0

## 1. General Specifications
*   **Product Name**: StarVac Vacuum Therapy Controller
*   **Model Number**: SV-PROTO-001
*   **Firmware Version**: 1.0.0
*   **MCU Architecture**: 8-bit RISC (Microchip PIC)
*   **Power Input**: 12V DC ± 10%, 3A Max
*   **Operating Temperature**: 10°C to 40°C

## 2. Timing & Control Parameters

### Frequency Modes
| Mode ID | Name | Pulse ON (Suction) | Pulse OFF (Release) | Duty Cycle | Frequency (Approx) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **1** | Fast | 300 ms | 200 ms | 60% | 2.0 Hz |
| **2** | Slow | 1000 ms | 200 ms | 83% | 0.8 Hz |
| **3** | Rhythmic | 500 ms | 200 ms | 71% | 1.4 Hz |
| **4** | Deep | 2000 ms | 500 ms | 80% | 0.4 Hz |

### Timer Specifications
*   **Resolution**: 1 second
*   **Accuracy**: ±0.5% (Crystal Dependent)
*   **Range**: 5 minutes to 45 minutes
*   **Step Size**: 5 minutes

## 3. Electrical Characteristics

| Parameter | Symbol | Min | Typ | Max | Unit |
| :--- | :--- | :--- | :--- | :--- | :--- |
| Supply Voltage | Vcc | 11.0 | 12.0 | 14.0 | V |
| Logic Voltage | Vdd | 4.8 | 5.0 | 5.2 | V |
| Standby Current | Istb | - | 50 | - | mA |
| Active Current (Pump ON) | Iact | - | 1.5 | 2.5 | A |
| GPIO Output Current | Iio | - | - | 25 | mA |
| Solenoid Drive Current | Isol | - | 0.5 | 1.0 | A |

## 4. Mechanical Interface
*   **Vacuum Port**: 6mm OD Hose Barb
*   **Enclosure**: ABS Plastic (Recommended IP40)
*   **Cooling**: Active Air Cooling required for Pump

## 5. Software Logic (Auto Mode)
The "Auto" cycle is a state machine that transitions based on internal timer.
*   **T = 0s - 30s**: Mode 1 (Warm up)
*   **T = 30s - 60s**: Mode 2 (Deep)
*   **T = 60s - 90s**: Mode 3 (Rhythmic)
*   **T = 90s - 120s**: Mode 4 (Intense)
*   *(Repeats loop)*
