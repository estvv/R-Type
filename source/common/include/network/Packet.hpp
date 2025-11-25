/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Packet
*/

#pragma once

#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include "enums/OpCode.hpp"
#include "errors/Errors.hpp"

namespace network
{
    /**
     * @brief Constant Magic Byte to validate packets
     */
    constexpr uint8_t PACKET_MAGIC_BYTE = 0x42;

    /**
     * @brief Maximum size of a packet in bytes
     */
    constexpr uint16_t PACKET_MAX_SIZE = 512;

    // /**
    //  * @brief Opcode representing the type of message
    //  */
    // enum class Opcode : uint8_t
    // {
    //     NONE = 0,
    //     PING = 1,
    //     PONG = 2, // Fake opcodes for demonstration
    // };

    /**
     * @brief Strict Network Packet structure implementation
     */
    class Packet
    {
        public:
            /**
             * @brief Construct a generic empty Packet
             */
            Packet();

            /**
             * @brief Construct a Packet with a specific opcode
             * @param op The operation code
             */
            explicit Packet(enums::OpCode op);

            /**
             * @brief Serialize the packet into a byte buffer
             * @return std::vector<uint8_t> The raw bytes ready to be sent
             */
            [[nodiscard]] auto serialize(void) const -> std::vector<uint8_t>;

            /**
             * @brief Deserialize raw bytes into a Packet object
             * @param data The raw bytes received
             * @return Packet The constructed packet
             * @throws PacketError if magic byte is invalid or size mismatch
             */
            static auto deserialize(const std::vector<uint8_t> &data) -> Packet;

            // Getters
            [[nodiscard]] auto getOpcode(void) const -> enums::OpCode;
            [[nodiscard]] auto getPayload(void) const -> const std::vector<uint8_t> &;

            /**
             * @brief Append data to the payload
             * @tparam T Data type
             * @param data Data to append
             */
            template <typename T>
            auto operator<<(const T &data) -> Packet &
            {
                if (this->_payload.size() + sizeof(T) > PACKET_MAX_SIZE) {
                    throw errors::PacketError("Payload size limit exceeded (max 255 bytes).");
                }
                const auto *bytes = reinterpret_cast<const uint8_t *>(&data);
                this->_payload.insert(this->_payload.end(), bytes, std::next(bytes, sizeof(T)));
                this->_payloadSize = static_cast<uint8_t>(this->_payload.size());
                return *this;
            }

            /**
             * @brief Extract data from the payload
             * @tparam T Data type
             * @param data Reference to store the extracted data
             */
            template <typename T>
            auto operator>>(T &data) -> Packet &
            {
                if (this->_extractOffset + sizeof(T) > this->_payload.size()) {
                    throw errors::PacketError("Not enough data in payload to extract.");
                }
                std::memcpy(&data, std::next(this->_payload.data(), static_cast<std::ptrdiff_t>(this->_extractOffset)), sizeof(T));
                this->_extractOffset += sizeof(T);
                return *this;
            }

        private:
            uint8_t              _magic;
            uint8_t              _opcode;
            uint32_t             _sequenceID;
            uint16_t             _payloadSize;
            std::vector<uint8_t> _payload;

            // Helper for extraction
            size_t _extractOffset = 0;
    };
}
