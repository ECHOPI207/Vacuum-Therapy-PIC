// =============================================================================
// Project: StarVac - Vacuum Therapy Machine Firmware
// Platform: PIC Microcontroller (mikroC PRO for PIC)
// Author:   Mohamed Mostafa Mohamed & Michael Emil
// =============================================================================

// --- Hardware Definitions ---
//
// Which pin drives the pump is not settled, so these keep their original
// names. hardware/HARDWARE_SPEC.md says RC5 drives the pump and RC7 the
// vibration motor. The schematics say something else:
//   hardware/schematic/3. solenoid_driver.jpg  RC6 -> PC817 -> TIP31C -> SOLE(+/-)
//   hardware/schematic/4. pump_driver.png      net MOTOR -> PC817 -> relay K1
//   hardware/schematic/2. Microcontroller.jpg  net MOTOR leaves RC7; RC5 is unwired
//   hardware/schematic/5. fan_driver.jpg       fan sits across +12V and GND,
//                                              with no transistor and no pin
// Read together, the pump hangs off RC7 and RC5 goes nowhere. Only the board
// itself can settle it, so nothing here asserts either reading.
//
// It does not change what the firmware does: a session sets both RC5 and RC7,
// and stopping, finishing or resetting clears both, so the pump starts and
// stops with the session on either wiring. RC6 is the solenoid in the
// schematic, in the spec and in the code, so the venting below is unaffected.
//
// Outputs
#define fan         PORTC.RC5  // spec: vacuum pump; schematic: unwired
#define solenoid    PORTC.RC6  // air-release valve, normally closed
#define motor       PORTC.RC7  // spec: vibration motor; schematic: pump relay
#define buzzer      PORTD.RD0

// Inputs (Buttons)
#define BTN_STOP    PORTC.RC0
#define BTN_START   PORTC.RC1
#define BTN_FREQ    PORTC.RC2
#define BTN_TIME    PORTC.RC3

// --- Constants & Configuration ---
#define MAX_FREQ_MODES  5   // 1-4: Manual, 5: Auto
#define MAX_TIME_MINS   45  // Maximum therapy time
#define DEBOUNCE_MS     200 // Button debounce time

// --- State Machine ---
typedef enum {
    STATE_IDLE,
    STATE_RUNNING,
    STATE_FINISHED
} MachineState;

// --- Global Variables ---
MachineState current_state = STATE_IDLE;

// Timing Variables (Volatile for ISR)
volatile unsigned int  one_sec_counter = 0;

// Therapy Variables
unsigned short secnd = 0;
unsigned short minit = 0;
unsigned short freq_val = 1;   // 1-4, 5=Auto
unsigned short ti_val = 15;    // Default 15 mins
unsigned int   sol_cout = 0;   // Solenoid pattern counter (ms based)

// Auto Mode Variables
unsigned short auto_sub_mode = 1;       // Which pattern currently running in Auto
unsigned int   auto_switch_timer = 0;   // Timer to switch patterns

// Display Flags
bit update_lcd;
bit update_static_text;

// LCD Module Connections
sbit LCD_RS at RB4_bit;
sbit LCD_EN at RB5_bit;
sbit LCD_D4 at RB0_bit;
sbit LCD_D5 at RB1_bit;
sbit LCD_D6 at RB2_bit;
sbit LCD_D7 at RB3_bit;

sbit LCD_RS_Direction at TRISB4_bit;
sbit LCD_EN_Direction at TRISB5_bit;
sbit LCD_D4_Direction at TRISB0_bit;
sbit LCD_D5_Direction at TRISB1_bit;
sbit LCD_D6_Direction at TRISB2_bit;
sbit LCD_D7_Direction at TRISB3_bit;

// --- Function Prototypes ---
void Init_System(void);
void Init_Timer0(void);
void Update_LCD_Idle(void);
void Update_LCD_Running(void);
void Handle_Buttons(void);
void Process_Solenoid_Pattern(void);
void Beep(unsigned short duration_ms);
void Vent_Cups(void);

