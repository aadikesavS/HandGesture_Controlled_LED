#include <WiFi.h>
#include <WebSocketsServer.h>

const char* ssid = "iQOO Z9x 5G";
const char* password = "12345678";

WebSocketsServer webSocket = WebSocketsServer(81);

#define RED_PIN 25
#define GREEN_PIN 26
#define BLUE_PIN 27

void allOff() {
digitalWrite(RED_PIN, LOW);
digitalWrite(GREEN_PIN, LOW);
digitalWrite(BLUE_PIN, LOW);
}

void setColor(String cmd) {
allOff();

if (cmd == "RED") {
digitalWrite(RED_PIN, HIGH);
}

else if (cmd == "GREEN") {
digitalWrite(GREEN_PIN, HIGH);
}

else if (cmd == "BLUE") {
digitalWrite(BLUE_PIN, HIGH);
}

else if (cmd == "RED_GREEN") {
digitalWrite(RED_PIN, HIGH);
digitalWrite(GREEN_PIN, HIGH);
}

else if (cmd == "RED_BLUE") {
digitalWrite(RED_PIN, HIGH);
digitalWrite(BLUE_PIN, HIGH);
}

else if (cmd == "GREEN_BLUE") {
digitalWrite(GREEN_PIN, HIGH);
digitalWrite(BLUE_PIN, HIGH);
}

else if (cmd == "OFF") {
allOff();
}
}

void webSocketEvent(
uint8_t num,
WStype_t type,
uint8_t * payload,
size_t length
) {

switch(type) {

case WStype_CONNECTED:
  Serial.println("Client Connected");
  break;

case WStype_DISCONNECTED:
  Serial.println("Client Disconnected");
  break;

case WStype_TEXT: {

  String command = String((char*)payload);

  Serial.print("Received: ");
  Serial.println(command);

  setColor(command);

  break;
}

default:
  break;

}
}

void setup() {

Serial.begin(115200);

pinMode(RED_PIN, OUTPUT);
pinMode(GREEN_PIN, OUTPUT);
pinMode(BLUE_PIN, OUTPUT);

allOff();

WiFi.begin(ssid, password);

Serial.print("Connecting");

while (WiFi.status() != WL_CONNECTED) {
delay(500);
Serial.print(".");
}

Serial.println();
Serial.println("WiFi Connected");
Serial.print("ESP32 IP Address: ");
Serial.println(WiFi.localIP());

webSocket.begin();
webSocket.onEvent(webSocketEvent);

Serial.println("WebSocket Started");
}

void loop() {
webSocket.loop();
}
