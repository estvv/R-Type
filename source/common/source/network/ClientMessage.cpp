/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** ClientMessage
*/

#include "network/ClientMessage.hpp"

namespace network
{
    ClientMessage::ClientMessage(const Packet &packet, const Endpoint &endpoint) :
        packet(packet), endpoint(endpoint)
    {
    }

    auto ClientMessage::getPacket(void) const -> const Packet &
    {
        return this->packet;
    }

    auto ClientMessage::getEndpoint(void) const -> const Endpoint &
    {
        return this->endpoint;
    }

    auto ClientMessage::setPacket(const Packet &packet) -> void
    {
        this->packet = packet;
    }

    auto ClientMessage::setEndpoint(const Endpoint &endpoint) -> void
    {
        this->endpoint = endpoint;
    }
}
