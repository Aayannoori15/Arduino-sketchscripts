#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int trig = 11;
const int echo = 10;
const int led = 7;
const int buzzer=8;
Servo myServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);
int notes[] = {262, 294, 330, 349, 392, 440, 494, 523};

void setColor(int r, int g, int b) {
  analogWrite(3, r);
  analogWrite(4, g);
  analogWrite(5, b);
}

void moveServo(int angle) {
  myServo.attach(9);
  myServo.write(angle);
  delay(700);          // let it reach the angle
  myServo.detach();    // stop driving it so it stops pulling current
  lcd.init();          // reset LCD in case the power dip scrambled it
  lcd.backlight();
}

void checkDistance() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH);
  float distance = duration * 0.0343 / 2;

  if (duration == 0 || distance >= 400) {
    lcd.print("out of range ");
    setColor(0, 0, 255);
    delay(3000);
    lcd.clear();
  }
  else if (distance < 400 && distance > 100) {
    lcd.print("safe range");
    setColor(0, 255, 0);
    delay(3000);
    lcd.clear();
  }
  else {
    lcd.print("something close");
    setColor(255, 0, 0);
    for (int i = 0; i < 8; i++) {
      tone(buzzer, notes[i]);   // play note
      delay(350); 
    }
    noTone(buzzer);
    lcd.clear();
  }

  delay(50);
}

void setup() {
  Serial.begin(9600);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(led, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(buzzer, OUTPUT);
  lcd.init();
  lcd.backlight();
}

void loop() {
  moveServo(0);
  delay(2300);
  checkDistance();

  moveServo(90);
  delay(2300);
  checkDistance();

  moveServo(180);
  delay(2300);
  checkDistance();
}