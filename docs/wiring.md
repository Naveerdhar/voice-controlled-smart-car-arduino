# Wiring — Voice-Controlled Smart Car

> Two wirings are documented: the **original pin mapping from the diploma project report** (used by [`code/original_report_sketch.ino`](../code/original_report_sketch.ino)) and the **reference wiring** used by the reconstructed sketch in [`code/voice_controlled_car.ino`](../code/voice_controlled_car.ino). The confirmed motor-output assignment from the original build is: **L298 OUT1/OUT2 → left motors, OUT3/OUT4 → right motors.**

## HC-05 Bluetooth module ↔ Arduino

| HC-05 pin | Connects to | Note |
|---|---|---|
| VCC | Arduino 5V | HC-05 module boards accept 5V input |
| GND | Arduino GND | Common ground (essential) |
| TXD | Arduino RX (pin 0) | Cross connection: module TX → Arduino RX |
| RXD | Arduino TX (pin 1) | Cross connection; use a voltage divider (e.g. 1kΩ + 2kΩ) because HC-05 RX is 3.3V logic |

⚠️ Disconnect the HC-05 from pins 0/1 while uploading code over USB — those pins are shared with the USB serial interface.

## L298N motor driver ↔ Arduino (original report wiring)

From the original sketch in the project report (`m11`=3, `m12`=5, `m21`=6, `m22`=9, `en1`=10, `en2`=11):

| L298N pin | Arduino pin | Function |
|---|---|---|
| IN1 (m11) | 3 | Channel 1 direction |
| IN2 (m12) | 5 | Channel 1 direction |
| IN3 (m21) | 6 | Channel 2 direction |
| IN4 (m22) | 9 | Channel 2 direction |
| ENA (en1) | 10 (PWM) | Channel 1 speed (210 forward/backward, 190 turns) |
| ENB (en2) | 11 (PWM) | Channel 2 speed (210 forward/backward, 190 turns) |
| GND | GND | Common ground with Arduino and battery negative |
| VCC (motor supply) | ≈7.4 V battery pack positive (2 × 3.7 V Li-ion in series, via switch) | Motor supply |

## L298 motor driver ↔ Arduino (reference wiring)

| L298 pin | Arduino pin | Function |
|---|---|---|
| ENA | 5 (PWM) | Speed control, left motors |
| ENB | 6 (PWM) | Speed control, right motors |
| IN1 | 7 | Left motor direction |
| IN2 | 8 | Left motor direction |
| IN3 | 9 | Right motor direction |
| IN4 | 10 | Right motor direction |
| GND | GND | Common ground with Arduino and battery negative |
| VCC (motor supply) | Battery pack positive | Separate motor supply; check your module's voltage limits |

Remove the ENA/ENB jumpers on the module if you use PWM speed control from the Arduino.

## Motors

| L298 output | Motors |
|---|---|
| OUT1 / OUT2 | **Left** side DC motors |
| OUT3 / OUT4 | **Right** side DC motors |

If a side rotates opposite to the command, swap that side's two motor wires (power off first).

## Power notes & safety

- Original power setup: two 3.7 V Li-ion cells in series (≈7.4 V) with holder and switch, recharged with a universal Li-ion charger. Power the motors through the L298N motor-supply input; do not power motors from the Arduino 5V pin.
- Always join grounds: battery negative, L298 GND and Arduino GND must be common, otherwise control signals have no reference.
- Check motor current against the L298 module rating before running; the driver can get hot — its heatsink must stay fitted.
- Test with the wheels lifted off the ground first.
- Never change wiring with power connected.
