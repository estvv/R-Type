/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientLogic
*/

#pragma once

#include "logger/Logger.hpp"

#include "core/GameEngine.hpp"
#include "network/handlers/ClientHandler.hpp"

#include "logic/RTypeLogic.hpp"
#include "protocol/ClientProtocol.hpp"

#include "events/ConnectEvent.hpp"
#include "events/DisconnectEvent.hpp"
#include "events/KillEntityEvent.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"

namespace client::logic
{
    using Handler = game::network::handlers::ClientHandler;

    /**
     * @brief Handle a received PING event
     *
     * @param engine The game engine
     * @param event The PingEvent
     */
    auto onPing(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::PingEvent &event) -> void;

    /**
     * @brief Handle a received PONG event
     *
     * @param handler The server handler
     * @param event The PongEvent
     */
    auto onPong(const std::shared_ptr<Handler> &handler, const rtype::events::PongEvent &event) -> void;

    /**
     * @brief Handle a received CONNECT event
     *
     * @param handler The client handler
     * @param event The ConnectEvent
     */
    auto onConnect(const std::shared_ptr<Handler> &handler, const rtype::events::ConnectEvent &event) -> void;

    /**
     * @brief Handle a received ACK_CONNECT event
     *
     * @param event The AckConnectEvent
     */
    auto onAckConnect(const rtype::events::AckConnectEvent &event) -> void;

    /**
     * @brief Handle a received DISCONNECT event
     *
     * @param handler The client handler
     * @param event The DisconnectEvent
     */
    auto onDisconnect(const std::shared_ptr<Handler> &handler, const rtype::events::DisconnectEvent &event, const std::function<void()> &closeCallback) -> void;

    /**
     * @brief Handle a SPAWN_ENTITY event
     *
     * @param engine The game engine
     * @param handler The client handler
     * @param event The SpawnEvent
     */
    auto onSpawnEntity(game::core::GameEngine &engine, const rtype::events::SpawnEvent &event, int myNetworkID) -> void;

    /**
     * @brief Handle a KILL_ENTITY event
     *
     * @param engine The game engine
     * @param event The KillEntityEvent
     */
    auto onKillEntity(game::core::GameEngine &engine, const rtype::events::KillEntityEvent &event) -> void;

    /**
     * @brief Handle a MOVE_ENTITY event
     *
     * @param engine The game engine
     * @param event The MoveEntityEvent
     */
    auto onMoveEntity(game::core::GameEngine &engine, const rtype::events::MoveEntityEvent &event) -> void;

    /**
     * @brief Handle an INPUT event
     *
     * @param engine The game engine
     * @param handler The client handler
     * @param event The InputEvent
     */
    auto onInput(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::InputEvent &event) -> void;

    /**
     * @brief Handle a COLLISION event
     *
     * @param engine The game engine
     * @param event The CollisionEvent
     */
    auto onCollision(game::core::GameEngine &engine, const rtype::events::CollisionEvent &event) -> void;
}
