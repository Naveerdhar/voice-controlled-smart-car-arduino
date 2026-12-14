# Voice-Controlled Smart Car Using Bluetooth and Arduino

![Block diagram](assets/block-diagram.svg)

```mermaid
flowchart LR
    A[Voice command on phone] -->|Bluetooth| B[HC-05 module]
    B -->|Serial| C[Arduino Uno]
    C -->|Direction + PWM| D[L298 motor driver]
    D -->|OUT1 / OUT2| E[Left motors]
    D -->|OUT3 / OUT4| F[Right motors]
```

A diploma project (2025) by **Naveerdhar Karri** (Diploma in EEE, Andhra Polytechnic, Kakinada): a small robotic car controlled by **voice commands** sent from a smartphone over Bluetooth.

## Overview

The user speaks a command such as "forward" into a Bluetooth voice-control app on a phone. The app sends the recognised command as text over Bluetooth to an HC-05 module, an Arduino reads it and drives DC motors through an L298 motor driver, moving the car in the commanded direction.

## Hardware

| Component | Role |
|---|---|
| Arduino Uno R3 (SMD, ATmega328P) | Main controller; reads commands, drives motor-driver inputs |
| HC-05 Bluetooth module (6-pin) | Wireless serial link phone ↔ Arduino; 3.3 V logic, 5 V supply, ~10 m range |
| L298N motor driver module | Dual H-bridge, up to 2 A/channel; direction + PWM speed control |
| BO DC gear motors (3–12 V) + 4 plastic wheels + robot chassis | Motion (left and right sides) |
| 2 × 3.7 V Li-ion cells in series (≈7.4 V) + holder, switch, universal charger | Power for Arduino and motor driver |
| Dupont jumper wires | Module interconnections |
| Smartphone with voice-control app | Voice input (speech-to-text) and Bluetooth transmission |

**Motor connections (original project):** L298 **OUT1/OUT2 → left motors**, **OUT3/OUT4 → right motors**.

## Circuit diagram (from the project report)

![Circuit diagram](assets/circuit-diagram.jpg)

Report circuit diagram: Arduino Uno, HC-05 Bluetooth module, L298N driver, gear motors, switch and 2 × Li-ion cells. The diagram draws one gear motor per driver channel; the report text describes four BO motors (one per wheel), with the left pair on OUT1/OUT2 and the right pair on OUT3/OUT4.

Chapter-by-chapter summary: [docs/project-report-summary.md](docs/project-report-summary.md).

## Working principle

1. Voice command is recognised by the phone app and sent as text via Bluetooth.
2. HC-05 receives it and passes it to the Arduino over serial (TX/RX cross-connected).
3. Arduino matches the text to a command: forward, backward, left, right or stop.
4. Arduino sets L298 direction pins (IN1–IN4) and PWM speed pins (ENA/ENB).
5. L298 drives the left/right DC motors accordingly. Turning is done by rotating the two sides in opposite directions.

## Commands

| Voice command | Action |
|---|---|
| Forward | Both sides forward — original sketch: 5 s at PWM 210, then auto-stop |
| Backward | Both sides reverse — original sketch: 5 s at PWM 210, then auto-stop |
| Left | Left side forward, right side reverse in the original sketch (see note below) — 2.5 s at PWM 190, then auto-stop |
| Right | Left side reverse, right side forward in the original sketch (see note below) — 2.5 s at PWM 190, then auto-stop |
| Stop | All motors off immediately |

Single-character commands `F`, `B`, `L`, `R`, `S` and `reverse` are also accepted by the reference sketch (continuous motion until the next command).

> **Turn-direction note:** in the original report sketch, `left()` drives channel 1 forward and channel 2 reverse, and `right()` does the opposite. Which physical turn that produces depends on which channel is wired to the left motors (OUT1/OUT2 = left, OUT3/OUT4 = right in the original build) and motor polarity — if a rebuilt car turns the opposite way, swap the two direction-pin pairs in code or swap one side's motor wires.

## Code

1. [`code/original_report_sketch.ino`](code/original_report_sketch.ino) — **original sketch transcribed from the diploma project report** (Chapter 8). One compile fix is noted in the file header (the report prints `const String command;` and then assigns to it). Original pin mapping: direction pins 3, 5, 6, 9; enable/PWM pins 10, 11; 9600 baud.
2. [`code/voice_controlled_car.ino`](code/voice_controlled_car.ino) — **reference implementation reconstructed for documentation (December 2026)**, clearly labelled as such. It reproduces the same concept with continuous motion and extra command aliases so others can build and test it.

## Wiring

Full connection tables, power notes and safety points: [docs/wiring.md](docs/wiring.md).

## Applications

- Hands-free control concepts for assistive mobility devices.
- Warehouse / indoor robotic carriers on defined paths.
- Learning platform for embedded systems, Bluetooth communication and motor control.

## Troubleshooting

| Problem | Likely cause / fix |
|---|---|
| Car does not respond | HC-05 not paired; wrong baud rate (default 9600); TX/RX not cross-connected |
| Code will not upload | HC-05 still connected to pins 0/1 — disconnect during upload |
| One side runs backwards | Swap that side's motor wires at the L298 output (power off) |
| Motors weak / driver hot | Battery voltage/current insufficient; check L298 rating and heatsink |
| Erratic movement | Missing common ground between Arduino, HC-05 and L298 |
| Voice command misheard | Use short, clear commands; check app language settings |

## Future enhancements

- Obstacle detection with an ultrasonic sensor and automatic stop.
- Speed control by voice ("slow" / "fast") using PWM levels.
- Replace Bluetooth with Wi-Fi for longer range and camera feedback.
- Battery-level monitoring and low-battery indication.

## Author

Naveerdhar Karri — [LinkedIn](https://www.linkedin.com/in/naveerdhar-karri/)

## License

[MIT](LICENSE) — applies to the documentation and sketches in this repository.
