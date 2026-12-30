#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "RTClib.h"

LiquidCrystal_I2C lcd(0x27, 16, 2); 
RTC_DS1307 rtc; 

// Pins
const int TMP_PIN = A0;     
const int FLAME_PIN = A1;   
const int FIRE_LED = 7;     
const int PIEZO_PIN = 8;    
const int RELAY_PIN = 9;    


#define USE_NTC true   

// Thresholds
const float FIRE_TEMP_C = 45.0;   
const int FLAME_THRESHOLD = 700;  
const unsigned long BELL_DURATION_MS = 5000UL; 

// Schedule (HH:MM)
const int scheduleCount = 10;
int scheduleH[scheduleCount] = {9, 10, 11, 12, 12, 13, 14, 15, 18, 16};
int scheduleM[scheduleCount] = {30, 20, 10, 0, 50, 40, 30, 20, 58, 10};

int lastBellMinute = -1;
unsigned long bellActiveUntil = 0;

// --- NTC calculation ---
float readNTC_C() {
  int adc = analogRead(TMP_PIN);

  if (adc <= 0 || adc >= 1023) return -1000;

  const float R_FIXED = 10000.0;
  const float R0 = 10000.0;
  const float T0 = 298.15;
  const float BETA = 3950.0;

  float R_ntc = R_FIXED * ((float)adc / (1023.0 - adc));
  float invT = (1.0 / T0) +(1.0 / BETA) * log(R_ntc / R0);
  float tempK = 1.0 / invT;
  return tempK - 273.15;
}

// --- TMP36 calculation ---
float readTMP36_C() {
  int rawTmp = analogRead(TMP_PIN);
  float voltage = rawTmp * 5.0 / 1024.0;
  return (voltage - 0.5) * 100.0;
}

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  if (!rtc.begin()) {
    lcd.setCursor(0, 0);
    lcd.print("RTC NOT FOUND!");
    while (1);
  }

  pinMode(FIRE_LED, OUTPUT);
  pinMode(PIEZO_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("System Starting...");
  delay(2000);
  lcd.clear();
}

void loop() {
  DateTime now = rtc.now();

  // --- Temperature ---
  float tempC;
  if (USE_NTC) tempC = readNTC_C();
  else tempC = readTMP36_C();

  // --- Flame detection ---
  int flameVal = analogRead(FLAME_PIN);
  bool fireDetected = (tempC > FIRE_TEMP_C) || (flameVal > FLAME_THRESHOLD);

  // --- Fire handling ---
  if (fireDetected) {
    digitalWrite(FIRE_LED, HIGH);
  } else {
    digitalWrite(FIRE_LED, LOW);
  }

  // --- Bell scheduling ---
  int currentMinute = now.hour() * 60 + now.minute();
  bool scheduleMatch = false;
  for (int i = 0; i < scheduleCount; i++) {
    if (now.hour() == scheduleH[i] && now.minute() == scheduleM[i] && now.second() == 0) {
      scheduleMatch = true;
      break;
    }
  }

  if (scheduleMatch && !fireDetected && currentMinute != lastBellMinute) {
    bellActiveUntil = millis() + BELL_DURATION_MS;
    lastBellMinute = currentMinute;
  }

  // --- Relay & Buzzer combined logic ---
  if (fireDetected) {
    tone(PIEZO_PIN, 1000);  // continuous alarm
    digitalWrite(RELAY_PIN, LOW);
  } else if (millis() < bellActiveUntil) {
    tone(PIEZO_PIN, 800);   // scheduled bell beep
    digitalWrite(RELAY_PIN, HIGH);
  } else {
    noTone(PIEZO_PIN);
    digitalWrite(RELAY_PIN, LOW);
  }

  // --- LCD Display ---
  lcd.setCursor(0, 0);
  if (now.hour() < 10) lcd.print("0");
  lcd.print(now.hour());
  lcd.print(":");
  if (now.minute() < 10) lcd.print("0");
  lcd.print(now.minute());
  lcd.print(":");
  if (now.second() < 10) lcd.print("0");
  lcd.print(now.second());

  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.print(tempC, 1);
  lcd.print("C ");

  if (fireDetected) {
    lcd.print("FIRE!   ");
  } else if (millis() < bellActiveUntil) {
    lcd.print("BELL    ");
  } else {
    lcd.print("        ");
  }

  delay(200);
}
