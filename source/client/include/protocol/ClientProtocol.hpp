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

#include "components/Position.hpp"

namespace protocol
{
    /**
     * @brief Send a PING command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto commandSendPing(const std::shared_ptr<network::handlers::ClientHandler> &client, const network::NetworkData &data) -> void;

    /**
     * @brief Handle a received PONG command
     *
     * @param data The network data
     */
    auto commandReceivedPong(const network::NetworkData &data) -> void;
}
