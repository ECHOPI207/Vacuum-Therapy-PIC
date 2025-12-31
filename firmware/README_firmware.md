# StarVac Firmware Documentation

## Overview
This directory contains the embedded C source code for the StarVac Vacuum Therapy machine. The code is written for **Microchip PIC** microcontrollers using the **mikroC PRO for PIC** compiler.

## Files
*   `starvac.c`: The main source file containing the State Machine, Timer Logic, and Driver calls.

## Code Structure

### 1. State Machine
The system operates using a Finite State Machine (FSM) to ensure safe transitions:
*   `STATE_IDLE`: User configuration (Frequency, Time).
*   `STATE_RUNNING`: Active therapy session.
*   `STATE_FINISHED`: Post-therapy cool-down and alert.

### 2. Timer Logic
*   **Timer0** is configured to generate an interrupt every **1 millisecond**.
*   This precision tick drives:
    *   The Solenoid Frequency Patterns.
    *   The Therapy Countdown Timer.
    *   The Button Debouncing delays (indirectly).

### 3. Solenoid Patterns
The core therapy logic uses `sol_cout` (ms counter) to toggle the solenoid valve:
*   **Mode 1 (Fast)**: 300ms ON / 200ms OFF
*   **Mode 2 (Slow)**: 1000ms ON / 200ms OFF
*   **Mode 3 (Rhythm)**: 500ms ON / 200ms OFF
*   **Mode 4 (Deep)**: 2000ms ON / 500ms OFF

## How to Modify
To add a new frequency pattern:
1.  Increase `MAX_FREQ_MODES` in `starvac.c`.
2.  Add a new `case` in the `Process_Solenoid_Pattern()` function.
3.  Define the ON/OFF timing logic.
