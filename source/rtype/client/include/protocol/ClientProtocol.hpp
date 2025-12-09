/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#pragma once

#include <cstdint>
#include <functional>

#include "ecs/Registry.hpp"
#include "logger/Logger.hpp"

#include "network/Endpoint.hpp"
#include "network/NetworkData.hpp"
#include "network/Packet.hpp"
#include "network/handlers/ClientHandler.hpp"

#include "protocol/GameProtocol.hpp"

#include "events/ConnectEvent.hpp"
#include "events/DisconnectEvent.hpp"
#include "events/Pack.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"
#include "events/ShootEvent.hpp"
#include "events/Unpack.hpp"

namespace client::protocol
{
    using Handler = game::network::handlers::ClientHandler;

    /**
     * @brief Send a CONNECT command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendConnect(const std::shared_ptr<Handler> &client, const rtype::events::ConnectEvent &event) -> void;

    /**
     * @brief Send a DISCONNECT command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendDisconnect(const std::shared_ptr<Handler> &client, const rtype::events::DisconnectEvent &event, const std::function<void()> &closeCallback) -> void;

    /**
     * @brief Send a PING command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendPing(const std::shared_ptr<Handler> &client, const rtype::events::PingEvent &event) -> void;

    /**
     * @brief Send a PONG command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendPong(const std::shared_ptr<Handler> &client, const rtype::events::PongEvent &event) -> void;
    /**
     * @brief Send a SPAWN_ENTITY command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendMoveEntity(const std::shared_ptr<Handler> &client, const rtype::events::MoveEntityEvent &event) -> void;

    /**
     * @brief Send a COLLISION_EVENT command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendCollision(const std::shared_ptr<Handler> &client, const rtype::events::CollisionEvent &event) -> void;

    /**
     * @brief Send a INPUT command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendInput(const std::shared_ptr<Handler> &client, const rtype::events::InputEvent &event) -> void;
}
