/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#pragma once

#include <cstdint>

#include "ecs/Registry.hpp"
#include "logger/Logger.hpp"
#include "network/Endpoint.hpp"
#include "network/NetworkData.hpp"
#include "network/Packet.hpp"
#include "network/handlers/ServerHandler.hpp"
#include "protocol/GameProtocol.hpp"

namespace server::protocol
{
    using NetworkData = engine::network::NetworkData;
    using Packet      = engine::network::Packet;
    using Handler     = engine::network::handlers::ServerHandler;

    /**
     * @brief Handle a received PING command
     *
     * @param data The network data
     */
    auto handleReceivedPing(const NetworkData &data) -> void;

    /**
     * @brief Send a PONG command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendPong(const std::shared_ptr<Handler> &server, const NetworkData &data) -> void;
}
