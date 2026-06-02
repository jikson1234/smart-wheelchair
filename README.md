# Smart Wheelchair

> Bachelor of Technology Final Year Project  
> Viswajyothi College of Engineering and Technology — April 2025

A multi-modal smart wheelchair control system built as a final-year B.Tech project. The chair supports **three independent input methods** — voice commands, a joystick, and external switches — making it adaptable to users with varying levels of motor ability.

**Team**

| Name | Institution |
|---|---|
| Anand S | Viswajyothi College of Engineering and Technology |
| Devajith Sivadas | Viswajyothi College of Engineering and Technology |
| Jikson Binoby | Viswajyothi College of Engineering and Technology |

---

## Table of Contents

- [Project Overview](#project-overview)
- [Control Modes](#control-modes)
  - [1. Voice Control](#1-voice-control)
  - [2. Joystick](#2-joystick)
  - [3. External Switches](#3-external-switches)
- [System Architecture](#system-architecture)
- [Hardware Components](#hardware-components)
- [Wiring Reference](#wiring-reference)
- [Relay Driver Circuit](#relay-driver-circuit)
- [Repository Structure](#repository-structure)
- [Software & Dependencies](#software--dependencies)
- [Getting Started](#getting-started)
- [License](#license)

---

## Project Overview

The Smart Wheelchair uses an **Arduino UNO** as the central controller for voice-based operation, and a custom **relay-based motor driver** to control two 12 V wiper motors in a differential drive configuration. The joystick and external switches connect directly to the relay driver — no microcontroller is involved in those two paths — which keeps their response instantaneous and makes the overall system more robust.

| Feature | Detail |
|---|---|
| Microcontroller | Arduino UNO |
| Motor Driver | Custom relay board — 12 V / 30 A 2C relays + 1N4007 flyback diodes |
| Motors | 2× 12 V wiper motors (differential drive) |
| Voice Module | Elechouse Voice Recognition Module V3 |
| Joystick | 2-pin arcade joystick, analog, wired directly to relay driver |
| External Switch | 2C analog switch, wired directly to relay driver |
| Power Supply | 12 V 42 Ah sealed lead-acid battery |
| Directions | Forward, Backward, Left, Right, Stop |

---

## Control Modes

### 1. Voice Control

**Hardware:** Arduino UNO + Elechouse Voice Recognition Module V3

The VR module communicates with the Arduino over SoftwareSerial (pins 2 & 3 at 9600 baud). It is pre-trained with five spoken commands using the Elechouse desktop utility. On startup, the Arduino loads the five trained records. In the main loop it polls the module every 50 ms; on a successful recognition event it asserts the corresponding relay output pin.

| Voice Command | Action | Arduino Output Pin |
|---|---|---|
| "Forward" | Drive forward | 4 |
| "Backward" | Drive backward | 5 |
| "Left" | Turn left | 7 |
| "Right" | Turn right | 9 |
| "Stop" | Halt all motors | — (all relay pins LOW) |

**Source code:** [`voice_control/voice_control.ino`](voice_control/voice_control.ino)

**How to train voice records:**
1. Install the Elechouse VR V3 PC utility.
2. Connect the VR module to a PC via a USB-to-serial adapter.
3. Record the five commands in order (indices 0–4): *Forward, Backward, Left, Right, Stop*.
4. Write the trained records to flash on the module.
5. Upload `voice_control.ino` to the Arduino UNO — the sketch loads records 0–4 automatically on startup.
6. Open the Serial Monitor at **115200 baud** to verify each record loads successfully.

---

### 2. Joystick

**Hardware:** 2-pin arcade joystick — analog, wired directly to the relay driver board.

The joystick produces two analog voltage levels that map directly to relay coil inputs on the motor driver. Because the joystick is wired straight to the driver (no Arduino in this path), pressing the stick in any direction energises the corresponding relay and moves the motors with zero software latency.

| Joystick Direction | Motor Action |
|---|---|
| Push forward | Both motors forward |
| Pull back | Both motors reverse |
| Push left | Left motor reverse, right motor forward (left turn) |
| Push right | Left motor forward, right motor reverse (right turn) |
| Centre / released | All relays open — motors stop |

---

### 3. External Switches

**Hardware:** 2C analog switch — wired directly to the relay driver board.

The external switch provides a simple two-contact (2C) input. Like the joystick, it connects straight to the relay driver without passing through the Arduino. This mode is intended for users who cannot operate a joystick but can activate a single accessibility switch; the 2C contact configuration allows forward/backward selection.

| Switch State | Motor Action |
|---|---|
| Contact 1 closed | Forward |
| Contact 2 closed | Backward |
| Both open | Stop |

---

## System Architecture

```
                        ┌─────────────────────────────────┐
                        │         RELAY DRIVER BOARD       │
                        │  (12 V / 30 A 2C relays,         │
                        │   1N4007 flyback diodes)          │
                        │                                   │
  Arduino UNO  ─────────┤  Relay coils ← digital pins 4,5,7,9
  (Voice path) │        │                                   │
               │        │  Relay coils ← Joystick (direct) │
               │        │                                   │
               │        │  Relay coils ← Ext. Switch (direct)│
               │        │                                   │
  Elechouse    │        │         Relay contacts            │
  VR V3 ───────┘        │              │                    │
  (pins 2/3)            └──────────────┼────────────────────┘
                                       │
                              ┌────────┴────────┐
                              │  12 V / 42 Ah   │
                              │    Battery      │
                              └────────┬────────┘
                                       │
                         ┌─────────────┴──────────────┐
                         │    Left wiper motor         │
                         │    Right wiper motor        │
                         │    (Differential drive)     │
                         └────────────────────────────┘
```

---

## Hardware Components

| Component | Specification | Quantity |
|---|---|---|
| Microcontroller | Arduino UNO (ATmega328P, 5 V logic) | 1 |
| Voice Recognition | Elechouse VR Module V3 (SoftwareSerial, 9600 baud) | 1 |
| Relay | 12 V coil, 100 Ω, 30 A, 2C (DPDT) | 4 |
| Flyback diode | 1N4007 (one per relay coil) | 4 |
| Drive motors | 12 V wiper motor (automotive, geared) | 2 |
| Joystick | 2-pin arcade joystick (analog) | 1 |
| External switch | 2C analog accessibility switch | 1 |
| Battery | 12 V 42 Ah sealed lead-acid | 1 |
| Voltage regulator | 7805 or DC-DC buck (12 V → 5 V for Arduino) | 1 |
| Connecting wire | 16–20 AWG for motor power; 22–24 AWG for control | — |

---

## Wiring Reference

### Elechouse VR V3 → Arduino UNO

| VR Module Pin | Arduino UNO Pin |
|---|---|
| TX | Pin 2 (SoftwareSerial RX) |
| RX | Pin 3 (SoftwareSerial TX) |
| VCC | 5 V |
| GND | GND |

### Arduino UNO → Relay Driver (Voice Control)

| Arduino Pin | Relay | Motor Action |
|---|---|---|
| 4 | Relay 1 | Forward (both motors) |
| 5 | Relay 2 | Backward (both motors) |
| 7 | Relay 3 | Left turn (differential) |
| 9 | Relay 4 | Right turn (differential) |

### Joystick → Relay Driver (Direct)

| Joystick Pin | Relay Coil |
|---|---|
| Pin 1 (axis A) | Relay 1 / Relay 2 coil (forward / backward) |
| Pin 2 (axis B) | Relay 3 / Relay 4 coil (left / right) |

### External Switch → Relay Driver (Direct)

| Switch Contact | Relay Coil |
|---|---|
| Contact 1 | Relay 1 coil (forward) |
| Contact 2 | Relay 2 coil (backward) |

---

## Relay Driver Circuit

Each relay channel uses the following protection circuit:

```
Arduino pin / Joystick / Switch
         │
        [100 Ω]  ← base resistor (if NPN transistor used as driver)
         │
        [NPN transistor]
         │ collector
        [Relay coil 12 V / 30 A 2C]
         │                    ║ 1N4007 flyback diode (cathode to 12 V rail)
        GND                   ║
```

- The **1N4007 flyback diode** is placed across each relay coil (cathode to +12 V, anode to collector) to suppress the back-EMF voltage spike when the relay de-energises.
- The **30 A rated contacts** handle the stall current of the 12 V wiper motors safely.
- The **100 Ω coil resistance** limits inrush when the relay is driven directly from 12 V; a transistor driver stage is used when switching from the Arduino's 5 V logic pins.

---

## Repository Structure

```
smart-wheelchair/
├── README.md
└── voice_control/
    └── voice_control.ino      # Arduino sketch — Elechouse VR V3 voice control
```

> The joystick and external switch modes require no firmware — they are wired directly to the relay driver board.

---

## Software & Dependencies

- **Arduino IDE** 1.8.x or 2.x — [download](https://www.arduino.cc/en/software)
- **Elechouse VoiceRecognitionV3 library** — install via Arduino Library Manager

**Library install:**
1. Open Arduino IDE → *Sketch* → *Include Library* → *Manage Libraries*
2. Search for `VoiceRecognitionV3` and install

---

## Getting Started

```bash
# 1. Clone the repository
git clone https://github.com/jikson1234/smart-wheelchair.git
cd smart-wheelchair

# 2. Open the voice control sketch
#    Arduino IDE → File → Open → voice_control/voice_control.ino

# 3. Install the VoiceRecognitionV3 library (see above)

# 4. Train the VR module using the Elechouse PC utility
#    Records 0–4: Forward, Backward, Left, Right, Stop

# 5. Select board: Arduino UNO, correct COM port

# 6. Upload the sketch

# 7. Open Serial Monitor at 115200 baud to verify startup
```

---

## License

This project was developed for academic purposes as a Bachelor of Technology final year project.  
© 2025 — Anand S, Devajith Sivadas, Jikson Binoby  
Viswajyothi College of Engineering and Technology
