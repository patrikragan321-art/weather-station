#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Microphone pin
const int micPin = A0;

void setup() {

  // Start LCD
  lcd.init();
  lcd.backlight();

  // Welcome message
  lcd.setCursor(0, 0);
  lcd.print("Wind Meter");

  delay(2000);
  lcd.clear();
}

void loop() {

  int signalMax = 0;
  int signalMin = 1023;

  // Measure sound for 50ms
  unsigned long startMillis = millis();

  while (millis() - startMillis < 50) {

    int sample = analogRead(micPin);

    if (sample > signalMax) {
      signalMax = sample;
    }

    if (sample < signalMin) {
      signalMin = sample;
    }
  }

  // Calculate loudness
  int loudness = signalMax - signalMin;

  // Display on LCD
  lcd.setCursor(0, 0);
  lcd.print("Windiness:");

  lcd.setCursor(0, 1);
  lcd.print(loudness);

  // Clears old digits
  lcd.print("     ");

  delay(50);
}
