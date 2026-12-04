#include "alcu_protocol.h"
#include <string.h>
namespace alcu {
namespace {
bool validDevice(uint8_t value) {
  switch (value) {
    case static_cast<uint8_t>(DeviceId::CoreEsp32):
    case static_cast<uint8_t>(DeviceId::PeripheralEsp8266):
    case static_cast<uint8_t>(DeviceId::AuxiliaryUno):
    case static_cast<uint8_t>(DeviceId::RaspberryPi):
    case static_cast<uint8_t>(DeviceId::Client):
    case static_cast<uint8_t>(DeviceId::Broadcast): return true;
    default: return false;
  }
}
}
uint16_t crc16(const uint8_t* data, size_t length) {
  if (data == nullptr && length != 0) return 0;
  uint16_t crc = 0xFFFF;
  for (size_t i=0; i<length; ++i) {
    crc ^= static_cast<uint16_t>(data[i]) << 8;
    for (uint8_t bit=0; bit<8; ++bit)
      crc = (crc & 0x8000) ? static_cast<uint16_t>((crc << 1) ^ 0x1021) : static_cast<uint16_t>(crc << 1);
  }
  return crc;
}
size_t encode(const Packet& packet, uint8_t* output, size_t outputCapacity) {
  if (!output || !validDevice(static_cast<uint8_t>(packet.source)) || !validDevice(static_cast<uint8_t>(packet.destination))) return 0;
  if (packet.source == DeviceId::Unknown || packet.payloadLength > PAYLOAD_MAX_SIZE) return 0;
  const size_t frameLength = FRAME_HEADER_SIZE + packet.payloadLength + FRAME_CRC_SIZE;
  if (frameLength > FRAME_MAX_SIZE || outputCapacity < frameLength) return 0;
  output[0]=FRAME_MAGIC_0; output[1]=FRAME_MAGIC_1; output[2]=PROTOCOL_VERSION;
  output[3]=static_cast<uint8_t>(packet.source); output[4]=static_cast<uint8_t>(packet.destination);
  output[5]=static_cast<uint8_t>(packet.type); output[6]=packet.flags;
  output[7]=static_cast<uint8_t>(packet.sequence & 0xFF); output[8]=static_cast<uint8_t>(packet.sequence >> 8);
  output[9]=packet.payloadLength;
  if (packet.payloadLength) memcpy(output+FRAME_HEADER_SIZE, packet.payload, packet.payloadLength);
  const uint16_t crc=crc16(output, FRAME_HEADER_SIZE+packet.payloadLength);
  output[frameLength-2]=static_cast<uint8_t>(crc & 0xFF); output[frameLength-1]=static_cast<uint8_t>(crc >> 8);
  return frameLength;
}
DecodeError decode(const uint8_t* input, size_t inputLength, Packet& packet) {
  if (!input) return DecodeError::NullArgument;
  if (inputLength < FRAME_HEADER_SIZE+FRAME_CRC_SIZE) return DecodeError::FrameTooShort;
  if (inputLength > FRAME_MAX_SIZE) return DecodeError::FrameTooLong;
  if (input[0]!=FRAME_MAGIC_0 || input[1]!=FRAME_MAGIC_1) return DecodeError::BadMagic;
  if (input[2]!=PROTOCOL_VERSION) return DecodeError::UnsupportedVersion;
  if (!validDevice(input[3]) || !validDevice(input[4]) || input[3]==static_cast<uint8_t>(DeviceId::Unknown)) return DecodeError::InvalidDevice;
  const uint8_t payloadLength=input[9];
  if (payloadLength>PAYLOAD_MAX_SIZE) return DecodeError::InvalidPayloadLength;
  const size_t expected=FRAME_HEADER_SIZE+payloadLength+FRAME_CRC_SIZE;
  if (inputLength!=expected) return DecodeError::LengthMismatch;
  const uint16_t received=static_cast<uint16_t>(input[inputLength-2]) | (static_cast<uint16_t>(input[inputLength-1])<<8);
  if (received!=crc16(input,inputLength-FRAME_CRC_SIZE)) return DecodeError::ChecksumMismatch;
  packet.source=static_cast<DeviceId>(input[3]); packet.destination=static_cast<DeviceId>(input[4]);
  packet.type=static_cast<MessageType>(input[5]); packet.flags=input[6];
  packet.sequence=static_cast<uint16_t>(input[7]) | (static_cast<uint16_t>(input[8])<<8);
  packet.payloadLength=payloadLength;
  if (payloadLength) memcpy(packet.payload,input+FRAME_HEADER_SIZE,payloadLength);
  return DecodeError::None;
}
}
