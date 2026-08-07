# Solar Tracking System

An Arduino-based solar tracking system that automatically adjusts the orientation of a solar panel according to the direction of maximum light intensity.

The system uses **Light Dependent Resistors (LDRs)** to detect the relative intensity of light and a **servo motor** to rotate the solar panel toward the stronger light source.

## Working Principle

Two LDR sensors are positioned on opposite sides of the solar panel.

The Arduino continuously reads the analog values from both LDRs:

- If both sensors receive approximately equal light, the panel remains in its current position.
- If the left LDR receives more light, the servo moves the panel toward the left.
- If the right LDR receives more light, the servo moves the panel toward the right.
- The process continues until the difference between the two LDR readings is within a defined tolerance.

This allows the panel to follow the direction of maximum incident light.

## Hardware

- Arduino Uno or Arduino Nano
- 2 × LDR (Light Dependent Resistor)
- 2 × 10 kΩ resistors
- Servo motor
- Solar panel
- Breadboard / connecting wires
- Suitable power supply

## Pin Configuration

| Component | Arduino Pin |
|---|---|
| Left LDR | A0 |
| Right LDR | A1 |
| Servo motor signal | D9 |

Each LDR can be connected as part of a voltage-divider circuit so that the Arduino can measure the light intensity using its analog input.

## Repository Structure

```text
solar-tracking-system/
├── README.md
└── arduino_ldr_solar_tracker.ino
```

## Arduino Program

The main program is available in:

`arduino_ldr_solar_tracker.ino`

The program:

1. Reads the two LDR sensor values.
2. Calculates the difference in light intensity.
3. Compares the difference with a tolerance value.
4. Changes the servo angle toward the LDR receiving more light.
5. Stops moving when both LDR readings are approximately balanced.

## Main Parameters

```cpp
const int ldrLeftPin = A0;
const int ldrRightPin = A1;
const int servoPin = 9;
const int tolerance = 30;
```

The `tolerance` value prevents the servo from continuously oscillating because of small variations in LDR measurements.

## Software

- Arduino IDE
- Arduino Servo library (`Servo.h`)

The Servo library is included with the standard Arduino IDE.

## Note

The direction of servo rotation depends on the physical orientation of the servo and LDR sensors. If the servo moves in the opposite direction from the light source, the increment/decrement directions in the program can be reversed.
