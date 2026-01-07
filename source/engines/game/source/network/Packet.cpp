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
        _magic(PACKET_MAGIC_BYTE), _opcode(0), _payloadSize(0), _originalPayloadSize(0), _extractOffset(0)
    {
    }

    Packet::Packet(uint8_t op) :
        _magic(PACKET_MAGIC_BYTE), _opcode(op), _payloadSize(0), _originalPayloadSize(0), _extractOffset(0)
    {
    }

    auto Packet::serialize(void) const -> std::vector<uint8_t>
    {
        std::vector<uint8_t> buffer;
        // Header: Magic (4) + Opcode (1) + Payload Size (2) + Original Size (2) = 9 bytes
        buffer.reserve(sizeof(this->_magic) + sizeof(this->_opcode) + sizeof(this->_payloadSize) + sizeof(this->_originalPayloadSize) + this->_payload.size());

        // Serialize Magic (uint32_t) - Little Endian
        buffer.push_back(static_cast<uint8_t>(this->_magic & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_magic >> 8) & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_magic >> 16) & 0xFF));
        buffer.push_back(static_cast<uint8_t>((this->_magic >> 24) & 0xFF));

        buffer.push_back(this->_opcode);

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

            engine::logger::Logger::debug("Packet Compressed: " + std::to_string(this->_payload.size()) + " -> " + std::to_string(compressed_payload.size()));
        } else {
            buffer.push_back(static_cast<uint8_t>(this->_payload.size() & 0xFF));
            buffer.push_back(static_cast<uint8_t>((this->_payload.size() >> 8) & 0xFF));
            buffer.push_back(static_cast<uint8_t>(this->_payload.size() & 0xFF));
            buffer.push_back(static_cast<uint8_t>((this->_payload.size() >> 8) & 0xFF));
            buffer.insert(buffer.end(), this->_payload.begin(), this->_payload.end());

            if (compressed_size <= 0) {
                engine::logger::Logger::debug("Packet Uncompressed (Compression failed): " + std::to_string(this->_payload.size()));
            } else {
                engine::logger::Logger::debug("Packet Uncompressed (Inefficient): " + std::to_string(this->_payload.size()) + " vs " + std::to_string(compressed_size));
            }
        }

        return buffer;
    }

    auto Packet::deserialize(const std::vector<uint8_t> &data) -> Packet
    {
        if (data.size() < 9) {
            throw engine::errors::PacketError("Packet too small to contain header.");
        }

        uint32_t magic = data[0] | (static_cast<uint32_t>(data[1]) << 8) | (static_cast<uint32_t>(data[2]) << 16) | (static_cast<uint32_t>(data[3]) << 24);

        if (magic != PACKET_MAGIC_BYTE) {
            throw engine::errors::PacketError("Invalid Magic Byte.");
        }

        uint8_t opcode = data[4];
        uint16_t size = data[5] | (static_cast<uint16_t>(data[6]) << 8);
        uint16_t originalSize = data[7] | (static_cast<uint16_t>(data[8]) << 8);

        if (data.size() - 9 != size) {
            throw engine::errors::PacketError("Payload size mismatch.");
        }

        Packet packet;

        packet._magic = magic;
        packet._opcode = opcode;
        packet._payloadSize = size;
        packet._originalPayloadSize = originalSize;

        if (size < originalSize) {
            std::vector<uint8_t> decompressed_payload;
            decompressed_payload.resize(originalSize);
            const void *source_ptr = &data[9];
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

            engine::logger::Logger::debug("Packet Decompressed: " + std::to_string(size) + " -> " + std::to_string(originalSize));
        } else {
            packet._payload.assign(data.begin() + 9, data.end());
            engine::logger::Logger::debug("Packet Received (Uncompressed): " + std::to_string(size));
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
