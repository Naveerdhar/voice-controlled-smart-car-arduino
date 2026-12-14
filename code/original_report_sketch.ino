/*
  Voice-Controlled Smart Car Using Bluetooth and Arduino
  -------------------------------------------------------
  ORIGINAL SKETCH transcribed from the diploma project report
  (Chapter 8, "Arduino Code"), Andhra Polytechnic, Kakinada,
  2022-2025 batch project.

  Transcription notes (only changes made):
    - The report prints "const String command;" and later assigns
      to it, which does not compile. "const" is removed here so
      the sketch builds; logic is otherwise unchanged.
    - Formatting/whitespace cleaned up.

  Pin mapping as printed in the report:
    m11 -> pin 3,  m12 -> pin 5   (motor channel 1 direction)
    m21 -> pin 6,  m22 -> pin 9   (motor channel 2 direction)
    en1 -> pin 10, en2 -> pin 11  (enable / PWM speed)
  Motor outputs (confirmed for the original build):
    L298 OUT1/OUT2 -> left motors, OUT3/OUT4 -> right motors.

  Behaviour: each recognised voice command runs for a fixed time
  (forward/backward 5 s at PWM 210; left/right 2.5 s at PWM 190)
  and then stops automatically. "STOP" stops immediately.
  Commands arrive as text over Bluetooth (HC-05, 9600 baud) from
  a smartphone voice-control app.
*/

#define m11 3
#define m12 5
#define m21 6
#define m22 9
#define en1 10
#define en2 11

String command;  // report prints "const String command;" (see note above)

void setup() {
  pinMode(m11, OUTPUT);
  pinMode(m12, OUTPUT);
  pinMode(m21, OUTPUT);
  pinMode(m22, OUTPUT);
  pinMode(en1, OUTPUT);
  pinMode(en2, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  if (Serial.available()) {
    command = Serial.readStringUntil('\n');
    command.trim();
    Serial.print("Received: ");
    Serial.println(command);
    command.toUpperCase();

    if (command == "FORWARD") {
      forward();
      analogWrite(en1, 210);
      analogWrite(en2, 210);
      delay(5000);
      stop();
    } else if (command == "BACKWARD") {
      backward();
      analogWrite(en1, 210);
      analogWrite(en2, 210);
      delay(5000);
      stop();
    } else if (command == "RIGHT") {
      right();
      analogWrite(en1, 190);
      analogWrite(en2, 190);
      delay(2500);
      stop();
    } else if (command == "LEFT") {
      left();
      analogWrite(en1, 190);
      analogWrite(en2, 190);
      delay(2500);
      stop();
    } else if (command == "STOP") {
      stop();
    }
  }
  delay(100);
}

void forward() {
  digitalWrite(m11, 1);
  digitalWrite(m12, 0);
  digitalWrite(m21, 1);
  digitalWrite(m22, 0);
}

void backward() {
  digitalWrite(m11, 0);
  digitalWrite(m12, 1);
  digitalWrite(m21, 0);
  digitalWrite(m22, 1);
}

void left() {
  digitalWrite(m11, 1);
  digitalWrite(m12, 0);
  digitalWrite(m21, 0);
  digitalWrite(m22, 1);
}

void right() {
  digitalWrite(m11, 0);
  digitalWrite(m12, 1);
  digitalWrite(m21, 1);
  digitalWrite(m22, 0);
}

void stop() {
  digitalWrite(m11, 0);
  digitalWrite(m12, 0);
  digitalWrite(m21, 0);
  digitalWrite(m22, 0);
}
