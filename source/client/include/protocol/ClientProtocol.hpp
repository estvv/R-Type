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
#include "network/handlers/ClientHandler.hpp"

#include "protocol/GameProtocol.hpp"

#include "components/Position.hpp"

namespace client::protocol
{
    using NetworkData = engine::network::NetworkData;
    using Handler     = engine::network::handlers::ClientHandler;
    using Packet      = engine::network::Packet;

    /**
     * @brief Send a PING command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendPing(const std::shared_ptr<Handler> &client, const NetworkData &data) -> void;

    /**
     * @brief Handle a received PONG command
     *
     * @param data The network data
     */
    auto handleReceivedPong(const NetworkData &data) -> void;
}
