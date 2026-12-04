#pragma once
#ifndef ALCU_PROTOCOL_H
#define ALCU_PROTOCOL_H
#include <stddef.h>
#include <stdint.h>
namespace alcu {
static constexpr uint8_t PROTOCOL_VERSION = 1;
static constexpr uint8_t FRAME_MAGIC_0 = 0x41;
static constexpr uint8_t FRAME_MAGIC_1 = 0x4C;
static constexpr size_t FRAME_HEADER_SIZE = 10;
static constexpr size_t FRAME_CRC_SIZE = 2;
static constexpr size_t FRAME_MAX_SIZE = 250;
static constexpr size_t PAYLOAD_MAX_SIZE = FRAME_MAX_SIZE - FRAME_HEADER_SIZE - FRAME_CRC_SIZE;
enum class DeviceId : uint8_t { Unknown=0, CoreEsp32=1, PeripheralEsp8266=2, AuxiliaryUno=3, RaspberryPi=4, Client=5, Broadcast=255 };
enum class MessageType : uint8_t { Hello=1, HelloAck=2, Heartbeat=3, Command=4, State=5, Ack=6, Error=7, IrSend=8, IrLearnStart=9, IrLearnResult=10, SensorReport=11, AudioFeatures=12, Configuration=13, RebootRequest=14 };
enum PacketFlag : uint8_t { AckRequired=0x01, IsAck=0x02, IsError=0x04, IsRetry=0x08 };
enum class DecodeError : uint8_t { None=0, NullArgument, FrameTooShort, FrameTooLong, BadMagic, UnsupportedVersion, InvalidPayloadLength, LengthMismatch, ChecksumMismatch, InvalidDevice };
struct Packet { DeviceId source=DeviceId::Unknown; DeviceId destination=DeviceId::Unknown; MessageType type=MessageType::Error; uint8_t flags=0; uint16_t sequence=0; uint8_t payloadLength=0; uint8_t payload[PAYLOAD_MAX_SIZE]={}; };
uint16_t crc16(const uint8_t* data, size_t length);
size_t encode(const Packet& packet, uint8_t* output, size_t outputCapacity);
DecodeError decode(const uint8_t* input, size_t inputLength, Packet& packet);
}
#endif
