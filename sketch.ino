#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

Servo servo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int trigPin = 10;
const int echoPin = 11;
const int buzzerPin = 6;
const int ledPin = 7;

long duration;
int distance;

void setup() {
  Serial.begin(9600);
  servo.attach(9);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print(" Radar System ");
  lcd.setCursor(0, 1);
  lcd.print("  Starting...");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Sweep left to right
  for (int angle = 0; angle <= 180; angle += 5) {
    servo.write(angle);
    delay(100);
    distance = getDistance();
    displayData(angle, distance);
  }

  // Sweep right to left
  for (int angle = 180; angle >= 0; angle -= 5) {
    servo.write(angle);
    delay(100);
    distance = getDistance();
    displayData(angle, distance);
  }
}

// Measure distance with ultrasonic
int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH, 20000); // timeout 20ms
  int dist = duration * 0.034 / 2; // in cm
  if (dist == 0) dist = 300; // max range when no echo
  return dist;
}

// Show results on LCD + Serial
void displayData(int angle, int dist) {
  // Serial output for plotting
  Serial.print(angle);
  Serial.print(",");
  Serial.println(dist);

  // LCD output
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("A:");
  lcd.print(angle);
  lcd.print(" D:");
  lcd.print(dist);
  lcd.print("cm");

  lcd.setCursor(0, 1);

  if (dist < 20) {
    lcd.print("Obj: NEAR");
    tone(buzzerPin, 1000);       // buzzer ON
    digitalWrite(ledPin, HIGH);  // LED ON
  } else if (dist < 60) {
    lcd.print("Obj: MEDIUM");
    noTone(buzzerPin);           // buzzer OFF
    digitalWrite(ledPin, LOW);
  } else if (dist < 150) {
    lcd.print("Obj: FAR");
    noTone(buzzerPin);
    digitalWrite(ledPin, LOW);
  } else {
    lcd.print("Obj: NONE");
    noTone(buzzerPin);
    digitalWrite(ledPin, LOW);
  }
}
