/*
** EPITECH PROJECT, 2026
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
            throw engine::errors::PacketError("Payload size limit exceeded (max 255 bytes).");
        }
        auto currentSize = this->_payload.size();
        this->_payload.resize(currentSize + sizeof(T));
        std::memcpy(&this->_payload[currentSize], &data, sizeof(T));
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
        std::memcpy(&data, std::next(this->_payload.data(), static_cast<std::ptrdiff_t>(this->_extractOffset)), sizeof(T));
        this->_extractOffset += sizeof(T);
        return *this;
    }
}
