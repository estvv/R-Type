/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Packet
*/

#pragma once

#include "network/Packet.hpp"

namespace game::network
{
    template <typename T>
    Packet::Packet(uint8_t op, const T &packetData, bool isReliable) :
        Packet(op, isReliable)
    {
        *this << packetData;
    }

    template <typename T>
    auto Packet::operator<<(const T &data) -> Packet &
    {
        if (this->_payload.size() + sizeof(T) > PACKET_MAX_SIZE) {
            throw engine::errors::PacketError("Payload size limit exceeded (max 1024 bytes).");
        }

        auto currentSize = this->_payload.size();
        this->_payload.resize(currentSize + sizeof(T));

        if constexpr (std::integral<T> || std::floating_point<T>) {
            T temp = data;
            if constexpr (std::endian::native == std::endian::big) {
                std::array<uint8_t, sizeof(T)> bytes{};
                std::memcpy(bytes.data(), &temp, sizeof(T));
                std::reverse(bytes.begin(), bytes.end());
                std::memcpy(&temp, bytes.data(), sizeof(T));
            }
            std::memcpy(&this->_payload[currentSize], &temp, sizeof(T));
        } else {
            std::memcpy(&this->_payload[currentSize], &data, sizeof(T));
        }

        this->_payloadSize = static_cast<uint16_t>(this->_payload.size());
        this->_originalPayloadSize = static_cast<uint16_t>(this->_payload.size());
        return *this;
    }

    template <typename T>
    auto Packet::operator>>(T &data) -> Packet &
    {
        if (this->_extractOffset + sizeof(T) > this->_payload.size()) {
            throw engine::errors::PacketError("Not enough data in payload to extract.");
        }

        if constexpr (std::integral<T> || std::floating_point<T>) {
            T temp;
            std::memcpy(&temp, std::next(this->_payload.data(), static_cast<std::ptrdiff_t>(this->_extractOffset)), sizeof(T));
            if constexpr (std::endian::native == std::endian::big) {
                std::array<uint8_t, sizeof(T)> bytes{};
                std::memcpy(bytes.data(), &temp, sizeof(T));
                std::reverse(bytes.begin(), bytes.end());
                std::memcpy(&temp, bytes.data(), sizeof(T));
            }
            data = temp;
        } else {
            std::memcpy(&data, std::next(this->_payload.data(), static_cast<std::ptrdiff_t>(this->_extractOffset)), sizeof(T));
        }

        this->_extractOffset += sizeof(T);
        return *this;
    }
}
