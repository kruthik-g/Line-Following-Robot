// ==========================================
// 1. PIN DEFINITIONS
// ==========================================
const int enA = 5;   // Left motor PWM
const int in1 = 7;   // Left motor direction 1
const int in2 = 8;   // Left motor direction 2

const int enB = 6;   // Right motor PWM
const int in3 = 11;  // Right motor direction 1
const int in4 = 12;  // Right motor direction 2

const int leftSensor   = A0;
const int centerSensor = A1;
const int rightSensor  = A2;

// ==========================================
// 2. TUNING PARAMETERS
// ==========================================
const int threshold = 500;
const int baseSpeed = 160;
const int maxSpeed  = 255;

float Kp = 40.0;   // Proportional gain
float Ki = 0.05;   // Integral gain
float Kd = 20.0;   // Derivative gain

float error     = 0;
float lastError = 0;
float integral  = 0;

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);

  Serial.begin(9600);
}

void loop() {
  int leftVal   = analogRead(leftSensor);
  int centerVal = analogRead(centerSensor);
  int rightVal  = analogRead(rightSensor);

  // Lower reading = Black line (~54), Higher = White (~970)
  bool L = (leftVal < threshold);
  bool C = (centerVal < threshold);
  bool R = (rightVal < threshold);

  // Error calculation (weighted position)
  if (L && C && R) {
    error = 0;      // Intersection: go straight
    integral = 0;
  } else if (L && !C && !R) {
    error = -2;     // Far left
  } else if (L && C && !R) {
    error = -1;     // Slightly left
  } else if (!L && C && !R) {
    error = 0;      // Centered
  } else if (!L && C && R) {
    error = 1;      // Slightly right
  } else if (!L && !C && R) {
    error = 2;      // Far right
  } else {
    error = lastError; // Line lost: hold last known direction
  }

  // --- PID MATH TERMS (Proportional, Integral, Derivative) ---
  float P = Kp * error;

  integral = integral + error;
  integral = constrain(integral, -50, 50); // Anti-windup clamp
  float I = Ki * integral;

  float derivative = error - lastError;
  float D = Kd * derivative;

  float pidOutput = P + I + D;
  lastError = error;

  // --- APPLY CONTINUOUS PWM TO MOTORS ---
  int leftSpeed  = constrain(baseSpeed + (int)pidOutput, 0, maxSpeed);
  int rightSpeed = constrain(baseSpeed - (int)pidOutput, 0, maxSpeed);

  analogWrite(enA, leftSpeed);
  analogWrite(enB, rightSpeed);

  // Serial Monitor debug output
  Serial.print("L:"); Serial.print(leftVal); Serial.print("("); Serial.print(L); Serial.print(") ");
  Serial.print("C:"); Serial.print(centerVal); Serial.print("("); Serial.print(C); Serial.print(") ");
  Serial.print("R:"); Serial.print(rightVal); Serial.print("("); Serial.print(R); Serial.print(") ");
  Serial.print("| Err:"); Serial.print(error);
  Serial.print(" | P:"); Serial.print(P);
  Serial.print(" I:"); Serial.print(I);
  Serial.print(" D:"); Serial.print(D);
  Serial.print(" | Out:"); Serial.print(pidOutput);
  Serial.print(" | L_PWM:"); Serial.print(leftSpeed);
  Serial.print(" | R_PWM:"); Serial.println(rightSpeed);

  delay(20);
}