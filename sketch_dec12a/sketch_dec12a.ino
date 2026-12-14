#include <Servo.h>
const int trig = 11;
const int echo = 10;
const int led = 7;

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
Servo myServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void checkDistance() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH);
  float distance = duration * 0.0343 / 2;
  if (distance > 400) {
  Serial.println("Out of range");
  }
  else{
    Serial.println(distance);
    lcd.print(distance);
    delay(1000);
    lcd.clear();
  }
              // added
  if (duration > 0 && distance < 5) {
    digitalWrite(led, HIGH);
  } else {
    digitalWrite(led, LOW);
  }
  delay(50);
}

void setup() {
  Serial.begin(9600);                 
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(led, OUTPUT);
  myServo.attach(9);
  lcd.init();
  lcd.backlight();
}

void loop() {
  myServo.write(0);
  delay(3000);
  checkDistance();

  myServo.write(90);
  delay(3000);
  checkDistance();

  myServo.write(180);
  delay(3000);
  checkDistance();
}