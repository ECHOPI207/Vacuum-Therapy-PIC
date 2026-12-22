# Risk Analysis — StarVac Bench Prototype

Structured in the style of ISO 14971 (hazard → hazardous situation → harm,
risk control, residual risk). This is a retrospective student-prototype
analysis, not a regulatory risk management file. **The device is not for
use on people.** Hazards marked OPEN have no adequate control in the
current design.

| # | Hazard | Hazardous situation | Possible harm | Control in current design | Residual |
|---|---|---|---|---|---|
| 1 | Excessive vacuum | Pump rated -60 kPa runs unmeasured and uncapped; no pressure sensor on the board | Bruising, blistering, capillary rupture, tissue injury (published work reports regulated cupping at -18 to -20 kPa and capillary rupture at -30 kPa) | None — pressure is neither measured nor limited | **OPEN** |
| 2 | Sealed vacuum on stop | Normally closed valve de-energises on STOP, sealing vacuum in the cups | Prolonged suction after the operator believes the session ended | `Vent_Cups()` energises the valve for 3 s on stop, at session end, and at power-on | Controlled in firmware, if power is present |
| 3 | Power loss mid-session | Supply removed or fails while cups are sealed under vacuum; normally closed valve stays shut | Cups remain attached under vacuum until manually removed | None possible in firmware — only a normally open valve (or a manual bleed) fixes this | **OPEN** |
| 4 | Over-long session | Timer set to 45 min, or firmware hangs with pump running (no watchdog) | Extended suction injury | Session timer ends the session and vents; STOP is polled in the main loop | Partially controlled; hang case **OPEN** |
| 5 | Stop not immediate | STOP is polled, with 200 ms debounce and blocking delays (beep, vent) in the loop | Delayed release when the operator reacts to pain or a fault | Venting on stop once the press registers | Partially controlled |
| 6 | Electrical | 12 V pump/solenoid drivers, inductive loads, student-built PCB, no isolation barrier documented | Shock (low voltage), burns from driver failure, fire from short | Flyback diodes across inductive loads; 5 V logic regulation | Partially controlled; no fault testing |
| 7 | Skin / infection | Cups reused between people or on broken skin; no cleaning protocol, no single-use barrier | Cross-infection, wound aggravation | None | **OPEN** |
| 8 | Use beyond intent | Prototype presented as a therapy device; users copy the build for treatment | All of the above, on real patients, without supervision | README states plainly: 2019 graduation prototype, not for use on people, lists what it lacks | Controlled by documentation only |

## Notes

- Severity is judged for the foreseeable misuse case (applied to a person),
  because that is what the original README implied the device was for.
- The single most effective hardware change is a normally open release
  valve: it closes hazards 2 and 3 together and makes power loss safe.
- The single most effective measurement change is a pressure sensor with a
  firmware cap well below the pump rating; until then hazard 1 stays open
  and the device stays a bench prototype.
- **Which pin drives the pump is unverified.** `hardware/HARDWARE_SPEC.md`
  puts the pump on RC5 and the vibration motor on RC7. The schematics say
  otherwise: sheet 2 shows the net feeding the pump driver on sheet 4 leaving
  RC7 with nothing on RC5, and sheet 5 shows the cooling fan across +12 V with
  no transistor and no pin, so the microcontroller never switches it. Only the
  board can settle this, so the firmware keeps the names it was built with and
  asserts neither reading. It opens no hazard: a session sets both RC5 and RC7,
  and `Vent_Cups()` clears both before it opens the valve, so the pump starts
  and stops with the session either way. RC6 is the solenoid in every
  document, so hazard 2 is unaffected.
