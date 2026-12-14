# Project Report Summary — Voice-Controlled Smart Car Using Bluetooth and Arduino

Summary of the diploma project report (Andhra Polytechnic, Kakinada, Diploma in EEE, 2022–2025). This page summarises the report's chapters in our own words; the raw report PDF is not published here.

## What the report covers

| Section | Content |
|---|---|
| Abstract & introduction | Hands-free robotic car: smartphone voice app → HC-05 Bluetooth → Arduino Uno R3 → L298N motor driver → BO motors; commands forward/backward/left/right/stop |
| Circuit diagram | Wiring diagram of Arduino Uno, HC-05, L298N, gear motors, switch and 2 × Li-ion cells — see `assets/circuit-diagram.jpg` |
| Components | Arduino Uno R3 (SMD, ATmega328P), HC-05 (6-pin), L298N dual H-bridge, 3.7 V Li-ion cells, battery holder, universal Li-ion charger, Dupont jumper wires, BO gear motors, plastic wheels (set of 4), robot chassis |
| Working | App converts speech to text and sends it over Bluetooth; Arduino reads serial data and sets L298N direction/enable pins |
| Advantages / limitations / future scope | Hands-free, low-cost, assistive potential; Bluetooth range (~10 m) and recognition clarity limits; wheelchair/home-automation/surveillance extensions |
| Arduino code | Original sketch printed in the report — transcribed in `code/original_report_sketch.ino` |
| Conclusion | Practical integration of Arduino, Bluetooth communication and motor control |

## Verified specifics from the report

- **Controller:** Arduino Uno R3 SMD (ATmega328P, 14 digital I/O, 6 analog inputs, 16 MHz).
- **Bluetooth:** HC-05 6-pin module (EN, VCC, GND, TXD, RXD, STATE), 3.3 V logic / 5 V supply, ~10 m range, 9600 baud in the sketch.
- **Motor driver:** L298N dual-channel H-bridge, up to 2 A per channel, direction inputs + PWM enable pins, onboard heatsink.
- **Motors:** BO (battery-operated) DC gear motors, 3–12 V range; report text describes four motors/wheels (one per wheel). Note: the report's circuit diagram draws two gear motors (one per driver channel) — a common simplification in the diagram.
- **Power:** two 3.7 V Li-ion cells in series ≈ 7.4 V for Arduino + L298N, with holder, switch and universal charger.
- **Original pin mapping (from the report's code):** motor direction pins 3, 5, 6, 9; enable/PWM pins 10, 11. Confirmed motor outputs: **OUT1/OUT2 → left motors, OUT3/OUT4 → right motors**.
- **Original behaviour:** FORWARD/BACKWARD run 5 s at PWM 210 then auto-stop; LEFT/RIGHT run 2.5 s at PWM 190 then auto-stop; STOP halts immediately. Commands are matched case-insensitively after trimming.
