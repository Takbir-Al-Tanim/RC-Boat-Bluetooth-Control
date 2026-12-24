# Testing, known limitations and safety

[Back to README](../README.md)

## Offline tests

Run from the repository root:

```bash
bash tests/run_tests.sh
```

The tests compile the extracted sketches as host C++ programs using small mock Arduino and Servo APIs. For the advanced sketch, the test harness declares function prototypes that Arduino IDE would normally generate. No actual Arduino toolchain or board is used. Tests cover:

- Initial baud rate and output state.
- F/B/L/R/S command behavior in both sketches.
- All nine speed selection values in the advanced sketch.
- Speed changes taking effect on the next movement command.
- Unknown-character stop behavior.
- The existing limitation: a loop with no serial data leaves the last motor command active.

The tests validate command logic only. They are not hardware certification, radio or marine performance tests.

## Bench-test checklist (proposed, not performed for this repository)

Keep propulsion power disconnected or propellers removed during signal verification. Work with someone familiar with the actual motor hardware.

| Check | Expected behavior / requirement |
|---|---|
| Power and connections | Component ratings and logic levels match the hardware documentation |
| Startup | Stop/neutral signals appear before propulsion is enabled |
| Forward | Both channels receive forward settings |
| Reverse | Both channels receive reverse settings, only if supported |
| Turn left | Normal: left reverse, right forward. Advanced: left half PWM |
| Turn right | Normal: left forward, right reverse. Advanced: right half PWM |
| Stop | Both channels receive neutral or zero PWM |
| Unknown command | Both channels stop |
| Advanced speed levels | Stored PWM settings match the README table |
| Bluetooth loss | **Original sketches fail safe-stop requirement; resolve before water use** |
| Waterproofing | Enclosure and hull assessed independently before adding powered electronics |
| Emergency stop | Independently accessible, functioning physical disconnect |

## Critical limitation: connection loss

Both sketches check `Serial.available()`. If no command arrives, they take no action and preserve their prior outputs. Therefore, losing Bluetooth connection does **not** necessarily stop the motors. An unknown character stops the motors, but a missing character does not.

For a future revision, implement and validate a watchdog that stops the motors after a bounded period without a valid movement/heartbeat message. Ensure the app sends periodic messages; an app that sends only one command on button press will time out. Require deliberate re-arming after a communication fault. Also validate safe motor transitions, controller-specific neutral behavior and the physical disconnect before operation.

## Scope and evidence

No physical motor testing, Arduino build/upload, measured speed, range, endurance or floatation performance was carried out while creating this repository. The animation is an illustrative rendering, not observation of a real boat. The diagrams and tables explain the code and intended design; they do not replace hardware manuals.
