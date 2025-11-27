/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkData
*/

#include "network/NetworkData.hpp"

namespace network
{
    NetworkData::NetworkData(const Packet &packet, const Endpoint &endpoint) :
        packet(packet), endpoint(endpoint)
    {
    }

    auto NetworkData::getPacket(void) const -> const Packet &
    {
        return this->packet;
    }

    auto NetworkData::getEndpoint(void) const -> const Endpoint &
    {
        return this->endpoint;
    }

    auto NetworkData::setPacket(const Packet &packet) -> void
    {
        this->packet = packet;
    }

    auto NetworkData::setEndpoint(const Endpoint &endpoint) -> void
    {
        this->endpoint = endpoint;
    }
}
