/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Packet
*/

#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <concepts>
#include <cstdint>
#include <cstring>
#include <lz4.h>
#include <string>
#include <vector>

#include "errors/Errors.hpp"

namespace game::network
{
    /**
     * @brief Constant Magic Byte to validate packets
     */
    constexpr uint32_t PACKET_MAGIC_BYTE = 0xCAFEBABE;

    /**
     * @brief Maximum size of a packet in bytes
     */
    constexpr uint16_t PACKET_MAX_SIZE = 1024;

    /**
     * @brief Offset to the payload size field in the packet header
     */
    constexpr std::size_t PACKET_PAYLOAD_SIZE_OFFSET = sizeof(uint32_t) + // Magic
                                                       sizeof(uint8_t) +  // Opcode
                                                       sizeof(uint32_t) + // SequenceId
                                                       sizeof(uint32_t) + // AckId
                                                       sizeof(uint32_t) + // AckBitfield
                                                       sizeof(uint8_t);   // Reliable

    /**
     * @brief Offset to the original payload size field in the packet header
     */
    constexpr std::size_t PACKET_ORIGINAL_SIZE_OFFSET = PACKET_PAYLOAD_SIZE_OFFSET + sizeof(uint16_t); // PayloadSize

    /**
     * @brief Size of the packet header in bytes
     */
    constexpr std::size_t PACKET_HEADER_SIZE = PACKET_ORIGINAL_SIZE_OFFSET + sizeof(uint16_t); // OriginalPayloadSize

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
             * @param isReliable Whether the packet is reliable (default: false)
             */
            explicit Packet(uint8_t op, bool isReliable = false);

            /**
             * @brief Construct a Packet with a specific opcode and data
             * @tparam T Data type
             * @param op The operation code
             * @param packetData The data to include in the packet
             * @param isReliable Whether the packet is reliable (default: false)
             */
            template <typename T>
            Packet(uint8_t op, const T &packetData, bool isReliable = false);

            /**
             * @brief Serialize the packet into a byte buffer
             * @return std::vector<uint8_t> The raw bytes ready to be sent
             */
            auto serialize(void) const -> std::vector<uint8_t>;

            /**
             * @brief Deserialize raw bytes into a Packet object
             * @param data The raw bytes received
             * @return Packet The constructed packet
             * @throws PacketError if magic byte is invalid or size mismatch
             */
            static auto deserialize(const std::vector<uint8_t> &data) -> Packet;

            /**
             * @brief Get the Opcode object
             *
             * @return uint8_t The operation code of the packet
             */
            auto getOpcode(void) const -> uint8_t;

            /**
             * @brief Get the Payload object
             *
             * @return const std::vector<uint8_t>& The payload data of the packet
             */
            auto getPayload(void) const -> const std::vector<uint8_t> &;

            /**
             * @brief Append data to the payload
             *
             * @tparam T Data type
             * @param data Data to append
             * @return Packet& Reference to the modified Packet
             */
            template <typename T>
            auto operator<<(const T &data) -> Packet &;

            /**
             * @brief Extract data from the payload
             * @tparam T Data type
             * @param data Reference to store the extracted data
             */
            template <typename T>
            auto operator>>(T &data) -> Packet &;

            /**
             * @brief Extract std::string from the payload
             *
             * @param data Reference to store the extracted string
             */
            auto operator>>(std::string &data) -> Packet &;

            /**
             * @brief Append std::string to the payload
             *
             * @param data The string to append
             */
            auto operator<<(const std::string &data) -> Packet &;

            /**
             * @brief Append std::string to the payload
             *
             * @param data The string to append
             */
            auto operator<<(std::string &data) -> Packet &;

            /**
             * @brief Append raw data to the payload
             *
             * @param data The raw data to append
             */
            auto appendPayload(const std::vector<uint8_t> &data) -> Packet &;

            /**
             * @brief Get the Sequence Id object
             *
             * @return uint32_t The sequence ID
             */
            auto getSequenceId(void) const -> uint32_t;

            /**
             * @brief Set the Sequence Id object
             *
             * @param sequenceId The sequence ID
             */
            auto setSequenceId(uint32_t sequenceId) -> void;

            /**
             * @brief Get the Ack Id object
             *
             * @return uint32_t The ack ID
             */
            auto getAckId(void) const -> uint32_t;

            /**
             * @brief Set the Ack Id object
             *
             * @param ackId The ack ID
             */
            auto setAckId(uint32_t ackId) -> void;

            /**
             * @brief Get the Ack Bitfield object
             *
             * @return uint32_t The ack bitfield
             */
            auto getAckBitfield(void) const -> uint32_t;

            /**
             * @brief Set the Ack Bitfield object
             *
             * @param ackBitfield The ack bitfield
             */
            auto setAckBitfield(uint32_t ackBitfield) -> void;

            /**
             * @brief Check if the packet is reliable
             *
             * @return true if the packet is reliable, false otherwise
             */
            auto isReliable(void) const -> bool;

            /**
             * @brief Set the reliability of the packet
             *
             * @param isReliable true to make the packet reliable, false otherwise
             */
            auto setReliable(bool isReliable) -> void;

        private:
            /**
             * @brief Magic byte to identify valid packets
             */
            uint32_t _magic;

            /**
             * @brief Operation code of the packet
             */
            uint8_t _opcode;

            /**
             * @brief Sequence ID for ordering packets
             */
            uint32_t _sequenceId;

            /**
             * @brief Acknowledgment ID for reliable delivery
             */
            uint32_t _ackId;

            /**
             * @brief Bitfield for redundant acknowledgments (last 32 packets)
             */
            uint32_t _ackBitfield;

            /**
             * @brief Flag to determine if the packet is reliable
             */
            bool _isReliable;

            /**
             * @brief Size of the payload
             */
            uint16_t _payloadSize;

            /**
             * @brief Original size of the payload
             */
            uint16_t _originalPayloadSize;

            /**
             * @brief Payload data
             */
            std::vector<uint8_t> _payload;

            /**
             * @brief Offset for data extraction
             */
            std::size_t _extractOffset;
    };
}

#include "network/Packet.tpp"
