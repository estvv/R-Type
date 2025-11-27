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
    auto commandPing(ecs::Registry &registry, std::shared_ptr<network::handlers::ServerHandler> server, network::NetworkData &data) -> void;
    auto commandPong(ecs::Registry &registry, std::shared_ptr<network::handlers::ServerHandler> server, network::NetworkData &data) -> void;
}
