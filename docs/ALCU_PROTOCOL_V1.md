# ALCU Device Protocol — Version 1

Status: Initial implementation contract. Shared by the ESP32 ALCU Core, ESP8266 Peripheral and future auxiliary bridges.

## Frame layout

All multi-byte integers are little-endian. The maximum frame is 250 bytes, matching the ESP-NOW payload limit.

| Offset | Size | Field |
|---:|---:|---|
| 0 | 1 | Magic A, 0x41 |
| 1 | 1 | Magic L, 0x4C |
| 2 | 1 | Protocol version |
| 3 | 1 | Source device |
| 4 | 1 | Destination device |
| 5 | 1 | Message type |
| 6 | 1 | Flags |
| 7 | 2 | Sequence number |
| 9 | 1 | Payload length |
| 10 | 0–238 | Payload |
| 10 + payload length | 2 | CRC-16/CCITT-FALSE |

CRC covers the header and payload, excluding the CRC bytes. It detects accidental corruption; it is not encryption or authentication.

## Device identifiers

| Value | Device |
|---:|---|
| 1 | ESP32 ALCU Core |
| 2 | ESP8266 ALCU Peripheral |
| 3 | Arduino Uno auxiliary controller |
| 4 | Raspberry Pi coordinator |
| 5 | ALCU Client |
| 255 | Broadcast |

## Message types

| Value | Type | Purpose |
|---:|---|---|
| 1 | HELLO | Announce identity and protocol version |
| 2 | HELLO_ACK | Confirm peer compatibility |
| 3 | HEARTBEAT | Liveness and health |
| 4 | COMMAND | Typed control command |
| 5 | STATE | State and telemetry update |
| 6 | ACK | Acknowledge a sequence number |
| 7 | ERROR | Report rejected or failed operation |
| 8 | IR_SEND | Request IR transmission from peripheral |
| 9 | IR_LEARN_START | Begin IR learning |
| 10 | IR_LEARN_RESULT | Return a learned IR code |
| 11 | SENSOR_REPORT | Auxiliary sensor reading |
| 12 | AUDIO_FEATURES | Network-delivered audio analysis |
| 13 | CONFIGURATION | Versioned configuration exchange |
| 14 | REBOOT_REQUEST | Controlled restart request |

## Flags

- 0x01: acknowledgement required
- 0x02: acknowledgement packet
- 0x04: error response
- 0x08: retransmission

## Reliability rules

1. Sequence numbers increment per sender and wrap naturally at 16 bits.
2. Receivers validate magic, version, source/destination, exact frame length and CRC before dispatch.
3. Receivers ignore packets addressed to another device.
4. State-changing commands request an ACK; duplicate commands must not be applied twice.
5. ACKs identify the original sequence number.
6. Heartbeats are diagnostic only and must never block local lighting operation.
7. ESP-NOW callbacks must not perform filesystem writes, long calculations or LED rendering. They should copy validated data into a bounded queue for processing in the main loop.
8. CRC is error detection only. Authenticated peer pairing/encryption and command authorization remain required before deployment beyond a trusted local network.

## Implementation boundary

The lib/alcu_protocol library currently provides frame encoding, decoding and CRC validation. Transport, queues, command semantics, pairing and application features are separate layers and are not yet implemented by this library.
