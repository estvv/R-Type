/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkData
*/

#pragma once

#include "network/Endpoint.hpp"
#include "network/Packet.hpp"

namespace network
{
    class NetworkData
    {
        public:
            NetworkData(const Packet &packet, const Endpoint &endpoint);
            ~NetworkData() = default;

            auto getPacket(void) const -> const Packet &;
            auto getEndpoint(void) const -> const Endpoint &;

            auto setPacket(const Packet &packet) -> void;
            auto setEndpoint(const Endpoint &endpoint) -> void;

        private:
            Packet   packet;
            Endpoint endpoint;
    };
}
