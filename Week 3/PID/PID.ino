const int enA = 5;
const int in1 = 7;
const int in2 = 8;
const int enB = 6;
const int in3 = 11;
const int in4 = 12;

const int leftSensor = A0;
const int centerSensor = A1;
const int rightSensor = A2;

const int threshold = 500;
const int baseSpeed = 160;
const int turnSpeed = 140;

int lastError = 0;

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int leftVal = analogRead(leftSensor);
  int centerVal = analogRead(centerSensor);
  int rightVal = analogRead(rightSensor);

  // Lower reading = Dark / Black line
  // (Flip '<' to '>' if your Serial Monitor shows HIGHER numbers on black)
  bool L = (leftVal < threshold);
  bool C = (centerVal < threshold);
  bool R = (rightVal < threshold);

  int error = 0;
  bool stopAll = false;

  if (L && !C && !R) {
    error = -2; // Far left
  } else if (L && C && !R) {
    error = -1; // Slightly left
  } else if (!L && C && !R) {
    error = 0;  // Centered on line
  } else if (!L && C && R) {
    error = 1;  // Slightly right
  } else if (!L && !C && R) {
    error = 2;  // Far right
  } else if (!L && !C && !R) {
    // Lost line: remember last known direction to recover
    error = lastError;
  } else if (L && C && R) {
    // All sensors on black (intersection or stop line)
    stopAll = true;
  }

  // Print values and error to Serial Monitor for debugging
  Serial.print("L: "); Serial.print(leftVal);
  Serial.print(" C: "); Serial.print(centerVal);
  Serial.print(" R: "); Serial.print(rightVal);
  Serial.print(" | Error: "); Serial.println(error);

  if (stopAll) {
    stopMotors();
  } else if (error == 0) {
    moveForward();
    lastError = 0;
  } else if (error == -1) {
    turnLeftSoft();
    lastError = -1;
  } else if (error == -2) {
    turnLeftSharp();
    lastError = -2;
  } else if (error == 1) {
    turnRightSoft();
    lastError = 1;
  } else if (error == 2) {
    turnRightSharp();
    lastError = 2;
  }

  delay(50);
}

void moveForward() {
  analogWrite(enA, baseSpeed);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enB, baseSpeed);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnLeftSoft() {
  analogWrite(enA, turnSpeed / 2);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enB, baseSpeed);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnLeftSharp() {
  analogWrite(enA, 0);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  analogWrite(enB, turnSpeed);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnRightSoft() {
  analogWrite(enA, baseSpeed);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enB, turnSpeed / 2);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnRightSharp() {
  analogWrite(enA, turnSpeed);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enB, 0);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

void stopMotors() {
  analogWrite(enA, 0);
  analogWrite(enB, 0);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}