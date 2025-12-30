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

#include "events/Events.hpp"

namespace client::logic
{
    using Handler = game::network::handlers::ClientHandler;

    /**
     * @brief Handle a NETWORK_CONNECT event
     *
     * @param handler The client handler
     * @param event The NetworkConnectEvent
     */
    auto onNetworkConnect(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkConnectEvent &event) -> void;

    /**
     * @brief Handle a NETWORK_CONNECT_ACK event
     *
     * @param handler The client handler
     * @param event The NetworkConnectAckEvent
     */
    auto onNetworkConnectAck(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkConnectAckEvent &event) -> void;

    /**
     * @brief Handle a NETWORK_DISCONNECT event
     *
     * @param handler The client handler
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
     * @param event The PongEvent
     */
    auto onNetworkPong(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPongEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_FETCH event
     *
     * @param handler The client handler
     * @param event The LobbyFetchEvent
     */
    auto onLobbyFetch(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyFetchEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_FETCH_ACK event
     *
     * @param event The LobbyFetchAckEvent
     */
    auto onLobbyFetchAck(const rtype::events::LobbyFetchAckEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_CREATE event
     *
     * @param handler The client handler
     * @param event The LobbyCreateEvent
     */
    auto onLobbyCreate(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_CREATE_ACK event
     *
     * @param handler The client handler
     * @param event The LobbyCreateAckEvent
     */
    auto onLobbyCreateAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateAckEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_DELETE event
     *
     * @param handler The client handler
     * @param event The LobbyDeleteEvent
     */
    auto onLobbyDelete(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyDeleteEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_DELETE event
     *
     * @param handler The client handler
     * @param event The LobbyDeleteEvent
     */
    auto onLobbyJoin(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_JOIN_ACK event
     *
     * @param handler The client handler
     * @param event The LobbyJoinAckEvent
     */
    auto onLobbyJoinAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinAckEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_LEAVE event
     *
     * @param handler The client handler
     * @param event The LobbyLeaveEvent
     */
    auto onLobbyLeave(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyLeaveEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_PLAYER_JOINED event
     *
     * @param handler The client handler
     * @param event The LobbyPlayerJoinedEvent
     */
    auto onLobbyPlayerJoined(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyPlayerJoinedEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_PLAYER_LEFT event
     *
     * @param handler The client handler
     * @param event The LobbyPlayerLeftEvent
     */
    auto onLobbyPlayerLeft(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyPlayerLeftEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_READY event
     *
     * @param handler The client handler
     * @param event The LobbyReadyEvent
     */
    auto onLobbyReady(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyReadyEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_READY event
     *
     * @param handler The client handler
     * @param event The LobbyReadyEvent
     */
    auto onLobbyMessage(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyMessageEvent &event) -> void;

    /**
     * @brief Handle a GAME_START event
     *
     * @param handler The client handler
     * @param event The GameStartEvent
     */
    auto onGameStart(const std::shared_ptr<Handler> &handler, const rtype::events::GameStartEvent &event) -> void;

    /**
     * @brief Handle a GAME_UPDATE_METADATA event
     *
     * @param handler The client handler
     * @param event The GameUpdateMetadataEvent
     */
    auto onGameUpdateMetadata(const std::shared_ptr<Handler> &handler, const rtype::events::GameUpdateMetadataEvent &event) -> void;

    /**
     * @brief Handle a GAME_CLIENT_ACTION event
     *
     * @param handler The client handler
     * @param event The GameClientActionEvent
     */
    auto onGameClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::GameClientActionEvent &event) -> void;

    /**
     * @brief Handle a GAME_FINISHED event
     *
     * @param handler The client handler
     * @param event The GameFinishedEvent
     */
    auto onGameFinished(const std::shared_ptr<Handler> &handler, const rtype::events::GameFinishedEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_SPAWN event
     *
     * @param engine The game engine
     * @param handler The client handler
     * @param event The EntitySpawnEvent
     * @param myNetworkID The client's network ID
     */
    auto onEntitySpawn(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntitySpawnEvent &event, uint32_t myNetworkID) -> void;

    /**
     * @brief Handle a ENTITY_KILL event
     *
     * @param engine The game engine
     * @param event The EntityKillEvent
     */
    auto onEntityKill(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityKillEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_MOVE event
     *
     * @param engine The game engine
     * @param event The EntityMoveEvent
     */
    auto onEntityMove(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityMoveEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_COLLISION event
     *
     * @param engine The game engine
     * @param event The EntityCollisionEvent
     */
    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityCollisionEvent &event) -> void;

    /**
     * @brief Handle a DEV_DIRECT_CONNECT event
     *
     * @param handler The client handler
     * @param event The DevDirectConnectEvent
     */
    auto onDevDirectConnect(const std::shared_ptr<Handler> &handler, const rtype::events::DevDirectConnectEvent &event) -> void;
}
