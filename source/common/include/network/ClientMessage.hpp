/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** ClientMessage
*/

#pragma once

#include "network/Packet.hpp"
#include "network/Endpoint.hpp"

namespace network
{
    class ClientMessage
    {
        public:
            ClientMessage(const Packet &packet, const Endpoint &endpoint);
            ~ClientMessage(void) = default;

            auto getPacket(void) const -> const Packet &;
            auto getEndpoint(void) const -> const Endpoint &;

            auto setPacket(const Packet &packet) -> void;
            auto setEndpoint(const Endpoint &endpoint) -> void;

        private:
            Packet   packet;
            Endpoint endpoint;
    };
}
