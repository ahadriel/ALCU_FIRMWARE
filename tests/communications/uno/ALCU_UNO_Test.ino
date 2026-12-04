/*
  ALCU basic communications test — Arduino Uno
  Receives a line from ESP8266 and replies with UNO_ACK.
  SoftwareSerial: D10=RX, D11=TX; USB Serial is for diagnostics.
*/
#include <SoftwareSerial.h>

SoftwareSerial espLink(10, 11); // RX, TX
String incoming;

void setup() {
  Serial.begin(9600);
  espLink.begin(9600);
  Serial.println("ALCU Uno communications test ready");
}

void loop() {
  while (espLink.available()) {
    char c = (char)espLink.read();
    if (c == '\n') {
      incoming.trim();
      if (incoming.length()) {
        Serial.print("[UART RX] ");
        Serial.println(incoming);

        int comma = incoming.indexOf(',');
        String sequence = comma >= 0 ? incoming.substring(comma + 1) : "0";
        String reply = "UNO_ACK," + sequence;
        espLink.println(reply);

        Serial.print("[UART TX] ");
        Serial.println(reply);
      }
      incoming = "";
    } else if (c != '\r') {
      incoming += c;
      if (incoming.length() > 60) incoming = "";
    }
  }
}
