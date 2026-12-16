// ===== 1. Shield pins (fixed by the shield's wiring) =====
const int LATCH  = 12;
const int CLK    = 4;
const int ENABLE = 7;
const int DATA   = 8;

// ===== 2. Lookup lists for motors M1..M4 =====
const int  speedPin[4] = {11, 3, 6, 5};   // speed (PWM) pin of each motor
const byte bitA[4]     = {2, 1, 5, 0};    // switch number for "forward"
const byte bitB[4]     = {3, 4, 7, 6};    // switch number for "backward"

// ===== 3. Notebook copy of the 8 direction switches =====
byte state = 0;   // all off at start

// ===== 4. Send the notebook to the shield =====
void sendState() {
  digitalWrite(LATCH, LOW);               // get ready
  shiftOut(DATA, CLK, MSBFIRST, state);   // send 8 bits
  digitalWrite(LATCH, HIGH);              // apply them
}

// ===== 5. Control one motor =====
// m = 1..4, dir = 1 forward / -1 backward / 0 stop, speed = 0..255
void motor(int m, int dir, int speed) {
  int i = m - 1;                          // list slot for this motor

  bitClear(state, bitA[i]);               // forward switch OFF
  bitClear(state, bitB[i]);               // backward switch OFF

  if (dir == 1)  bitSet(state, bitA[i]);  // forward  → forward switch ON
  if (dir == -1) bitSet(state, bitB[i]);  // backward → backward switch ON

  sendState();                            // update the shield (direction)

  if (dir == 0) {
    analogWrite(speedPin[i], 0);          // stop → speed 0
  } else {
    analogWrite(speedPin[i], speed);      // set speed
  }
}

// ===== 6. Car moves =====
const int RIGHT = 1;   // right wheel on M1
const int LEFT  = 4;   // left wheel on M4

void forward(int s) {
  motor(LEFT, 1, s);
  motor(RIGHT, 1, s);
}

void backward(int s) {
  motor(LEFT, -1, s);
  motor(RIGHT, -1, s);
}

void spinLeft(int s) {
  motor(LEFT, -1, s);
  motor(RIGHT, 1, s);
}

void spinRight(int s) {
  motor(LEFT, 1, s);
  motor(RIGHT, -1, s);
}

void curveLeft(int s) {
  motor(LEFT, 1, s / 2);    // left slower
  motor(RIGHT, 1, s);
}

void curveRight(int s) {
  motor(LEFT, 1, s);
  motor(RIGHT, 1, s / 2);   // right slower
}

void stopCar() {
  motor(LEFT, 0, 0);
  motor(RIGHT, 0, 0);
}

// ===== 7. Setup: runs once =====
void setup() {
  pinMode(LATCH, OUTPUT);
  pinMode(CLK, OUTPUT);
  pinMode(ENABLE, OUTPUT);
  pinMode(DATA, OUTPUT);

  for (int i = 0; i < 4; i++) {
    pinMode(speedPin[i], OUTPUT);
  }

  digitalWrite(ENABLE, LOW);   // turn the shield's switches on
  stopCar();                   // start stopped
}

// ===== 8. Loop: test drive, repeats forever =====
void loop() {
  forward(200);    delay(1500);
  stopCar();       delay(500);

  backward(200);   delay(1500);
  stopCar();       delay(500);

  spinLeft(200);   delay(600);
  stopCar();       delay(500);

  spinRight(200);  delay(600);
  stopCar();       delay(500);

  curveLeft(200);  delay(1500);
  stopCar();       delay(500);

  curveRight(200); delay(1500);
  stopCar();       delay(2000);
}