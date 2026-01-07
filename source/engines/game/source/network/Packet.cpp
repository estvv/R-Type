/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Packet
*/

#include "network/Packet.hpp"

namespace game::network
{
    Packet::Packet() :
        _magic(PACKET_MAGIC_BYTE), _opcode(0), /* _sequenceID(0), */ _payloadSize(0), _extractOffset(0)
    {
    }

    Packet::Packet(uint8_t op) :
        _magic(PACKET_MAGIC_BYTE), _opcode(op), /* _sequenceID(0), */ _payloadSize(0), _extractOffset(0)
    {
    }

    auto Packet::serialize(void) const -> std::vector<uint8_t>
    {
        std::vector<uint8_t> buffer;
        buffer.reserve(7 + this->_payload.size()); // Header is now 4 (magic) + 1 (op) + 2 (size) = 7 bytes

        // Serialize Magic (uint32_t) - Little Endian
        buffer.push_back(static_cast<uint8_t>(this->_magic & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_magic >> 8) & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_magic >> 16) & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_magic >> 24) & 0xFF));

        buffer.push_back(this->_opcode);
        buffer.push_back(static_cast<uint8_t>(this->_payloadSize & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_payloadSize >> 8) & 0xFF));
        buffer.insert(buffer.end(), this->_payload.begin(), this->_payload.end());

        return buffer;
    }

    auto Packet::deserialize(const std::vector<uint8_t> &data) -> Packet
    {
        if (data.size() < 7) {
            throw engine::errors::PacketError("Packet too small to contain header.");
        }

        uint32_t magic = data[0] | (static_cast<uint32_t>(data[1]) << 8) | (static_cast<uint32_t>(data[2]) << 16) | (static_cast<uint32_t>(data[3]) << 24);

        if (magic != PACKET_MAGIC_BYTE) {
            throw engine::errors::PacketError("Invalid Magic Byte.");
        }

        uint8_t opcode = data[4];
        uint16_t size = data[5] | (static_cast<uint16_t>(data[6]) << 8);

        if (data.size() - 7 != size) {
            throw engine::errors::PacketError("Payload size mismatch.");
        }

        Packet packet;

        packet._magic = magic;
        packet._opcode = opcode;
        packet._payloadSize = size;
        packet._payload.assign(data.begin() + 7, data.end());

        return packet;
    }

    auto Packet::getOpcode(void) const -> uint8_t
    {
        return static_cast<uint8_t>(this->_opcode);
    }

    auto Packet::getPayload(void) const -> const std::vector<uint8_t> &
    {
        return this->_payload;
    }

    auto Packet::operator>>(std::string &data) -> Packet &
    {
        uint32_t strLength = 0;
        *this >> strLength;

        if (this->_extractOffset + strLength > this->_payload.size()) {
            throw engine::errors::PacketError("Not enough data to extract string.");
        }

        auto beginIt = this->_payload.begin() + static_cast<std::ptrdiff_t>(this->_extractOffset);
        auto endIt = beginIt + strLength;

        data.assign(beginIt, endIt);

        this->_extractOffset += strLength;

        return *this;
    }

    auto Packet::operator<<(const std::string &data) -> Packet &
    {
        auto len = static_cast<uint32_t>(data.size());
        *this << len;

        this->_payload.insert(this->_payload.end(), data.begin(), data.end());

        this->_payloadSize = static_cast<uint16_t>(this->_payload.size());

        return *this;
    }

    auto Packet::operator<<(std::string &data) -> Packet &
    {
        auto len = static_cast<uint32_t>(data.size());
        *this << len;

        this->_payload.insert(this->_payload.end(), data.begin(), data.end());

        this->_payloadSize = static_cast<uint16_t>(this->_payload.size());

        return *this;
    }
}
