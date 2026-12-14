#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int led = 9;
int threshold = 500;              // adjust after testing

void setup() {
  pinMode(led, OUTPUT);
  lcd.init();
  lcd.backlight();
}

void loop() {
  int level = analogRead(A0);     // 0–1023 reflection level

  lcd.clear();
  lcd.print("Level: ");
  lcd.print(level);

  lcd.setCursor(0, 1);
  if (level < threshold) {        // lower = more reflection (most modules)
    digitalWrite(led, HIGH);
    lcd.print("Object detected");
  } else {
    digitalWrite(led, LOW);
    lcd.print("Nothing");
  }

  delay(300);
}