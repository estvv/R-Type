/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Packet
*/

#include "network/Packet.hpp"
#include "logger/Logger.hpp"

namespace game::network
{
    Packet::Packet() :
        _magic(PACKET_MAGIC_BYTE), _opcode(0), _sequenceId(0), _ackId(0), _ackBitfield(0), _isReliable(false), _payloadSize(0), _originalPayloadSize(0), _extractOffset(0)
    {
    }

    Packet::Packet(uint8_t op, bool isReliable) :
        _magic(PACKET_MAGIC_BYTE), _opcode(op), _sequenceId(0), _ackId(0), _ackBitfield(0), _isReliable(isReliable), _payloadSize(0), _originalPayloadSize(0), _extractOffset(0)
    {
    }

    auto Packet::serialize(void) const -> std::vector<uint8_t>
    {
        std::vector<uint8_t> buffer;
        // Header: Magic (4) + Opcode (1) + Seq (4) + Ack (4) + AckBitfield (4) + Reliable (1) + Payload Size (2) + Original Size (2) = 22 bytes
        buffer.reserve(sizeof(this->_magic) + sizeof(this->_opcode) + sizeof(this->_sequenceId) + sizeof(this->_ackId) + sizeof(this->_ackBitfield) + sizeof(this->_isReliable) +
                       sizeof(this->_payloadSize) + sizeof(this->_originalPayloadSize) + this->_payload.size());

        // Serialize Magic (uint32_t) - Little Endian
        buffer.push_back(static_cast<uint8_t>(this->_magic & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_magic >> 8) & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_magic >> 16) & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_magic >> 24) & 0xFF));

        buffer.push_back(this->_opcode);

        // Serialize Sequence ID (uint32_t) - Little Endian
        buffer.push_back(static_cast<uint8_t>(this->_sequenceId & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_sequenceId >> 8) & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_sequenceId >> 16) & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_sequenceId >> 24) & 0xFF));

        // Serialize Ack ID (uint32_t) - Little Endian
        buffer.push_back(static_cast<uint8_t>(this->_ackId & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_ackId >> 8) & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_ackId >> 16) & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_ackId >> 24) & 0xFF));

        // Serialize Ack Bitfield (uint32_t) - Little Endian
        buffer.push_back(static_cast<uint8_t>(this->_ackBitfield & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_ackBitfield >> 8) & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_ackBitfield >> 16) & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_ackBitfield >> 24) & 0xFF));

        // Serialize Reliable (bool)
        buffer.push_back(this->_isReliable ? 1 : 0);

        std::vector<uint8_t> compressed_payload;
        compressed_payload.resize(LZ4_compressBound(static_cast<int>(this->_payload.size())));
        const void *source_ptr = this->_payload.data();
        void *dest_ptr = compressed_payload.data();
        int compressed_size =
            LZ4_compress_default(static_cast<const char *>(source_ptr), static_cast<char *>(dest_ptr), static_cast<int>(this->_payload.size()), static_cast<int>(compressed_payload.size()));

        if (compressed_size > 0 && compressed_size < static_cast<int>(this->_payload.size())) {
            compressed_payload.resize(compressed_size);
            buffer.push_back(static_cast<uint8_t>(compressed_payload.size() & 0xFF));
            buffer.push_back(static_cast<uint8_t>((compressed_payload.size() >> 8) & 0xFF));
            buffer.push_back(static_cast<uint8_t>(this->_payload.size() & 0xFF));
            buffer.push_back(static_cast<uint8_t>((this->_payload.size() >> 8) & 0xFF));
            buffer.insert(buffer.end(), compressed_payload.begin(), compressed_payload.end());

            engine::logger::Logger::debug("Packet Compressed [Seq: " + std::to_string(this->_sequenceId) + ", Ack: " + std::to_string(this->_ackId) + "]: " + std::to_string(this->_payload.size()) +
                                          " -> " + std::to_string(compressed_payload.size()));
        } else {
            buffer.push_back(static_cast<uint8_t>(this->_payload.size() & 0xFF));
            buffer.push_back(static_cast<uint8_t>((this->_payload.size() >> 8) & 0xFF));
            buffer.push_back(static_cast<uint8_t>(this->_payload.size() & 0xFF));
            buffer.push_back(static_cast<uint8_t>((this->_payload.size() >> 8) & 0xFF));
            buffer.insert(buffer.end(), this->_payload.begin(), this->_payload.end());

            if (compressed_size <= 0) {
                engine::logger::Logger::debug("Packet Uncompressed (Compression failed) [Seq: " + std::to_string(this->_sequenceId) + ", Ack: " + std::to_string(this->_ackId) +
                                              "]: " + std::to_string(this->_payload.size()));
            } else {
                engine::logger::Logger::debug("Packet Uncompressed (Inefficient) [Seq: " + std::to_string(this->_sequenceId) + ", Ack: " + std::to_string(this->_ackId) +
                                              "]: " + std::to_string(this->_payload.size()) + " vs " + std::to_string(compressed_size));
            }
        }

        return buffer;
    }

    auto Packet::deserialize(const std::vector<uint8_t> &data) -> Packet
    {
        if (data.size() < 22) {
            throw engine::errors::PacketError("Packet too small to contain header.");
        }

        uint32_t magic = data[0] | (static_cast<uint32_t>(data[1]) << 8) | (static_cast<uint32_t>(data[2]) << 16) | (static_cast<uint32_t>(data[3]) << 24);

        if (magic != PACKET_MAGIC_BYTE) {
            throw engine::errors::PacketError("Invalid Magic Byte.");
        }

        uint8_t opcode = data[4];
        uint32_t sequenceId = data[5] | (static_cast<uint32_t>(data[6]) << 8) | (static_cast<uint32_t>(data[7]) << 16) | (static_cast<uint32_t>(data[8]) << 24);
        uint32_t ackId = data[9] | (static_cast<uint32_t>(data[10]) << 8) | (static_cast<uint32_t>(data[11]) << 16) | (static_cast<uint32_t>(data[12]) << 24);
        uint32_t ackBitfield = data[13] | (static_cast<uint32_t>(data[14]) << 8) | (static_cast<uint32_t>(data[15]) << 16) | (static_cast<uint32_t>(data[16]) << 24);
        bool isReliable = data[17] != 0;

        uint16_t size = data[18] | (static_cast<uint16_t>(data[19]) << 8);
        uint16_t originalSize = data[20] | (static_cast<uint16_t>(data[21]) << 8);

        if (data.size() - 22 != size) {
            throw engine::errors::PacketError("Payload size mismatch.");
        }

        Packet packet;

        packet._magic = magic;
        packet._opcode = opcode;
        packet._sequenceId = sequenceId;
        packet._ackId = ackId;
        packet._ackBitfield = ackBitfield;
        packet._isReliable = isReliable;
        packet._payloadSize = size;
        packet._originalPayloadSize = originalSize;

        if (size < originalSize) {
            std::vector<uint8_t> decompressed_payload;
            decompressed_payload.resize(originalSize);
            const void *source_ptr = &data[22];
            void *dest_ptr = decompressed_payload.data();
            int decompressed_size = LZ4_decompress_safe(static_cast<const char *>(source_ptr), static_cast<char *>(dest_ptr), static_cast<int>(size), static_cast<int>(originalSize));
            if (decompressed_size < 0) {
                throw engine::errors::PacketError("Decompression failed.");
            }
            if (decompressed_size != originalSize) {
                throw engine::errors::PacketError("Decompressed size mismatch.");
            }
            packet._payload.assign(decompressed_payload.begin(), decompressed_payload.end());
            packet._payloadSize = originalSize;

            engine::logger::Logger::debug("Packet Decompressed [Seq: " + std::to_string(packet._sequenceId) + ", Ack: " + std::to_string(packet._ackId) + "]: " + std::to_string(size) + " -> " +
                                          std::to_string(originalSize));
        } else {
            packet._payload.assign(data.begin() + 22, data.end());
            engine::logger::Logger::debug("Packet Received (Uncompressed) [Seq: " + std::to_string(packet._sequenceId) + ", Ack: " + std::to_string(packet._ackId) + "]: " + std::to_string(size));
        }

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

    auto Packet::getSequenceId(void) const -> uint32_t
    {
        return this->_sequenceId;
    }

    auto Packet::setSequenceId(uint32_t sequenceId) -> void
    {
        this->_sequenceId = sequenceId;
    }

    auto Packet::getAckId(void) const -> uint32_t
    {
        return this->_ackId;
    }

    auto Packet::setAckId(uint32_t ackId) -> void
    {
        this->_ackId = ackId;
    }

    auto Packet::getAckBitfield(void) const -> uint32_t
    {
        return this->_ackBitfield;
    }

    auto Packet::setAckBitfield(uint32_t ackBitfield) -> void
    {
        this->_ackBitfield = ackBitfield;
    }

    auto Packet::isReliable(void) const -> bool
    {
        return this->_isReliable;
    }

    auto Packet::setReliable(bool isReliable) -> void
    {
        this->_isReliable = isReliable;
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
        this->_originalPayloadSize = static_cast<uint16_t>(this->_payload.size());

        return *this;
    }

    auto Packet::operator<<(std::string &data) -> Packet &
    {
        auto len = static_cast<uint32_t>(data.size());
        *this << len;

        this->_payload.insert(this->_payload.end(), data.begin(), data.end());

        this->_payloadSize = static_cast<uint16_t>(this->_payload.size());
        this->_originalPayloadSize = static_cast<uint16_t>(this->_payload.size());

        return *this;
    }
}
