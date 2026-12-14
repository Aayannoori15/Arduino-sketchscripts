#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#define DHTPIN 8
#define DHTTYPE DHT11

LiquidCrystal_I2C lcd(0x27,16,2);

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,1);
  dht.begin();

}

void loop() {
  lcd.clear();
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read DHT11");
  } 
  else {
    lcd.setCursor(0,0);
    lcd.print("humidity:");
    lcd.print(h);
    lcd.setCursor(0,1);
    lcd.print("temprature:");
    lcd.print(t);
    
    

  }
  delay(2000);

}
