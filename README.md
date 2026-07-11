# AVR Bare-Metal Stopwatch & Countdown System

This repository contains the bare-metal AVR firmware for a highly accurate, dual-mode Stopwatch and Countdown Timer featuring asynchronous hardware interrupt control and time-multiplexed visual display updates.

### Brief Project Description

The system implements a robust timekeeper capable of switching between standard up-counting (Stopwatch) and precise down-counting (Countdown) configurations. Designed to push 8-bit architecture boundaries, it tracks time up to 99 Hours, 59 Minutes, and 59 Seconds.

Key systems and technical implementations include:

* **Microcontroller Core:** An AVR MCU handles exact timebases using internal clock slicing and manages user interactions via external interrupt arrays.
* **Deterministic Timing Infrastructure:** An internal **Timer1 module configured in CTC Mode (Clear Timer on Compare Match)** leverages a $64$ prescaler to generate an execution tick exactly every **1 millisecond**.
* **Display Time-Multiplexing Engine:** Drives a six-digit Common Cathode **7-Segment Display** using only four data pins hooked to a BCD-to-7-Segment Decoder (`PORTC`) and six fast-switching digit enable pins (`PORTA`). A localized software scanning algorithm cycles through the digits at high speeds to utilize human persistence of vision.
* **Asynchronous Multi-Interrupt Control Map:**
  * **`INT0` (Falling Edge / Pull-up):** Immediate asynchronous master reset. Clears active arrays and forces values to zero.
  * **`INT1` (Rising Edge):** Asynchronous execution pause. Freezes tracking loops immediately.
  * **`INT2` (Falling Edge / Pull-up):** Master execution resume. Restores active clock cycles.
* **Smart Countdown & Imminent Alert Subsystems:** In countdown mode, users can increment/decrement Hours, Minutes, or Seconds independently while the machine is paused. Reaching zero instantly deploys a high-priority 2-second alert signal to a hardware **Buzzer/Alarm** loop and forces an auto-recovery switch back to the default stopwatch configuration.

---

### Operational Mode Matrix

The controller's behaviors shift explicitly based on the active mode state machine indicators:

| Parameter Mode | Indicator Active | Operational Counting Profiles | Overflow & Safety Boundaries |
| :---: | :---: | :--- | :--- |
| **Stopwatch Mode (Default)** | **Red LED** (`PD4`) | Increments dynamically at 1-second ticks through Timer1 intervals. | Wraps to 00:00:00 if the ceiling of 99:59:59 is exceeded. |
| **Countdown Mode** | **Yellow LED** (`PD5`) | Decrements dynamically at 1-second ticks through Timer1 intervals. | Safe floor stop at zero. Blocks underflow loops, sets off the alarm, and reverts to default mode. |

---

### External Button & Mode Configuration Maps

#### 1. Time Adjustment Protocols (Active Only when Countdown is Paused)
* **Toggle Mode Pin (`PB7`):** Shifts operational contexts between Stopwatch and Countdown profiles.
* **Seconds Adjustment Pins (`PB6` / `PB5`):** Explicit increment or safe floor decrement of seconds fields.
* **Minutes Adjustment Pins (`PB4` / `PB3`):** Explicit increment or safe floor decrement of minutes fields.
* **Hours Adjustment Pins (`PB1` / `PB0`):** Explicit increment or safe floor decrement of hours fields.

---


### Project Architecture & Driver Map

* `project2.c`: Main execution layout hosting Timer1 configurations, display multiplexing loops, mode adjustments, and asynchronous ISR contexts.
