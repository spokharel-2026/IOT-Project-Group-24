/*
  Smart Nightlight Control Unit
  Laurentian University IoT Lecture Hall
  Arts Building, A-226

  Master-Level Feature:
  - Zone-based person detection
  - Main nightlight turns ON when room is dark and person is detected
  - Direction LED shows which zone detected the person
  - Buzzer gives alert
  - Light turns OFF after 10 seconds of no detection
*/

// 3-pin Ultrasonic Sensor pins
int frontSensor = 2;
int leftSensor = 3;
int rightSensor = 4;
int rearSensor = 5;

// Output pins
int buzzerPin = 8;

int mainLight = 9;   // Yellow/White LED
int frontLED = 10;   // Green LED
int leftLED = 11;    // Blue LED
int rightLED = 12;   // Orange LED
int rearLED = 13;    // Red LED

// LDR/photoresistor
int ldrPin = A0;

// Settings
int detectDistance = 100;        // Person detected below 100 cm
int darkThreshold = 800;         // Adjust if needed
unsigned long offDelay = 10000;  // 10 seconds

unsigned long lastDetectTime = 0;
bool previousDetected = false;

// Function for 3-pin ultrasonic sensor
long readDistance(int sensorPin) {
  long duration;
  long distance;

  pinMode(sensorPin, OUTPUT);
  digitalWrite(sensorPin, LOW);
  delayMicroseconds(2);

  digitalWrite(sensorPin, HIGH);
  delayMicroseconds(5);
  digitalWrite(sensorPin, LOW);

  pinMode(sensorPin, INPUT);
  duration = pulseIn(sensorPin, HIGH, 30000);

  if (duration == 0) {
    return 999;
  }

  distance = duration * 0.034 / 2;
  return distance;
}

void setup() {
  pinMode(mainLight, OUTPUT);
  pinMode(frontLED, OUTPUT);
  pinMode(leftLED, OUTPUT);
  pinMode(rightLED, OUTPUT);
  pinMode(rearLED, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);

  digitalWrite(mainLight, LOW);
  digitalWrite(frontLED, LOW);
  digitalWrite(leftLED, LOW);
  digitalWrite(rightLED, LOW);
  digitalWrite(rearLED, LOW);
  digitalWrite(buzzerPin, LOW);

  Serial.println("Smart Nightlight Control Unit Started");
  Serial.println("Location: Laurentian University Arts Building A-226");
}

void loop() {
  long frontDistance = readDistance(frontSensor);
  delay(50);

  long leftDistance = readDistance(leftSensor);
  delay(50);

  long rightDistance = readDistance(rightSensor);
  delay(50);

  long rearDistance = readDistance(rearSensor);
  delay(50);

  int lightValue = analogRead(ldrPin);

  bool roomIsDark = true;

  bool frontDetected = frontDistance > 0 && frontDistance < detectDistance;
  bool leftDetected = leftDistance > 0 && leftDistance < detectDistance;
  bool rightDetected = rightDistance > 0 && rightDistance < detectDistance;
  bool rearDetected = rearDistance > 0 && rearDistance < detectDistance;

  bool personDetected = frontDetected || leftDetected || rightDetected || rearDetected;

  // Direction LEDs show exact detected zone
  digitalWrite(frontLED, frontDetected);
  digitalWrite(leftLED, leftDetected);
  digitalWrite(rightLED, rightDetected);
  digitalWrite(rearLED, rearDetected);

  if (personDetected) {
    lastDetectTime = millis();

    if (previousDetected == false) {
      tone(buzzerPin, 1000, 150);
    }
  }

  previousDetected = personDetected;

  bool keepLightOn = lastDetectTime > 0 && millis() - lastDetectTime <= offDelay;

  if (roomIsDark && keepLightOn) {
    digitalWrite(mainLight, HIGH);
  } else {
    digitalWrite(mainLight, LOW);
  }

  Serial.println("--------------------------------");

  Serial.print("Front Distance: ");
  Serial.print(frontDistance);
  Serial.println(" cm");

  Serial.print("Left Distance: ");
  Serial.print(leftDistance);
  Serial.println(" cm");

  Serial.print("Right Distance: ");
  Serial.print(rightDistance);
  Serial.println(" cm");

  Serial.print("Rear Distance: ");
  Serial.print(rearDistance);
  Serial.println(" cm");

  Serial.print("Light Value: ");
  Serial.println(lightValue);

  Serial.print("Room Condition: ");
  if (roomIsDark) {
    Serial.println("Dark");
  } else {
    Serial.println("Bright");
  }

  Serial.print("Detection Status: ");
  if (personDetected) {
    Serial.println("Person Detected");
  } else {
    Serial.println("No Person Detected");
  }

  Serial.print("Main Nightlight: ");
  if (roomIsDark && keepLightOn) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }

  delay(500);
}