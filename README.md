# Smart Wheelchair

> Bachelor's Project — Embedded Systems & Assistive Technology

A multi-modal smart wheelchair control system that allows a user to operate a motorised wheelchair through **three independent input methods**: voice commands, a joystick, and external accessibility switches. Each mode is designed to accommodate different levels of motor ability, making the chair adaptable to a wide range of users.

---

## Table of Contents

- [Project Overview](#project-overview)
- [Control Modes](#control-modes)
  - [1. Voice Control](#1-voice-control)
  - [2. Joystick](#2-joystick)
  - [3. External Switches](#3-external-switches)
- [Repository Structure](#repository-structure)
- [Hardware Requirements](#hardware-requirements)
- [Wiring Reference](#wiring-reference)
- [Software & Dependencies](#software--dependencies)
- [Getting Started](#getting-started)
- [License](#license)

---

## Project Overview

The goal of this project is to design, build, and validate a low-cost smart wheelchair capable of being driven without requiring strong hand or arm strength. The microcontroller reads the active input source, interprets the user intent, and drives a motor controller that moves the chair in the requested direction.

| Feature | Detail |
|---|---|
| Microcontroller | Arduino Uno / Mega |
| Motor Driver | L298N (or equivalent H-bridge) |
| Voice Module | Elechouse Voice Recognition V3 |
| Input fallback | Automatic — highest-priority active input wins |
| Directions | Forward, Backward, Left, Right, Stop |

---

## Control Modes

### 1. Voice Control

**Hardware:** Arduino + [Elechouse Voice Recognition Module V3](https://www.elechouse.com/elechouse/index.php?main_page=product_info&cPath=168_170&products_id=2254)

The VR module is pre-trained with five spoken commands using the Elechouse desktop utility. At runtime the Arduino loads the trained records and polls the module every 50 ms. On a successful recognition event the corresponding motor output pin is asserted.

| Voice Command | Action | Arduino Output Pin |
|---|---|---|
| "Forward" | Drive forward | 4 |
| "Backward" | Drive backward | 5 |
| "Left" | Turn left | 7 |
| "Right" | Turn right | 9 |
| "Stop" | Halt all motors | — (all pins LOW) |

**Source code:** [`voice_control/voice_control.ino`](voice_control/voice_control.ino)

**How to train voice records:**
1. Install the Elechouse VR V3 PC client.
2. Connect the module via USB-to-serial adapter.
3. Record the five commands in order (indices 0–4): *Forward, Backward, Left, Right, Stop*.
4. Write the records to flash on the module.
5. Upload `voice_control.ino` to the Arduino — the sketch loads records 0–4 on startup.

---

### 2. Joystick

**Hardware:** Analog joystick wired directly to the Arduino analog input pins.

The joystick produces two analogue voltages (X-axis and Y-axis). The Arduino reads these values with `analogRead()`, applies a dead-zone around the centre position to prevent drift, and maps the result to a direction command sent to the motor driver.

| Joystick Axis | Direction Mapped |
|---|---|
| +Y (push forward) | Forward |
| -Y (pull back) | Backward |
| -X (push left) | Left |
| +X (push right) | Right |
| Centre (dead-zone) | Stop |

> Joystick module to be added in a future commit under `joystick/joystick.ino`.

---

### 3. External Switches

**Hardware:** Up to four momentary push-buttons or accessibility switches wired to Arduino analogue pins (read as digital HIGH/LOW with a pull-down or pull-up resistor network).

Each switch maps to one direction. Pressing a switch asserts the corresponding motor output. Releasing all switches stops the chair. This mode is intended for users who can operate simple push-buttons or sip-and-puff switches interfaced through a voltage divider to the analogue pins.

| Switch | Direction |
|---|---|
| Switch 1 | Forward |
| Switch 2 | Backward |
| Switch 3 | Left |
| Switch 4 | Right |

> External switches module to be added in a future commit under `switches/switches.ino`.

---

## Repository Structure

```
smart-wheelchair/
├── README.md
└── voice_control/
    └── voice_control.ino      # Voice Recognition V3 mode
```

Planned additions:

```
├── joystick/
│   └── joystick.ino           # Analog joystick mode
└── switches/
    └── switches.ino           # External accessibility switches mode
```

---

## Hardware Requirements

| Component | Quantity | Notes |
|---|---|---|
| Arduino Uno or Mega | 1 | 5 V logic |
| Elechouse VR V3 Module | 1 | SoftwareSerial, 9600 baud |
| L298N Motor Driver | 1 | 12 V supply recommended |
| DC Gear Motors | 2 | Left & right drive wheels |
| Analog Joystick Module | 1 | X/Y potentiometers |
| Momentary Push-buttons | 4 | Or accessibility switch equivalents |
| 12 V LiFePO4 / Lead-acid battery | 1 | Powers motors |
| 5 V regulated supply | 1 | Powers Arduino & VR module |
| Connecting wires & breadboard | — | |

---

## Wiring Reference

### Voice Recognition Module → Arduino

| VR Module Pin | Arduino Pin |
|---|---|
| TX | 2 (SoftwareSerial RX) |
| RX | 3 (SoftwareSerial TX) |
| VCC | 5 V |
| GND | GND |

### Motor Driver → Arduino (Voice Control Mode)

| Arduino Pin | L298N Input | Action |
|---|---|---|
| 4 | IN1 / IN2 | Forward |
| 5 | IN3 / IN4 | Backward |
| 7 | IN1 / IN2 (left side) | Turn Left |
| 9 | IN3 / IN4 (right side) | Turn Right |

---

## Software & Dependencies

- **Arduino IDE** 1.8.x or 2.x — [download](https://www.arduino.cc/en/software)
- **Elechouse VoiceRecognitionV3 library** — install via Arduino Library Manager or clone from the [official repo](https://github.com/elechouse/VoiceRecognitionV3)

**Library install (Library Manager):**
1. Open Arduino IDE → *Sketch* → *Include Library* → *Manage Libraries*.
2. Search for `VoiceRecognitionV3` and install.

---

## Getting Started

```bash
# 1. Clone the repository
git clone https://github.com/jikson1234/smart-wheelchair.git
cd smart-wheelchair

# 2. Open the desired sketch in Arduino IDE
#    File > Open > voice_control/voice_control.ino

# 3. Install dependencies (see above)

# 4. Select the correct board and port in Arduino IDE

# 5. Upload the sketch to the Arduino
```

After uploading, open the Serial Monitor at **115200 baud** to see the initialisation log and live voice command feedback.

---

## License

This project is released for academic and educational purposes.  
© 2026 — Bachelor's Project, Smart Wheelchair System.
