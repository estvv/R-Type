/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Packet
*/

#include "network/Packet.hpp"

namespace network
{
    Packet::Packet() :
        _magic(PACKET_MAGIC_BYTE), _opcode(static_cast<uint8_t>(enums::OpCode::NONE)), _sequenceID(0), _payloadSize(0), _extractOffset(0)
    {
    }

    Packet::Packet(enums::OpCode op) :
        _magic(PACKET_MAGIC_BYTE), _opcode(static_cast<uint8_t>(op)), _sequenceID(0), _payloadSize(0), _extractOffset(0)
    {
    }

    auto Packet::serialize(void) const -> std::vector<uint8_t>
    {
        std::vector<uint8_t> buffer;
        buffer.reserve(4 + this->_payload.size());

        buffer.push_back(this->_magic);
        buffer.push_back(this->_opcode);
        buffer.push_back(static_cast<uint8_t>(this->_payloadSize & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_payloadSize >> 8) & 0xFF));
        buffer.insert(buffer.end(), this->_payload.begin(), this->_payload.end());

        return buffer;
    }

    auto Packet::deserialize(const std::vector<uint8_t> &data) -> Packet
    {
        if (data.size() < 4) {
            throw errors::PacketError("Packet too small to contain header.");
        }

        uint8_t magic = data[0];

        if (magic != PACKET_MAGIC_BYTE) {
            throw errors::PacketError("Invalid Magic Byte.");
        }

        uint8_t  opcode = data[1];
        uint16_t size   = data[2] | (static_cast<uint16_t>(data[3]) << 8);

        if (data.size() - 4 != size) {
            throw errors::PacketError("Payload size mismatch.");
        }

        Packet packet;

        packet._magic       = magic;
        packet._opcode      = opcode;
        packet._payloadSize = size;
        packet._payload.assign(data.begin() + 4, data.end());

        return packet;
    }

    auto Packet::getOpcode(void) const -> enums::OpCode
    {
        return static_cast<enums::OpCode>(this->_opcode);
    }

    auto Packet::getPayload(void) const -> const std::vector<uint8_t> &
    {
        return this->_payload;
    }
}
