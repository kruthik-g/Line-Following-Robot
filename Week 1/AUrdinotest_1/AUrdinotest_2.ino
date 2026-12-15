const int ENA = 5;
const int IN1 = 7;
const int IN2 = 8;
const int ENB = 6;
const int IN3 = 11;
const int IN4 = 12;

const int threshold = 500; // Update to your tested threshold

void setup() {
  Serial.begin(9600);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

void loop() {
  // 1. Read and print sensors
  int left = analogRead(A0);
  int center = analogRead(A1);
  int right = analogRead(A2);

  Serial.print("Sensors -> L: "); 
  Serial.print(left > threshold ? "1 " : "0 ");
  Serial.print("C: "); 
  Serial.print(center > threshold ? "1 " : "0 ");
  Serial.print("R: "); 
  Serial.println(right > threshold ? "1 " : "0 ");

  // 2. Spin Forward
  analogWrite(ENA, 150);
  analogWrite(ENB, 150);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  delay(1000);

  // 3. Spin Backward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  delay(1000);
}