// --- Interrupt Service Routine ---
// Timer0 Configured for 1ms Interrupt (at 8MHz)
// Prescaler 1:8, Preload 6 -> (256-6)*8*0.5us = 1000us
void interrupt() {
    if (TMR0IF_bit) {
        TMR0IF_bit = 0;
        TMR0 = 6;       // Reload for 1ms

        if (current_state == STATE_RUNNING) {
            one_sec_counter++;
            sol_cout++; // Increment solenoid pattern counter (1 tick = 1ms)
            
            // Handle Auto Mode switching (every 30 seconds)
            if (freq_val == 5) {
                auto_switch_timer++;
            }
            
            // 1 Second Logic
            if (one_sec_counter >= 1000) {
                one_sec_counter = 0;
                secnd++;
                update_lcd = 1; // Trigger LCD update
                
                if (secnd >= 60) {
                    secnd = 0;
                    minit++;
                }
            }
        }
    }
}

// --- Initialization ---
void Init_Timer0() {
    // Option Register: Prescaler 1:8, Internal Clock
    // PS2=0, PS1=1, PS0=0 -> 010 (1:8)
    // PSA=0 (Prescaler assigned to TMR0)
    // T0CS=0 (Internal Instruction Cycle)
    OPTION_REG = 0b10000010; 
    TMR0 = 6;
    INTCON = 0xA0; // GIE + TMR0IE
}

void Init_System() {
    PORTC = 0;
    PORTD = 0;
    TRISC = 0b00001111; // RC0-RC3 Inputs, RC4-RC7 Outputs
    TRISD = 0b00000000; // All Output

    Init_Timer0();
    LCD_Init();
    LCD_Cmd(_LCD_CLEAR);
    LCD_Cmd(_LCD_CURSOR_OFF);
    
    // Welcome Screen
    LCD_Out(1, 1, "*StarVac - PRO*");
    LCD_Out(2, 1, "Initializing...");
    Delay_ms(1000);
    
    Vent_Cups();       // Release any vacuum left from before power-off
    current_state = STATE_IDLE;
    update_static_text = 1;
    update_lcd = 1;
}

// --- Solenoid Patterns ---
// Adjusted to use ms logic for smoother operation
// The valve is normally closed, so solenoid = 1 VENTS the cups and
// solenoid = 0 SEALS them under vacuum. Phases are named by that.
// Mode 1: Fast Pulse (300ms venting, 200ms sealed)
// Mode 2: Slow Pulse (1000ms venting, 200ms sealed)
// Mode 3: Rhythmic (500ms venting, 200ms sealed)
// Mode 4: Deep (2000ms venting, 500ms sealed)

void Process_Solenoid_Pattern() {
    unsigned short mode_to_run = freq_val;
    
    // Handle Auto Mode Logic
    if (freq_val == 5) {
        // Switch pattern every 30 seconds (30000ms)
        if (auto_switch_timer > 30000) {
            auto_switch_timer = 0;
            auto_sub_mode++;
            if (auto_sub_mode > 4) auto_sub_mode = 1;
        }
        mode_to_run = auto_sub_mode;
    }

    // Apply Pattern
    switch (mode_to_run) {
        case 1: // Fast
            if (sol_cout < 300) solenoid = 1;
            else if (sol_cout < 500) solenoid = 0;
            else sol_cout = 0;
            break;
            
        case 2: // Slow
            if (sol_cout < 1000) solenoid = 1;
            else if (sol_cout < 1200) solenoid = 0;
            else sol_cout = 0;
            break;
            
        case 3: // Rhythmic
            if (sol_cout < 500) solenoid = 1;
            else if (sol_cout < 700) solenoid = 0;
            else sol_cout = 0;
            break;
            
        case 4: // Deep
            if (sol_cout < 2000) solenoid = 1;
            else if (sol_cout < 2500) solenoid = 0;
            else sol_cout = 0;
            break;
            
        default:
            solenoid = 0;
            break;
    }
}

// --- UI Functions ---
void Update_LCD_Idle() {
    char txt[7];
    
    if (update_static_text) {
        LCD_Cmd(_LCD_CLEAR);
        LCD_Out(1, 1, "SET PARAMS:");
        LCD_Out(2, 1, "F:   T:   m");
        update_static_text = 0;
    }
    
    if (update_lcd) {
        // Display Frequency
        if (freq_val == 5) {
            LCD_Out(2, 3, "A"); // Auto
        } else {
            ShortToStr(freq_val, txt);
            LCD_Out(2, 3, Ltrim(txt));
        }

        // Display Time
        ShortToStr(ti_val, txt);
        LCD_Out(2, 8, Ltrim(txt));
        
        update_lcd = 0;
    }
}

