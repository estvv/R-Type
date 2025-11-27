/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** INetworkHandler
*/

#pragma once

#include "network/Endpoint.hpp"
#include "network/NetworkData.hpp"
#include "network/Packet.hpp"

namespace network
{
    class INetworkHandler
    {
        public:
            virtual ~INetworkHandler() = default;

            virtual auto hasMessages(void) const -> bool = 0;

            virtual auto popMessage(void) -> NetworkData = 0;

            virtual auto sendTo(const network::Packet &packet, const network::Endpoint &endpoint) -> void = 0;
    };
}
