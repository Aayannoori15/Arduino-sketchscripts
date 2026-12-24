#include <Preferences.h>

Preferences prefs;

void setup() {
  Serial.begin(115200);
  delay(1000);

  prefs.begin("myapp", false);          // open storage box

  int count = prefs.getInt("count", 0); // read saved number (0 if first time)
  count++;                              // add 1
  prefs.putInt("count", count);         // save it back

  prefs.end();                          // close box

  Serial.print("This board has started ");
  Serial.print(count);
  Serial.println(" times");
}

void loop() {
}