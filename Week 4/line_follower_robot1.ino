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

const int startButton  = 2;   // Push button between Pin 2 and GND
const int statusLed    = 13;  // Built-in LED (or external LED + 220Ω to GND)

// ==========================================
// 2. TUNING & SPEED PARAMETERS
// ==========================================
const int threshold   = 500;  // Black ≈ 54, White ≈ 968-974
const int baseSpeed   = 160;
const int maxSpeed    = 255;
const int searchSpeed = 120;  // Pivot speed when searching for lost line

float Kp = 40.0;
float Ki = 0.05;
float Kd = 20.0;

// ==========================================
// 3. STATE VARIABLES
// ==========================================
float error     = 0;
float lastError = 0;
float integral  = 0;

bool isRunning      = false;
bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

bool isSearching = false;
unsigned long searchStartTime = 0;
const unsigned long reverseSweepMs = 800;   // Flip direction after 0.8s
const unsigned long searchTimeoutMs = 3000; // Stop safely after 3s

// ==========================================
// 4. SETUP
// ==========================================
void setup() {
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  pinMode(startButton, INPUT_PULLUP);
  pinMode(statusLed, OUTPUT);

  stopMotors();
  Serial.begin(9600);
  Serial.println("Ready. Press Start button (Pin 2) to begin.");
}

// ==========================================
// 5. MAIN LOOP
// ==========================================
void loop() {
  checkStartButton();

  if (!isRunning) {
    stopMotors();
    blinkLed(500); // Slow blink = Idle / waiting for Start
    return;
  }

  int leftVal   = analogRead(leftSensor);
  int centerVal = analogRead(centerSensor);
  int rightVal  = analogRead(rightSensor);

  // Lower reading = Black line
  bool L = (leftVal < threshold);
  bool C = (centerVal < threshold);
  bool R = (rightVal < threshold);

  // --- LINE LOSS HANDLING (SEARCH BEHAVIOR) ---
  if (!L && !C && !R) {
    if (!isSearching) {
      isSearching = true;
      searchStartTime = millis();
      integral = 0;
    }

    unsigned long elapsed = millis() - searchStartTime;
    blinkLed(100); // Fast blink = Searching for line

    if (elapsed > searchTimeoutMs) {
      // Failed to find line in time -> safe stop & return to idle
      isRunning = false;
      isSearching = false;
      stopMotors();
      Serial.println("Line lost timeout -> STOPPED (Idle)");
      return;
    }

    // Pivot toward last seen side first, then reverse sweep
    int searchDir = (lastError < 0) ? -1 : 1;
    if (elapsed > reverseSweepMs) {
      searchDir = -searchDir;
    }

    pivotSearch(searchDir);
    Serial.print("SEARCHING | Dir:"); Serial.print(searchDir);
    Serial.print(" | Elapsed(ms):"); Serial.println(elapsed);
    delay(20);
    return;
  }

  // Line found -> exit search mode, solid LED ON
  isSearching = false;
  digitalWrite(statusLed, HIGH);

  // --- ERROR CALCULATION ---
  if (L && C && R) {
    error = 0;        // Intersection -> go straight
    integral = 0;
  } else if (L && !C && !R) {
    error = -2;       // Far left
  } else if (L && C && !R) {
    error = -1;       // Slightly left
  } else if (!L && C && !R) {
    error = 0;        // Centered
  } else if (!L && C && R) {
    error = 1;        // Slightly right
  } else if (!L && !C && R) {
    error = 2;        // Far right
  }

  // --- PID MATH ---
  float P = Kp * error;

  integral = constrain(integral + error, -50, 50);
  float I = Ki * integral;

  float derivative = error - lastError;
  float D = Kd * derivative;

  float pidOutput = P + I + D;
  lastError = error;

  // --- APPLY CONTINUOUS PWM ---
  int leftSpeed  = constrain(baseSpeed + (int)pidOutput, 0, maxSpeed);
  int rightSpeed = constrain(baseSpeed - (int)pidOutput, 0, maxSpeed);

  driveForward(leftSpeed, rightSpeed);

  Serial.print("TRACK | L:"); Serial.print(leftVal);
  Serial.print(" C:"); Serial.print(centerVal);
  Serial.print(" R:"); Serial.print(rightVal);
  Serial.print(" | Err:"); Serial.print(error);
  Serial.print(" | Out:"); Serial.print(pidOutput);
  Serial.print(" | L_PWM:"); Serial.print(leftSpeed);
  Serial.print(" | R_PWM:"); Serial.println(rightSpeed);

  delay(20);
}

// ==========================================
// 6. HELPER FUNCTIONS
// ==========================================
void checkStartButton() {
  bool reading = digitalRead(startButton);
  if (reading != lastButtonState && (millis() - lastDebounceTime) > debounceDelay) {
    lastDebounceTime = millis();
    if (reading == LOW) {
      isRunning = !isRunning;
      isSearching = false;
      integral = 0;
      lastError = 0;
      Serial.println(isRunning ? "STARTED" : "PAUSED");
    }
  }
  lastButtonState = reading;
}

void driveForward(int leftPWM, int rightPWM) {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enA, leftPWM);
  analogWrite(enB, rightPWM);
}

void pivotSearch(int dir) {
  if (dir < 0) {
    // Pivot left in place
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  } else {
    // Pivot right in place
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  }
  analogWrite(enA, searchSpeed);
  analogWrite(enB, searchSpeed);
}

void stopMotors() {
  analogWrite(enA, 0);
  analogWrite(enB, 0);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

void blinkLed(unsigned long intervalMs) {
  static unsigned long lastToggle = 0;
  static bool ledState = LOW;
  if (millis() - lastToggle >= intervalMs) {
    lastToggle = millis();
    ledState = !ledState;
    digitalWrite(statusLed, ledState);
  }
}
