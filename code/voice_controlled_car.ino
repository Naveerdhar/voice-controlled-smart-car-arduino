/*
  Voice-Controlled Smart Car Using Bluetooth and Arduino
  -------------------------------------------------------
  REFERENCE IMPLEMENTATION reconstructed for documentation
  (December 2026). This is NOT the original diploma project code;
  it is a clean, equivalent sketch written to document how the
  project works and to let others reproduce the behaviour.

  Hardware (reference wiring — see docs/wiring.md):
    - Arduino Uno (or compatible)
    - HC-05 Bluetooth module  (TX -> Arduino RX pin 0 via divider,
                                RX <- Arduino TX pin 1)
      NOTE: disconnect HC-05 while uploading the sketch, because
      pins 0/1 are also used for USB programming.
    - L298 motor driver module
        ENA -> pin 5 (PWM), ENB -> pin 6 (PWM)
        IN1 -> pin 7, IN2 -> pin 8   (left motors,  OUT1/OUT2)
        IN3 -> pin 9, IN4 -> pin 10  (right motors, OUT3/OUT4)
    - DC motors: OUT1/OUT2 = left side, OUT3/OUT4 = right side
    - Common ground between Arduino, HC-05 and L298 is essential.

  Commands (sent from a Bluetooth voice-control app):
    Words:  forward / backward / reverse / left / right / stop
    Single characters: F / B / L / R / S  (case-insensitive)
*/

// ---- Pin definitions (reference wiring) ----
const int ENA = 5;   // PWM speed, left motors
const int ENB = 6;   // PWM speed, right motors
const int IN1 = 7;   // left motor direction
const int IN2 = 8;
const int IN3 = 9;   // right motor direction
const int IN4 = 10;

const int SPEED = 180;  // PWM duty 0-255

String command = "";

void setMotors(bool l1, bool l2, bool r1, bool r2) {
  digitalWrite(IN1, l1); digitalWrite(IN2, l2);
  digitalWrite(IN3, r1); digitalWrite(IN4, r2);
  analogWrite(ENA, SPEED); analogWrite(ENB, SPEED);
}
void moveForward()  { setMotors(HIGH, LOW,  HIGH, LOW);  }
void moveBackward() { setMotors(LOW,  HIGH, LOW,  HIGH); }
void turnLeft()     { setMotors(LOW,  HIGH, HIGH, LOW);  } // left reverse, right forward
void turnRight()    { setMotors(HIGH, LOW,  LOW,  HIGH); }
void stopCar() {
  setMotors(LOW, LOW, LOW, LOW);
  analogWrite(ENA, 0); analogWrite(ENB, 0);
}

void handleCommand(String cmd) {
  cmd.trim(); cmd.toLowerCase();
  if (cmd == "forward"  || cmd == "f")      moveForward();
  else if (cmd == "backward" || cmd == "reverse" || cmd == "b") moveBackward();
  else if (cmd == "left"  || cmd == "l")    turnLeft();
  else if (cmd == "right" || cmd == "r")    turnRight();
  else if (cmd == "stop"  || cmd == "s")    stopCar();
  // Unknown commands are ignored (car keeps its last state).
}

void setup() {
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  stopCar();
  Serial.begin(9600);  // HC-05 default baud rate
}

void loop() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (command.length() > 0) { handleCommand(command); command = ""; }
    } else {
      command += c;
      // Single-character commands act immediately.
      if (command.length() == 1 && String("fblrsFBLRS").indexOf(c) >= 0) {
        // Wait briefly to see whether more characters follow (a word).
        delay(60);
        if (Serial.available() == 0) { handleCommand(command); command = ""; }
      }
    }
  }
}
