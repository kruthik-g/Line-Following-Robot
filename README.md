# Line-Following-Robot
Arduino 3-Sensor PID Line Follower Robot

An Arduino Uno-based line follower robot using a 3-photoresistor (LDR) voltage divider array, an L293D motor driver, continuous PID steering control, line-loss search recovery, a start/stop push button, and a status LED.

## Features
* **Weighted 3-sensor error mapping** (`-2` to `+2`) for smooth proportional steering
* **Continuous PID control** (`P`, `I`, `D` terms with integral anti-windup clamp)
* **Intersection handling** (`L=1, C=1, R=1` drives straight through with `error = 0`)
* **Line-loss search recovery** (pivots toward the last seen direction, reverses sweep after `800 ms`, stops safely after `3000 ms`)
* **Start/Stop push button** with software debouncing and **Status LED** indicators

---

## Hardware & Wiring

| Component | Arduino Uno Pin | Notes |
| :--- | :---: | :--- |
| Left Motor Enable (`enA`) | `D5` (PWM) | L293D Pin 1 (`Enable 1,2`) |
| Left Motor Input 1 (`in1`) | `D7` | L293D Pin 2 (`Input 1`) |
| Left Motor Input 2 (`in2`) | `D8` | L293D Pin 7 (`Input 2`) |
| Right Motor Enable (`enB`) | `D6` (PWM) | L293D Pin 9 (`Enable 3,4`) |
| Right Motor Input 3 (`in3`) | `D11` | L293D Pin 10 (`Input 3`) |
| Right Motor Input 4 (`in4`) | `D12` | L293D Pin 15 (`Input 4`) |
| Left LDR Sensor | `A0` | Voltage divider midpoint |
| Center LDR Sensor | `A1` | Voltage divider midpoint |
| Right LDR Sensor | `A2` | Voltage divider midpoint |
| Start / Stop Button | `D2` | Connect **diagonal legs** (e.g., `1a` → `D2`, `2b` → `GND`); uses `INPUT_PULLUP` |
| Status LED | `D13` | Built-in LED (or external LED + 220Ω resistor to `GND`) |
| Motor Power Supply | L293D Pin 8 (`Vs`) | 9V battery (share common `GND` with Arduino) |
| Logic Power Supply | L293D Pin 16 (`Vss`) | Arduino `5V` |

### Status LED Indicators
* **Slow blink (500 ms):** Idle — waiting for Start button press.
* **Solid ON:** Actively tracking the black line with PID.
* **Fast blink (100 ms):** Line lost — executing pivot search sweep.
