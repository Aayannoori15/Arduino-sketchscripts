#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "BSNLFTTH531";
const char* password = "29145310@";

WebServer server(80);    // the web server, on the normal web port (80)
const int LED = 2;       // built-in blue LED

const char page[] = R"(
<html>
<body style="text-align:center; font-family:sans-serif;">
  <h1>ESP32 LED</h1>
  <a href="/on"><button style="font-size:40px; padding:20px 50px;">ON</button></a>
  <br><br>
  <a href="/off"><button style="font-size:40px; padding:20px 50px;">OFF</button></a>
</body>
</html>
)";

void handleRoot() {
  server.send(200, "text/html", page);    // send the page
}

void handleOn() {
  digitalWrite(LED, HIGH);
  server.sendHeader("Location", "/");     // go back to the main page
  server.send(303);
}

void handleOff() {
  digitalWrite(LED, LOW);
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("Connected! Open this on your phone: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);     // main page
  server.on("/on", handleOn);     // ON button
  server.on("/off", handleOff);   // OFF button
  server.begin();
}

void loop() {
  server.handleClient();          // keep checking for button presses
}