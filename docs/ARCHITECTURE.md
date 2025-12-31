# System Architecture & Logic

## 1. Block Diagram Description

The **StarVac** system is designed as a closed-loop control system where the user inputs desired therapy parameters, and the microcontroller orchestrates the mechanical actuators to deliver the therapy.

*   **Input Stage**:
    *   Four tactile push buttons provide the user interface.
    *   Signals are debounced via software (200ms delay) to prevent false triggering.
*   **Processing Stage (PIC MCU)**:
    *   **Core Logic**: A Finite State Machine (FSM) manages the system states (`IDLE`, `RUNNING`, `FINISHED`).
    *   **Timing**: A hardware timer (`Timer0`) generates precise 1ms interrupts. This time base drives the countdown timer and the solenoid frequency generation.
*   **Output Stage**:
    *   **Visual**: A 16x2 Character LCD displays the current mode, set time, and remaining time.
    *   **Audio**: A Piezo buzzer provides feedback for button presses and alarms.
    *   **Actuation**:
        *   **Vacuum Pump (Fan)**: Provides continuous negative pressure.
        *   **Solenoid Valve**: Pulses ON/OFF to create the rhythmic suction effect (Release/Hold).
        *   **Vibration Motor**: Provides physical massage (Continuous or Pulsed).

## 2. Firmware Logic Flow

### State Machine
The firmware operates on a simple but robust state machine:

1.  **STATE_IDLE**:
    *   System is powered but actuators are OFF.
    *   User can adjust **Frequency** (Mode 1-5) and **Time** (5-45 mins).
    *   LCD shows "SET PARAMS".
    *   Pressing `START` transitions to `STATE_RUNNING`.

2.  **STATE_RUNNING**:
    *   Pump and Motor turn ON.
    *   Countdown timer begins decrementing.
    *   **Solenoid Logic**: The selected pattern is executed.
        *   *If Mode 5 (Auto) is selected:* The system automatically cycles through Modes 1-4 every 30 seconds.
    *   LCD updates every second with remaining time.
    *   Pressing `STOP` immediately transitions to `STATE_IDLE` (Emergency Stop).
    *   When Timer reaches 0, transitions to `STATE_FINISHED`.

3.  **STATE_FINISHED**:
    *   All actuators turn OFF.
    *   "THERAPY DONE" message is displayed.
    *   Audible alarm sounds (3 beeps).
    *   System automatically resets to `STATE_IDLE` after 2 seconds.

## 3. Solenoid Frequency Patterns

The therapeutic effect is achieved by pulsing the solenoid valve to release vacuum pressure rhythmically.

| Mode | Name | Logic (ON/OFF) | Description |
| :--- | :--- | :--- | :--- |
| **1** | Fast Pulse | 300ms / 200ms | Rapid stimulation for surface circulation. |
| **2** | Slow Pulse | 1000ms / 200ms | Deep tissue hold and release. |
| **3** | Rhythmic | 500ms / 200ms | Balanced rhythm for relaxation. |
| **4** | Deep | 2000ms / 500ms | Long suction periods for intensive therapy. |
| **5** | **AUTO** | **Variable** | Cycles through Modes 1 -> 4, changing every 30s. |

## 4. Timer Configuration (Technical)

*   **Oscillator**: 8 MHz
*   **Instruction Cycle**: $4 / F_{osc} = 0.5 \mu s$
*   **Timer0 Prescaler**: 1:8
*   **Timer0 Preload**: 6
*   **Interrupt Calculation**:
    $$ T = (256 - 6) \times 8 \times 0.5 \mu s = 1000 \mu s = 1.0 ms $$
    This ensures millisecond-level precision for all therapy operations.
