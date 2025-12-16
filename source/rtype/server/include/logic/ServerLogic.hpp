/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerLogic
*/

#pragma once

#include "logger/Logger.hpp"

#include "core/GameEngine.hpp"
#include "network/handlers/ServerHandler.hpp"

#include "logic/RTypeLogic.hpp"
#include "protocol/ServerProtocol.hpp"

#include "events/CollisionEvent.hpp"
#include "events/ConnectEvent.hpp"
#include "events/DisconnectEvent.hpp"
#include "events/EnemyShootEvent.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"

namespace server::logic
{
    using Handler = game::network::handlers::ServerHandler;

    /**
     * @brief Return next network id
     *
     * @return network id
     */
    auto getNextNetworkId(void) -> int;

    /**
     * @brief Handle a received CONNECT event
     *
     * @param handler The server handler
     * @param event The ConnectEvent
     */
    auto onConnect(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::ConnectEvent &event) -> void;

    /**
     * @brief Handle a received DISCONNECT event
     *
     * @param handler The server handler
     * @param event The DisconnectEvent
     */
    auto onDisconnect(const std::shared_ptr<Handler> &handler, const rtype::events::DisconnectEvent &event) -> void;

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
     * @brief Handle a INPUT event
     *
     * @param engine The game engine
     * @param event The InputEvent
     */
    auto onInput(game::core::GameEngine &engine, const rtype::events::InputEvent &event) -> void;

    /**
     * @brief Handle a SPAWN_ENTITY event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The SpawnEvent
     */
    auto onSpawnEntity(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::SpawnEvent &event) -> void;

    /**
     * @brief Handle a KILL_ENTITY event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The KillEntityEvent
     */
    auto onKillEntity(game::core::GameEngine &engine, const std::shared_ptr<Handler> &server, const rtype::events::KillEntityEvent &event) -> void;

    /**
     * @brief Handle a MOVE_ENTITY event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The MoveEntityEvent
     */
    auto onMoveEntity(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::MoveEntityEvent &event) -> void;

    /**
     * @brief Handle a INPUT event for shooting
     *
     * @param engine The game engine
     * @param event The InputEvent
     */
    auto onShootInput(game::core::GameEngine &engine, const rtype::events::InputEvent &event) -> void;
    /**
     * @brief Handle a COLLISION event
     *
     * @param engine The game engine
     * @param event The CollisionEvent
     */
    auto onCollision(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::CollisionEvent &event) -> void;

    /**
     * @brief Handle damage application on COLLISION event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The CollisionEvent
     */
    auto onDamage(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::CollisionEvent &event) -> void;

    /**
     * @brief Handle enemy shoot on ENEMY_SHOOT event
     *
     * @param engine The game engine
     * @param event The EnemyShootEvent
     */
    auto onEnemyShoot(game::core::GameEngine &engine, const rtype::events::EnemyShootEvent &event) -> void;
}
