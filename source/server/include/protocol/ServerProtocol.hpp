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

#include "managers/factories/ServerEntityFactory.hpp"

namespace protocol
{
    /**
     * @brief Handle a PING command
     *
     * @param registry The ECS registry
     * @param server The server network handler
     * @param data The network data
     */
    auto commandPing(ecs::Registry &registry, const std::shared_ptr<network::handlers::ServerHandler> &server, network::NetworkData &data) -> void;

    /**
     * @brief Handle a PONG command
     *
     * @param registry The ECS registry
     * @param server The server network handler
     * @param data The network data
     */
    auto commandPong(ecs::Registry &registry, const std::shared_ptr<network::handlers::ServerHandler> &server, network::NetworkData &data) -> void;
}
