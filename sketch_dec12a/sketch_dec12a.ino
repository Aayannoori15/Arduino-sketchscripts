void setup() {
  pinMode(6,OUTPUT);
  pinMode(7,OUTPUT);
  pinMode(8,OUTPUT);

}
void loop() {
  digitalWrite(6,1);
  delay(500);
  digitalWrite(6, 0);
  digitalWrite(7,1);
  delay(500);
  digitalWrite(7, 0);
  digitalWrite(8,1);
  delay(500);
  digitalWrite(8, 0);

}