void Update_LCD_Running() {
    char txt[7];
    
    if (update_static_text) {
        LCD_Cmd(_LCD_CLEAR);
        LCD_Out(1, 1, "RUNNING...");
        LCD_Out(2, 1, "T:     M:");
        update_static_text = 0;
    }

    if (update_lcd) {
        // Display Time Elapsed (MM:SS)
        ShortToStr(minit, txt);
        LCD_Out(2, 3, Ltrim(txt));
        LCD_Out_CP(":");
        ShortToStr(secnd, txt);
        if (secnd < 10) LCD_Out_CP("0"); // Leading zero
        LCD_Out_CP(Ltrim(txt));
        
        // Display Current Mode
        if (freq_val == 5) {
             LCD_Out(2, 11, "A-");
             ShortToStr(auto_sub_mode, txt);
             LCD_Out_CP(Ltrim(txt));
        } else {
             ShortToStr(freq_val, txt);
             LCD_Out(2, 11, Ltrim(txt));
        }
        
        update_lcd = 0;
    }
}

void Beep(unsigned short duration_ms) {
    buzzer = 1;
    Vdelay_ms(duration_ms); // Use Vdelay for variable delay
    buzzer = 0;
}

// The air-release valve is normally closed: de-energising it seals
// whatever vacuum is in the cups. Venting means energising it.
void Vent_Cups() {
    fan = 0;
    motor = 0;
    solenoid = 1;      // Valve open: cups vent to atmosphere
    Delay_ms(3000);
    solenoid = 0;      // Valve closed again
}

void Handle_Buttons() {
    // START Button (RC1)
    if (BTN_START == 1 && current_state == STATE_IDLE) {
        Beep(100);
        Delay_ms(DEBOUNCE_MS); // Debounce
        
        // Reset Counters
        secnd = 0;
        minit = 0;
        one_sec_counter = 0;
        sol_cout = 0;
        auto_switch_timer = 0;
        auto_sub_mode = 1;
        
        // Hardware ON
        fan = 1;
        motor = 1;
        
        current_state = STATE_RUNNING;
        update_static_text = 1;
        update_lcd = 1;
    }
    
    // STOP Button (RC0)
    else if (BTN_STOP == 1) {
        Beep(100);
        Delay_ms(DEBOUNCE_MS);
        
        // Stop means release, not seal: vent the cups
        Vent_Cups();
        
        current_state = STATE_IDLE;
        update_static_text = 1;
        update_lcd = 1;
    }
    
    // Only allow setting changes in IDLE
    if (current_state == STATE_IDLE) {
        // FREQ Button (RC2)
        if (BTN_FREQ == 1) {
            Beep(50);
            Delay_ms(DEBOUNCE_MS);
            freq_val++;
            if (freq_val > MAX_FREQ_MODES) freq_val = 1;
            update_lcd = 1;
        }
        
        // TIME Button (RC3)
        if (BTN_TIME == 1) {
            Beep(50);
            Delay_ms(DEBOUNCE_MS);
            ti_val += 5; // Increment by 5 mins
            if (ti_val > MAX_TIME_MINS) ti_val = 5;
            update_lcd = 1;
        }
    }
}

// --- Main Program ---
void main() {
    Init_System();

    while(1) {
        // 1. Input Handling
        Handle_Buttons();
        
        // 2. State Logic
        if (current_state == STATE_RUNNING) {
            Process_Solenoid_Pattern();
            
            // Check Timer Limit
            if (minit >= ti_val) {
                // Therapy Finished: vent before anything else
                Vent_Cups();
                
                LCD_Cmd(_LCD_CLEAR);
                LCD_Out(1, 1, "THERAPY DONE!");
                
                // Alarm
                { unsigned short i; for (i = 0; i < 3; i++) {
                    Beep(200);
                    Delay_ms(200);
                } }
                
                Delay_ms(2000);
                current_state = STATE_IDLE;
                update_static_text = 1;
                update_lcd = 1;
            }
            
            Update_LCD_Running();
        }
        else {
            Update_LCD_Idle();
        }
    }
}
