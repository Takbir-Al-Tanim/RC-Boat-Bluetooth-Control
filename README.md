<div align="center">

# Bluetooth-Controlled RC Boat

**Arduino · Dual-motor control · White PVC-board hull**

![Arduino](https://img.shields.io/badge/Arduino-00979D?style=flat-square&logo=arduino&logoColor=white)
![Bluetooth](https://img.shields.io/badge/Bluetooth-0082FC?style=flat-square&logo=bluetooth&logoColor=white)
![Embedded C++](https://img.shields.io/badge/Embedded-C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Control](https://img.shields.io/badge/Control-Differential%20Thrust-2E7D32?style=flat-square)

<img src="assets/animation/rc-boat-loop.gif" alt="A white PVC-board RC boat cruising across water in a continuous animated loop" width="740">

*3D concept animation — an illustrative redesign, not footage or performance evidence of the actual prototype.*

[Overview](#project-overview) · [Architecture](#system-architecture) · [Hardware](#hardware-and-software) · [Setup](#getting-started) · [Commands](#bluetooth-command-reference) · [Testing](#testing-and-limitations)

</div>

## Project overview

This project explores how an Arduino-compatible microcontroller can control a handmade remote-controlled boat through Bluetooth. The boat uses a simple **white PVC-board body** and **two independently controlled propulsion motors**. A mobile controller app sends a single character to the boat; Arduino reads that character and controls the left and right motors.

The repository contains two alternative firmware implementations from the original project:

- **Normal RC Boat:** Uses two electronic speed controllers (ESCs) with servo-style control signals.
- **Advanced RC Boat:** Uses motor-driver direction inputs and PWM speed control, including nine selectable speed levels (eight distinct PWM values).

Both versions support forward, backward, left, right and stop commands. They steer with different motor speeds or directions instead of requiring a separate steering servo in the code.

## Key features

| Feature | Description |
|---|---|
| Wireless control | Bluetooth serial commands from a mobile device |
| Twin-motor propulsion | Left and right motors controlled independently |
| Five movement commands | Forward, backward, left, right and stop |
| Two firmware options | ESC-based control or direction/PWM motor-driver control |
| Adjustable speed | Available in the advanced version |
| Lightweight DIY body | White PVC-board hull |
| Project visualization | Looping 3D concept animation and architecture diagram |

## System architecture

![System architecture: mobile app sends a Bluetooth serial command to Arduino, which drives twin motors using one of two driver configurations](assets/diagrams/system-architecture.png)

1. The user presses a movement button in a Bluetooth controller app.
2. The Bluetooth module sends the corresponding character to Arduino over serial at 9600 baud.
3. Arduino reads the character and executes the appropriate firmware command.
4. Depending on the installed firmware, two ESCs or a dual-channel motor driver control the two motors.
5. The propellers generate thrust and steer the boat.

Only **one** firmware configuration is installed at a time. The architecture diagram is logical; it is not a component-specific electrical schematic.

## Physical design concept

<img src="assets/images/white-pvc-boat-concept.png" alt="Illustrative handmade white PVC-board boat with two rear propellers" width="740">

The concept illustrates a pointed bow, a flat-bottom body, a removable electronics hatch and twin stern propellers. These design details were visualized for this repository; exact measurements, motor mounts and waterproofing details were not specified in the source report.

## Normal vs. advanced

| | Normal RC Boat | Advanced RC Boat |
|---|---|---|
| Sketch | [Normal_RC_Boat.ino](firmware/Normal_RC_Boat/Normal_RC_Boat.ino) | [Advanced_RC_Boat.ino](firmware/Advanced_RC_Boat/Advanced_RC_Boat.ino) |
| Driver type | Two reversible ESCs | Motor-driver channels with PWM/direction inputs |
| Control | Servo pulse widths (µs) | PWM 0–255 plus HIGH/LOW direction |
| Forward / backward | 1700 / 1300 µs | Both motors in selected direction |
| Stop | 1500 µs neutral | 0 PWM; direction outputs LOW |
| Turning | Counter-rotating motors | Both forward; inside motor at half PWM |
| Speed selection | Fixed movement pulse values | Commands 1–9 |

### Normal mode: ESC signals

| Command | Action | Left signal | Right signal |
|:--:|---|---:|---:|
| F | Forward | 1700 µs | 1700 µs |
| B | Backward | 1300 µs | 1300 µs |
| L | Turn left | 1300 µs | 1700 µs |
| R | Turn right | 1700 µs | 1300 µs |
| S | Stop | 1500 µs | 1500 µs |

These are the original code values. They assume compatible reversible ESCs for which 1500 µs is neutral; confirm and calibrate according to the actual ESC specifications. They are **not** verified motor speeds or percentages.

### Advanced mode: directional control

| Command | Action | Left motor | Right motor |
|:--:|---|---|---|
| F | Forward | Forward, selected PWM | Forward, selected PWM |
| B | Backward | Reverse, selected PWM | Reverse, selected PWM |
| L | Turn left | Forward, half PWM | Forward, selected PWM |
| R | Turn right | Forward, selected PWM | Forward, half PWM |
| S | Stop | 0 PWM | 0 PWM |

| Speed command | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| PWM value | 100 | 120 | 140 | 160 | 180 | 200 | 220 | 240 | 240 |

PWM values are command duty-cycle settings, not measured motor RPM or boat speed. The initial setting is 100. Levels 8 and 9 both set 240. Sending a speed command updates the stored setting; its effect is applied when the next movement command is processed.

## Hardware and software

### Hardware

The source code specifies the control signals but not the exact parts or ratings. Use hardware compatible with the selected firmware.

| Component | Purpose |
|---|---|
| Arduino-compatible board | Receive commands and drive control pins |
| Bluetooth serial module | Wireless communication with the mobile app |
| Two propulsion motors and propellers | Generate thrust |
| White PVC boards | Hull material |
| Normal: two compatible reversible ESCs | Motor speed and direction control |
| Advanced: compatible dual motor-driver channels | PWM and direction control |
| Battery and suitable regulated supply | Power motors and controller |
| Sealed mounts and electronics enclosure | Protect electronics from water |

Check actual component ratings, logic voltages, motor type, battery compatibility and current limits before wiring. The report does not specify the board model, Bluetooth module, exact motor driver, battery, motor voltage, dimensions or performance.

### Software

- Arduino IDE
- Arduino Servo library (normal firmware only)
- Bluetooth serial controller app capable of transmitting the commands below
- Optional: a C++ compiler for the offline command-logic tests

### Pin assignments

**Normal**

| Signal | Arduino digital pin |
|---|---:|
| Left ESC | D9 |
| Right ESC | D10 |

**Advanced**

| Signal | Arduino digital pin |
|---|---:|
| Left direction (forward) | D5 |
| Left direction (backward) | D6 |
| Left enable (PWM) | D3 |
| Right direction (forward) | D9 |
| Right direction (backward) | D10 |
| Right enable (PWM) | D11 |

Both sketches use hardware serial at 9600 baud. Select a compatible board with PWM capability on D3 and D11 for the advanced sketch, and refer to [the wiring guide](docs/WIRING.md) before wiring.

## Getting started

1. Download or clone the repository and open it in Arduino IDE.
2. Select the appropriate firmware for the actual motor-control hardware.
3. With propulsion power disconnected and propellers removed, connect the compatible controller and signals using the wiring guide.
4. Select the correct board and serial port in Arduino IDE. Verify and upload the sketch. The individual sketch filename matches its folder name.
5. Configure the Bluetooth module and controller app for compatible serial communication at 9600 baud.
6. Verify forward, backward, left, right and stop outputs without propellers.
7. Resolve the limitations in [the testing and safety guide](docs/TESTING.md) before any powered water operation.

> These reference sketches do not contain a wireless-loss timeout. A motor may continue running after the controller disconnects. They are not ready for unattended or open-water operation.

## Bluetooth command reference

Send one uppercase ASCII character (no line ending):

| Key | Meaning | Availability |
|:--:|---|---|
| F | Forward | Both |
| B | Backward | Both |
| L | Left | Both |
| R | Right | Both |
| S | Stop | Both |
| 1–9 | Select speed | Advanced only |

Unknown received characters trigger stop. A carriage return or newline is also an unknown character, so configure your app to send only the intended single character.

The original report identifies an app titled **Bluetooth RC Car**. Other compatible controller apps can also be used if they send the correct characters. Do not assume a particular third-party app's compatibility without testing. The source report includes an external tutorial link.

## How differential thrust works

When both motors turn in the forward direction at the same commanded setting, their thrust pushes the boat ahead. A difference in left and right thrust creates a turning moment.

- **Straight:** both sides receive the same command.
- **Left turn:** the right side produces more forward thrust than the left.
- **Right turn:** the left side produces more forward thrust than the right.
- **Stop:** both sides receive the configured stop signal.

The normal sketch commands opposing motor directions during a turn. The advanced sketch instead slows the inside motor while keeping both forward.

## Testing and limitations

Run optional offline logic tests (macOS/Linux with a C++ compiler):

```bash
bash tests/run_tests.sh
```

These tests simulate serial input, direction pins, PWM outputs and ESC pulse values. They do not validate firmware on a real board, electronics, radio range, waterproofing or actual movement in water.

- No automatic stop on prolonged silence or Bluetooth disconnection.
- Exact vehicle speed, battery runtime and range were not provided.
- No autonomous navigation, obstacle sensing or closed-loop speed control is implemented.
- Motor-direction convention and ESC neutral ranges depend on actual hardware.
- The animated visualization is not a physical test or a measured performance result.

See [Testing & Safety](docs/TESTING.md) for a bench-test checklist and proposed improvements.

## Repository structure

```text
RC-Boat-Bluetooth-Control/
├── README.md
├── .gitignore
├── firmware/
│   ├── Normal_RC_Boat/
│   │   └── Normal_RC_Boat.ino
│   └── Advanced_RC_Boat/
│       └── Advanced_RC_Boat.ino
├── assets/
│   ├── animation/
│   │   ├── rc-boat-loop.gif
│   │   └── rc-boat-loop.mp4
│   ├── diagrams/
│   │   ├── system-architecture.dot
│   │   └── system-architecture.png
│   └── images/
│       └── white-pvc-boat-concept.png
├── docs/
│   ├── RC_Boat_Source.pdf
│   ├── WIRING.md
│   ├── TESTING.md
│   └── BUILD_NOTES.md
└── tests/
    ├── ArduinoMock.h
    ├── Servo.h
    ├── test_normal.cpp
    ├── test_advanced.cpp
    └── run_tests.sh
```

## Future improvements

- Add a command watchdog and an explicit failsafe for Bluetooth disconnection.
- Apply new speed settings immediately while preserving a stop state.
- Add acceleration ramps and enforce safe direction transitions.
- Use waterproof electronics housing, shaft seals and buoyancy checks.
- Monitor battery condition and add a low-voltage warning.
- Explore telemetry or obstacle avoidance as separate future extensions.

## Source and project portfolio

- [Original RC boat code and notes](docs/RC_Boat_Source.pdf) — supplied project reference.
- [Video tutorial listed in the original notes](https://youtu.be/ePOolxXmdwM?si=xGqEXBl3IT1ndqRY) — external reference, not the concept animation.
- [Md. Takbir Al Tanim](https://github.com/Takbir-Al-Tanim) — project portfolio.

The Arduino sketches preserve the source report's behavior; spacing and page breaks were normalized. The diagrams, visualization, explanatory documentation and mock tests were added for this repository. No new hardware experiment is claimed. A redistribution license was not specified, so no license has been assigned.
