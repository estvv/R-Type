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

#include "events/Pack.hpp"

#include "events/AckConnectEvent.hpp"
#include "events/ConnectEvent.hpp"
#include "events/KillEntityEvent.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"

namespace server::protocol
{
    using Handler = game::network::handlers::ServerHandler;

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
     * @brief Send a SPAWN_ENTITY command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendSpawnEntity(const std::shared_ptr<Handler> &server, const rtype::events::SpawnEvent &event) -> void;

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
    auto handleSendCollision(const std::shared_ptr<Handler> &server, const rtype::events::CollisionEvent &event) -> void;

    /**
     * @brief Send a DAMAGE_EVENT command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendDeath(const std::shared_ptr<Handler> &server, const rtype::events::DeathEvent &event) -> void;
}
