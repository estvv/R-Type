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

#include "network/ClientHandler.hpp"
#include "network/Endpoint.hpp"
#include "network/NetworkData.hpp"
#include "network/Packet.hpp"

#include "components/Position.hpp"

namespace protocol
{
    auto commandPing(ecs::Registry &registry, std::shared_ptr<network::ClientHandler> server, network::NetworkData &data) -> void;
    auto commandPong(ecs::Registry &registry, std::shared_ptr<network::ClientHandler> server, network::NetworkData &data) -> void;
}
