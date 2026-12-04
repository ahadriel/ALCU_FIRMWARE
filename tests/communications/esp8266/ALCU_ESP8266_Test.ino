/*
  ALCU basic communications test — ESP8266 NodeMCU
  Receives ESP-NOW pings, forwards them to the Uno over SoftwareSerial,
  then broadcasts the Uno's reply back to the ESP32.
  ESP-NOW channel must match the ESP32 (channel 1).
*/
#include <ESP8266WiFi.h>
#include <espnow.h>
#include <SoftwareSerial.h>
extern "C" {
  #include <user_interface.h>
}

static const uint8_t CHANNEL = 1;
static const uint8_t BROADCAST_MAC[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
SoftwareSerial unoLink(D5, D6); // RX, TX

void onDataRecv(uint8_t *mac, uint8_t *data, uint8_t len) {
  (void)mac;
  String message;
  for (uint8_t i = 0; i < len && data[i] != 0; ++i) message += (char)data[i];

  Serial.print("[ESP-NOW RX] ");
  Serial.println(message);

  if (message.startsWith("ALCU_PING,")) {
    unoLink.println(message);
    Serial.println("[UART TX] forwarded ping to Uno");
  }
}

void setup() {
  Serial.begin(115200);
  unoLink.begin(9600);
  delay(500);
  Serial.println("\nALCU ESP8266 communications test");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  wifi_set_channel(CHANNEL);

  Serial.print("ESP8266 MAC: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != 0) {
    Serial.println("ERROR: ESP-NOW init failed");
    while (true) delay(1000);
  }

  esp_now_set_self_role(ESP_NOW_ROLE_COMBO);
  esp_now_register_recv_cb(onDataRecv);

  if (esp_now_add_peer((uint8_t *)BROADCAST_MAC,
                       ESP_NOW_ROLE_COMBO, CHANNEL, NULL, 0) != 0) {
    Serial.println("ERROR: could not add broadcast peer");
    while (true) delay(1000);
  }

  Serial.println("Ready. Waiting for ESP32 pings and Uno replies.");
}

void loop() {
  if (unoLink.available()) {
    String reply = unoLink.readStringUntil('\n');
    reply.trim();
    if (reply.length()) {
      Serial.print("[UART RX] ");
      Serial.println(reply);

      esp_now_send((uint8_t *)BROADCAST_MAC,
                   (uint8_t *)reply.c_str(),
                   reply.length() + 1);
      Serial.println("[ESP-NOW TX] broadcast Uno reply");
    }
  }
}
