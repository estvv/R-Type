/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkData
*/

#include "network/NetworkData.hpp"

namespace game::network
{
    NetworkData::NetworkData(const Packet &packet, const Endpoint &endpoint) :
        _packet(packet), _endpoint(endpoint)
    {
    }

    NetworkData::NetworkData(const Endpoint &endpoint, const Packet &packet) :
        _packet(packet), _endpoint(endpoint)
    {
    }

    auto NetworkData::getPacket(void) const -> const Packet &
    {
        return this->_packet;
    }

    auto NetworkData::getPacket(void) -> Packet &
    {
        return this->_packet;
    }

    auto NetworkData::getEndpoint(void) const -> const Endpoint &
    {
        return this->_endpoint;
    }

    auto NetworkData::setPacket(const Packet &packet) -> void
    {
        this->_packet = packet;
    }

    auto NetworkData::setEndpoint(const Endpoint &endpoint) -> void
    {
        this->_endpoint = endpoint;
    }
}
