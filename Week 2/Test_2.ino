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

  Serial.print("L: "); Serial.print(leftVal);
  Serial.print(" C: "); Serial.print(centerVal);
  Serial.print(" R: "); Serial.println(rightVal);

  // Flipped to '>' so a higher reading means "on black"
  bool leftOnLine = (leftVal > threshold);
  bool centerOnLine = (centerVal > threshold);
  bool rightOnLine = (rightVal > threshold);

  if (centerOnLine && !leftOnLine && !rightOnLine) {
    moveForward();
  } else if (leftOnLine && !rightOnLine) {
    turnLeft();
  } else if (rightOnLine && !leftOnLine) {
    turnRight();
  } else {
    stopMotors();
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

void turnLeft() {
  analogWrite(enA, 0);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  analogWrite(enB, turnSpeed);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnRight() {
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