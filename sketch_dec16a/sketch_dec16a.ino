#include <Servo.h>
Servo myServo;

// ===== 1. Pins =====
const int LATCH  = 12;
const int CLK    = 4;
const int ENABLE = 7;
const int DATA   = 8;
const int trig   = A0;
const int echo   = A1;

// ===== 2. Motor lookup lists (M1..M4) =====
const int  speedPin[4] = {11, 3, 6, 5};
const byte bitA[4]     = {2, 1, 5, 0};
const byte bitB[4]     = {3, 4, 7, 6};

// ===== 3. Direction switches =====
byte state = 0;

// ===== 4. Send switches to the shield =====
void sendState() {
  digitalWrite(LATCH, LOW);
  shiftOut(DATA, CLK, MSBFIRST, state);
  digitalWrite(LATCH, HIGH);
}

// ===== 5. Control one motor =====
void motor(int m, int dir, int speed) {
  int i = m - 1;
  bitClear(state, bitA[i]);
  bitClear(state, bitB[i]);
  if (dir == 1)  bitSet(state, bitA[i]);
  if (dir == -1) bitSet(state, bitB[i]);
  sendState();
  if (dir == 0) {
    analogWrite(speedPin[i], 0);
  } else {
    analogWrite(speedPin[i], speed);
  }
}

// ===== 6. Car moves =====
const int RIGHT = 1;   // right wheel on M1
const int LEFT  = 4;   // left wheel on M4

void forward(int s)   { motor(LEFT, 1, s);  motor(RIGHT, 1, s); }
void backward(int s)  { motor(LEFT, -1, s); motor(RIGHT, -1, s); }
void spinLeft(int s)  { motor(LEFT, -1, s); motor(RIGHT, 1, s); }
void spinRight(int s) { motor(LEFT, 1, s);  motor(RIGHT, -1, s); }
void stopCar()        { motor(LEFT, 0, 0);  motor(RIGHT, 0, 0); }

void turnLeft(int s) {          // dodge left, then stop
  spinLeft(s);
  delay(500);                   // tune: how far it turns
  stopCar();
}

void turnRight(int s) {         // dodge right, then stop
  spinRight(s);
  delay(500);                   // tune
  stopCar();
}

void turnAround(int s) {        // U-turn
  spinLeft(s);
  delay(1200);                  // tune for ~180°
  stopCar();
}

// ===== 7. Ultrasonic: true = obstacle closer than 50 cm =====
bool check_obstruction_distance() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long duration = pulseIn(echo, HIGH, 30000);   // give up after 30 ms
  float distance = duration * 0.0343 / 2;

  if (duration > 0 && distance < 30) {
    return true;     // obstacle
  } else {
    return false;    // clear (or no echo)
  }
}

// ===== 8. Setup =====
void setup() {
  pinMode(LATCH, OUTPUT);
  pinMode(CLK, OUTPUT);
  pinMode(ENABLE, OUTPUT);
  pinMode(DATA, OUTPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  for (int i = 0; i < 4; i++) {
    pinMode(speedPin[i], OUTPUT);
  }

  digitalWrite(ENABLE, LOW);
  stopCar();

  myServo.attach(10);   // SER1
  myServo.write(90);    // face forward
  delay(500);

  randomSeed(analogRead(A3));   // A3 must be unconnected
}

// ===== 9. Loop =====
void loop() {
  if (check_obstruction_distance()) {
    stopCar();
    bool ad[2];

    myServo.write(0);                      // look to the 0° side (usually RIGHT)
    delay(400);
    ad[0] = check_obstruction_distance();

    myServo.write(180);                    // look to the 180° side (usually LEFT)
    delay(400);
    ad[1] = check_obstruction_distance();

    myServo.write(90);                     // face forward again
    delay(300);

    if (ad[0] == true && ad[1] == false) {
      turnLeft(200);                       // right blocked → go left
    }
    else if (ad[0] == false && ad[1] == true) {
      turnRight(200);                      // left blocked → go right
    }
    else if (ad[0] == true && ad[1] == true) {
      turnAround(200);                     // both blocked → turn around
    }
    else {
      int a = random(2);                   // both clear → pick a side
      if (a == 1) {
        turnRight(200);
      } else {
        turnLeft(200);
      }
    }
  }
  else {
    forward(200);
  }

  delay(50);
}