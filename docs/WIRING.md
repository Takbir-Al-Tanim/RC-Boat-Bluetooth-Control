# Wiring and configuration guide

[Back to README](../README.md)

This guide describes the **logical pin assignments in the original sketches**. The source report does not specify the manufacturer or model of the motor drivers, motors, Bluetooth module, power supply or Arduino board. It is not a verified circuit schematic.

## Shared serial path

Both sketches call `Serial.begin(9600)`. The external Bluetooth module must be configured for a compatible baud rate, and must transmit serial characters to the Arduino's RX input.

- Check the board's hardware UART pins and the module's signal voltage.
- If two devices have different logic levels, use an appropriate level-conversion arrangement.
- Match TX to RX, and RX to TX if return communication is needed.
- Use a common signal reference where the selected hardware requires it.
- Some Arduino-compatible boards share the hardware UART with USB programming. Disconnect or isolate the Bluetooth serial module during upload if required by the board.
- Never power a propulsion motor directly from an Arduino GPIO pin.

## Option A: Normal RC Boat

Select this sketch only for two compatible reversible ESCs accepting servo-style pulse-width commands.

| Arduino output | Destination |
|---|---|
| D9 | Left ESC control input |
| D10 | Right ESC control input |

Each ESC must be compatible with its motor, supply voltage and intended current. Follow the manufacturer's documentation for signal reference, supply connections, BEC wiring and calibration. Do not connect multiple BEC outputs together unless the manufacturer explicitly supports it.

The code attaches the signals, writes 1500 µs to both controllers, then waits 2 seconds. The original assumptions are 1500 µs neutral, 1700 µs forward and 1300 µs reverse. Do not use a unidirectional ESC or a controller with different neutral conventions without adapting the code to its documented interface.

## Option B: Advanced RC Boat

Select this sketch only for motor-driver channels accepting two direction inputs and one PWM enable input per motor.

| Arduino output | Driver input |
|---|---|
| D5 | Left channel direction input 1 |
| D6 | Left channel direction input 2 |
| D3 (PWM) | Left channel enable |
| D9 | Right channel direction input 1 |
| D10 | Right channel direction input 2 |
| D11 (PWM) | Right channel enable |

These signal names are generic. Consult the actual driver's pinout and truth table to match the direction and enable logic. A dual H-bridge is a possible configuration for compatible brushed DC motors, but the original report does not specify a driver model or motor type.

The code sets all enable and direction outputs to stop at startup. The initial stored PWM setting is 100 out of 255. Actual speed varies with load, supply voltage and driver characteristics.

## Power and enclosure

Use correctly rated components and follow manufacturer requirements for supply voltage, current, protection, cooling and wiring. Use a suitable regulated logic supply and motor power path; do not rely on the MCU GPIO or its onboard regulator to supply propulsion current. Disconnect power before modifying wiring. Fit an accessible physical power disconnect. Protect the electronics from moisture and use suitable shaft seals, strain relief and waterproofing.

Do not install propellers until the bench tests, calibration and disconnection failsafe are resolved. See [Testing and safety](TESTING.md).
