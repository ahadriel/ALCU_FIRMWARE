/*
  ALCU basic communications test — ESP32-WROOM-32
  Target: Arduino-ESP32 core 3.x
  Sends ESP-NOW broadcast pings and listens for replies.
  Standalone test firmware: uploading it replaces WLED.
*/
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <cstring>

static const uint8_t CHANNEL = 1;
static uint32_t sequenceNumber = 0;
static uint32_t lastSend = 0;
static const uint8_t BROADCAST_MAC[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

void onDataRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  (void)info;
  Serial.print("[ESP-NOW RX] ");
  for (int i = 0; i < len; ++i) Serial.write(data[i]);
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\nALCU ESP32 communications test");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_channel(CHANNEL, WIFI_SECOND_CHAN_NONE);

  Serial.print("ESP32 MAC: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("ERROR: ESP-NOW init failed");
    while (true) delay(1000);
  }

  esp_now_register_recv_cb(onDataRecv);

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, BROADCAST_MAC, 6);
  peer.channel = CHANNEL;
  peer.encrypt = false;
  if (esp_now_add_peer(&peer) != ESP_OK) {
    Serial.println("ERROR: could not add broadcast peer");
    while (true) delay(1000);
  }

  Serial.println("Ready. Broadcasting a ping every 2 seconds.");
}

void loop() {
  if (millis() - lastSend >= 2000) {
    lastSend = millis();
    char message[32];
    snprintf(message, sizeof(message), "ALCU_PING,%lu",
             (unsigned long)++sequenceNumber);
    esp_err_t result = esp_now_send(BROADCAST_MAC,
                                    (const uint8_t *)message,
                                    strlen(message) + 1);
    Serial.printf("[ESP-NOW TX] %s : %s\n", message,
                  result == ESP_OK ? "queued" : "send error");
  }
}
