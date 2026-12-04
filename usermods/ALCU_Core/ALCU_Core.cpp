#include "wled.h"
#include "alcu_protocol.h"

#if defined(ESP32)
class ALCUCore : public Usermod {
private:
  static void sendSystemStatus(AsyncWebServerRequest* request) {
    StaticJsonDocument<384> doc;
    doc["product"] = "ALCU";
    doc["firmware"] = "ALCU-WLED";
    doc["apiVersion"] = 1;
    doc["protocolVersion"] = alcu::PROTOCOL_VERSION;
    doc["device"] = "ESP32-ALCU-CORE";
    doc["uptimeMs"] = millis();
    doc["freeHeapBytes"] = ESP.getFreeHeap();
    doc["wifiConnected"] = WiFi.status() == WL_CONNECTED;
    String body;
    serializeJson(doc, body);
    request->send(200, "application/json", body);
  }

  static void sendSystemInformation(AsyncWebServerRequest* request) {
    StaticJsonDocument<384> doc;
    doc["product"] = "ALCU";
    doc["firmwareFamily"] = "WLED fork";
    doc["apiBase"] = "/api/v1";
    doc["apiVersion"] = 1;
    doc["protocolVersion"] = alcu::PROTOCOL_VERSION;
    doc["target"] = "ESP32-WROOM-32";
    doc["featureState"] = "under-development";
    String body;
    serializeJson(doc, body);
    request->send(200, "application/json", body);
  }

public:
  void setup() override {
    server.on("/api/v1/system/status", HTTP_GET, sendSystemStatus);
    server.on("/api/v1/system/information", HTTP_GET, sendSystemInformation);
  }

  void loop() override {
    // The control, transport and zone managers are added in their own modules.
  }
};

static ALCUCore alcuCore;
REGISTER_USERMOD(alcuCore);
#endif
