/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Protocol
*/

#pragma once

#include <cstdint>

#include "ecs/Registry.hpp"
#include "logger/Logger.hpp"

#include "enums/OpCode.hpp"

#include "network/Pack.hpp"
#include "network/handlers/ServerHandler.hpp"

#include "events/Events.hpp"

namespace server::protocol
{
    using Handler = game::network::handlers::ServerHandler;

    /**
     * @brief Send an NETWORK_CONNECT_ACK command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendNetworkConnectAck(const std::shared_ptr<Handler> &server, const rtype::events::NetworkConnectAckEvent &event) -> void;

    /**
     * @brief Send a NETWORK_DISCONNECT command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendNetworkDisconnect(const std::shared_ptr<Handler> &server, const rtype::events::NetworkDisconnectEvent &event) -> void;

    /**
     * @brief Send a NETWORK_PING command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendNetworkPing(const std::shared_ptr<Handler> &server, const rtype::events::NetworkPingEvent &event) -> void;

    /**
     * @brief Send a NETWORK_PONG command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendNetworkPong(const std::shared_ptr<Handler> &server, const rtype::events::NetworkPongEvent &event) -> void;

    /**
     * @brief Send a LOBBY_DATA command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendLobbyData(const std::shared_ptr<Handler> &server, const rtype::events::LobbyDataEvent &event) -> void;

    /**
     * @brief Send a LEADERBOARD_DATA command
     *
     * @param server The server network handler
     * @param event The LeaderboardDataEvent
     */
    auto handleSendLeaderboardData(const std::shared_ptr<Handler> &server, const rtype::events::LeaderboardDataEvent &event) -> void;

    /**
     * @brief Send a LOBBY_CREATE_ACK command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendLobbyCreateAck(const std::shared_ptr<Handler> &server, const rtype::events::LobbyCreateAckEvent &event) -> void;

    /**
     * @brief Send a LOBBY_JOIN_ACK command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendLobbyJoinAck(const std::shared_ptr<Handler> &server, const rtype::events::LobbyJoinAckEvent &event) -> void;

    /**
     * @brief Send a LOBBY_LEAVE command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendLobbyLeave(const std::shared_ptr<Handler> &server, const rtype::events::LobbyLeaveEvent &event) -> void;

    /**
     * @brief Send a LOBBY_PLAYER command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendLobbyPlayer(const std::shared_ptr<Handler> &server, const rtype::events::LobbyPlayerEvent &event) -> void;

    /**
     * @brief Send a LOBBY_READY command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendLobbyReady(const std::shared_ptr<Handler> &server, const rtype::events::LobbyReadyEvent &event) -> void;

    /**
     * @brief Send a LOBBY_MESSAGE command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendLobbyMessage(const std::shared_ptr<Handler> &server, const rtype::events::LobbyMessageEvent &event) -> void;

    auto handleSendGameAssignIdEvent(const std::shared_ptr<Handler> &server, const rtype::events::GameAssignIdEvent &event) -> void;

    /**
     * @brief Send a GAME_START command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendGameStart(const std::shared_ptr<Handler> &server, const rtype::events::GameStartEvent &event) -> void;

    /**
     * @brief Send a GAME_UPDATE_METADATA command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendGameUpdateMetadata(const std::shared_ptr<Handler> &server, const rtype::events::GameUpdateMetadataEvent &event) -> void;

    /**
     * @brief Send a GAME_UPDATE_SCROLL command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendGameUpdateScroll(const std::shared_ptr<Handler> &server, const rtype::events::GameUpdateScrollEvent &event) -> void;

    /**
     * @brief Send a GAME_FINISHED command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendGameFinished(const std::shared_ptr<Handler> &server, const rtype::events::GameFinishedEvent &event) -> void;

    /**
     * @brief Send a ENTITY_SPAWN command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendEntitySpawn(const std::shared_ptr<Handler> &server, const rtype::events::EntitySpawnEvent &event) -> void;

    /**
     * @brief Send a ENTITY_COLLISION command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendEntityCollision(const std::shared_ptr<Handler> &server, const rtype::events::EntityCollisionEvent &event) -> void;

    /**
     * @brief Send a ENTITY_KILL command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendEntityKill(const std::shared_ptr<Handler> &server, const rtype::events::EntityKillEvent &event) -> void;

    /**
     * @brief Send a ENTITY_UPDATE_POSITION command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendEntityUpdatePosition(const std::shared_ptr<Handler> &server, const rtype::events::EntityUpdatePositionEvent &event) -> void;

    /**
     * @brief Send a ENTITY_UPDATE_VELOCITY command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendEntityUpdateVelocity(const std::shared_ptr<Handler> &server, const rtype::events::EntityUpdateVelocityEvent &event) -> void;

    /**
     * @brief Send a ENTITY_UPDATE_RECTANGLE command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendEntityUpdateRectangle(const std::shared_ptr<Handler> &server, const rtype::events::EntityUpdateRectangleEvent &event) -> void;

    /**
     * @brief Send a ENTITY_UPDATE_SCROLL command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendEntityUpdateScroll(const std::shared_ptr<Handler> &server, const rtype::events::EntityUpdateScrollEvent &event) -> void;

    /**
     * @brief Send a ENTITY_UPDATE_STATE command
     *
     * @param server The server network handler
     * @param data The network data
     */
    auto handleSendEntityUpdateState(const std::shared_ptr<Handler> &server, const rtype::events::EntityUpdateStateEvent &event) -> void;
}
