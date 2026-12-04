# ALCU Communications Smoke Tests

Standalone diagnostics for the ESP32-WROOM-32, ESP8266 NodeMCU, Arduino Uno, and Raspberry Pi.

## Test topology

```
ESP32 -- ESP-NOW broadcast --> ESP8266 -- UART --> Arduino Uno
ESP32 <-- ESP-NOW broadcast -- ESP8266 <-- UART -- Arduino Uno

Raspberry Pi -- HTTP GET /json/info --> ESP32 running WLED
```

## Safety and wiring

- Use a common GND between the ESP8266 and Uno.
- Uno D11 TX is 5 V logic. Connect it to ESP8266 D5 RX only through a suitable voltage divider or level shifter. Never connect 5 V directly to an ESP8266 GPIO.
- ESP8266 D6 TX (3.3 V) can connect to Uno D10 RX.
- Both ESP-NOW sketches use channel 1.
- Keep relay contacts and household mains disconnected. Do not connect LED strips for this communications-only test.

## Upload order

1. Upload `uno/ALCU_UNO_Test.ino` to the Uno.
2. Upload `esp8266/ALCU_ESP8266_Test.ino` to the NodeMCU.
3. Upload `esp32/ALCU_ESP32_Test.ino` to the ESP32.
4. Open serial monitors: ESP32 and ESP8266 at 115200 baud; Uno at 9600 baud.
5. Expected flow: ESP32 broadcasts `ALCU_PING,n`; ESP8266 forwards it to Uno; Uno replies `UNO_ACK,n`; ESP8266 broadcasts the reply; ESP32 logs the reply.

## Raspberry Pi check

With the ESP32's existing WLED firmware running and reachable on the network:

```bash
python3 raspberry-pi/alcu_network_check.py http://ESP32_IP
```

The script checks the WLED `/json/info` endpoint using only Python's standard library.

## Important firmware warning

The ESP32 sketch is a standalone diagnostic, not the WLED/ALCU firmware. Uploading it replaces the firmware currently on the ESP32. Do not flash it unless you are prepared to restore WLED afterwards. The ESP32 sketch targets Arduino-ESP32 core 3.x; the ESP8266 sketch requires the ESP8266 Arduino core with ESP-NOW support.

These are initial smoke-test sketches and have not been hardware-validated.
