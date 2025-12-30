/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerLogic
*/

#pragma once

#include <atomic>

#include "logger/Logger.hpp"

#include "core/GameEngine.hpp"
#include "network/handlers/ServerHandler.hpp"

#include "logic/RTypeLogic.hpp"
#include "protocol/ServerProtocol.hpp"

#include "events/Events.hpp"

#include "managers/SceneManager.hpp"

namespace server::logic
{
    using Handler = game::network::handlers::ServerHandler;

    /**
     * @brief Return next network id
     *
     * @return network id
     */
    auto getNextNetworkId(void) -> uint32_t;

    /**
     * @brief Handle a NETWORK_CONNECT event
     *
     * @param handler The server handler
     * @param event The NetworkConnectEvent
     */
    auto onNetworkConnect(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::NetworkConnectEvent &event) -> void;

    /**
     * @brief Handle a NETWORK_CONNECT_ACK event
     *
     * @param handler The server handler
     * @param event The NetworkConnectAckEvent
     */
    auto onNetworkConnectAck(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkConnectAckEvent &event) -> void;

    /**
     * @brief Handle a NETWORK_DISCONNECT event
     *
     * @param handler The server handler
     * @param event The NetworkDisconnectEvent
     */
    auto onNetworkDisconnect(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkDisconnectEvent &event) -> void;

    /**
     * @brief Handle a NETWORK_PING event
     *
     * @param engine The game engine
     * @param event The NetworkPingEvent
     */
    auto onNetworkPing(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPingEvent &event) -> void;

    /**
     * @brief Handle a NETWORK_PONG event
     *
     * @param handler The server handler
     * @param event The NetworkPongEvent
     */
    auto onNetworkPong(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPongEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_FETCH event
     *
     * @param engine The game engine
     * @param event The LobbyFetchEvent
     */
    auto onLobbyFetch(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::LobbyFetchEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_FETCH_ACK event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyFetchAckEvent
     */
    auto onLobbyFetchAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyFetchAckEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_CREATE event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyCreateEvent
     */
    auto onLobbyCreate(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_CREATE_ACK event
     *
     * @param handler The server handler
     * @param event The LobbyCreateAckEvent
     */
    auto onLobbyCreateAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateAckEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_DELETE event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyDeleteEvent
     */
    auto onLobbyDelete(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyDeleteEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_JOIN event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyJoinEvent
     */
    auto onLobbyJoin(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_JOIN_ACK event
     *
     * @param handler The server handler
     * @param event The LobbyJoinAckEvent
     */
    auto onLobbyJoinAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinAckEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_LEAVE event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyLeaveEvent
     */
    auto onLobbyLeave(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyLeaveEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_LEAVE_ACK event
     *
     * @param handler The server handler
     * @param event The LobbyLeaveAckEvent
     */
    auto onLobbyPlayerJoined(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyPlayerJoinedEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_PLAYER_LEFT event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyPlayerLeftEvent
     */
    auto onLobbyPlayerLeft(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyPlayerLeftEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_READY event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyReadyEvent
     */
    auto onLobbyReady(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyReadyEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_MESSAGE event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyMessageEvent
     */
    auto onLobbyMessage(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyMessageEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_STATUS event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyStatusEvent
     */
    auto onLobbyStatus(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyStatusEvent &event) -> void;

    /**
     * @brief Handle a GAME_START event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The GameStartEvent
     */
    auto onGameStart(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::GameStartEvent &event) -> void;

    /**
     * @brief Handle a GAME_UPDATE_METADATA event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The GameUpdateMetadataEvent
     */
    auto onGameUpdateMetadata(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::GameUpdateMetadataEvent &event) -> void;

    /**
     * @brief Handle a CLIENT_ACTION event
     *
     * @param engine The game engine
     * @param event The InputEvent
     */
    auto onGameClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameClientActionEvent &event) -> void;

    /**
     * @brief Handle a GAME_FINISHED event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The GameFinishedEvent
     */
    auto onGameFinished(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::GameFinishedEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_SPAWN event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The EntitySpawnEvent
     */
    auto onEntitySpawn(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntitySpawnEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_KILL event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The EntityKillEvent
     */
    auto onEntityKill(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityKillEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_MOVE event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The EntityMoveEvent
     */
    auto onEntityMove(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityMoveEvent &event) -> void;

    /**
     * @brief Handle a INPUT event for shooting
     *
     * @param engine The game engine
     * @param event The InputEvent
     */
    // auto onShootInput(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::InputEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_COLLISION event
     *
     * @param engine The game engine
     * @param event The EntityCollisionEvent
     */
    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityCollisionEvent &event) -> void;

    /**
     * @brief Handle damage application on COLLISION event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The CollisionEvent
     */
    // auto onDamage(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::CollisionEvent &event) -> void;

    /**
     * @brief Handle enemy shoot on ENEMY_SHOOT event
     *
     * @param engine The game engine
     * @param event The EnemyShootEvent
     */
    // auto onEnemyShoot(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EnemyShootEvent &event) -> void;

    /**
     * @brief Handle a DEV_DIRECT_CONNECT event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The DevDirectConnectEvent
     */
    auto onDevDirectConnect(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::DevDirectConnectEvent &event,
                            const std::shared_ptr<rtype::managers::SceneManager> &sceneManager) -> void;
}
