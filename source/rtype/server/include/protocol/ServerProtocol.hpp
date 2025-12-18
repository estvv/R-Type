/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#pragma once

#include <cstdint>

#include "logger/Logger.hpp"
#include "ecs/Registry.hpp"

#include "enums/OpCode.hpp"

#include "network/Pack.hpp"
#include "network/handlers/ServerHandler.hpp"

#include "events/Events.hpp"

namespace server::protocol
{
    using Handler = game::network::handlers::ServerHandler;

    /**
     * @brief Send an ACK_CONNECT command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendAckConnect(const std::shared_ptr<Handler> &server, const rtype::events::AckConnectEvent &event) -> void;

    /**
     * @brief Send a DISCONNECT command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendDisconnect(const std::shared_ptr<Handler> &server, const rtype::events::DisconnectEvent &event) -> void;

    /**
     * @brief Send a PONG command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendPong(const std::shared_ptr<Handler> &server, const rtype::events::PongEvent &event) -> void;

    /**
     * @brief Send a PING command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendPing(const std::shared_ptr<Handler> &server, const rtype::events::PingEvent &event) -> void;

    /**
     * @brief Send a SPAWN_ENTITY command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendSpawnEntity(const std::shared_ptr<Handler> &server, const rtype::events::SpawnEntityEvent &event) -> void;

    /**
     * @brief Send a KILL_ENTITY command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendKillEntity(const std::shared_ptr<Handler> &server, const rtype::events::KillEntityEvent &event) -> void;

    /**
     * @brief Send a MOVE_ENTITY command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendMoveEntity(const std::shared_ptr<Handler> &server, const rtype::events::MoveEntityEvent &event) -> void;

    /**
     * @brief Send a COLLISION_EVENT command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendCollisionEntity(const std::shared_ptr<Handler> &server, const rtype::events::CollisionEntityEvent &event) -> void;
}
