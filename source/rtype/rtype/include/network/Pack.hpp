/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Pack
*/

#pragma once

#include "enums/OpCode.hpp"
#include "events/Events.hpp"
#include "network/NetworkData.hpp"
#include "network/Packets.hpp"

namespace rtype::network
{
    /**
     * @brief Pack a NetworkConnectEvent into NetworkData
     *
     * @param event The ConnectEvent to pack
     * @return The packed network data
     */
    auto packNetworkConnectEvent(const events::NetworkConnectEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a NetworkConnectAckEvent into NetworkData
     *
     * @param event The NetworkConnectAckEvent to pack
     * @return The packed network data
     */
    auto packNetworkConnectAckEvent(const events::NetworkConnectAckEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a NetworkDisconnectEvent into NetworkData
     *
     * @param event The DisconnectEvent to pack
     * @return The packed network data
     */
    auto packNetworkDisconnectEvent(const events::NetworkDisconnectEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a NetworkPingEvent into NetworkData
     *
     * @param event The PingEvent to pack
     * @return The packed network data
     */
    auto packNetworkPingEvent(const events::NetworkPingEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a NetworkPongEvent into NetworkData
     *
     * @param event The PongEvent to pack
     * @return The packed network data
     */
    auto packNetworkPongEvent(const events::NetworkPongEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LobbyFetchEvent into NetworkData
     *
     * @param event The LobbyFetchEvent to pack
     * @return The packed network data
     */
    auto packLobbyFetchEvent(const events::LobbyFetchEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LobbyDataEvent into NetworkData
     *
     * @param event The LobbyDataEvent to pack
     * @return The packed network data
     */
    auto packLobbyDataEvent(const events::LobbyDataEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LeaderboardFetchEvent into NetworkData
     *
     * @param event The LeaderboardFetchEvent to pack
     * @return The packed network data
     */
    auto packLeaderboardFetchEvent(const events::LeaderboardFetchEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LeaderboardDataEvent into NetworkData
     *
     * @param event The LeaderboardDataEvent to pack
     * @return The packed network data
     */
    auto packLeaderboardDataEvent(const events::LeaderboardDataEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LobbyCreateEvent into NetworkData
     *
     * @param event The LobbyCreateEvent to pack
     * @return The packed network data
     */
    auto packLobbyCreateEvent(const events::LobbyCreateEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LobbyCreateAckEvent into NetworkData
     *
     * @param event The LobbyCreateAckEvent to pack
     * @return The packed network data
     */
    auto packLobbyCreateAckEvent(const events::LobbyCreateAckEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LobbyDeleteEvent into NetworkData
     *
     * @param event The LobbyDeleteEvent to pack
     * @return The packed network data
     */
    auto packLobbyDeleteEvent(const events::LobbyDeleteEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LobbyJoinEvent into NetworkData
     *
     * @param event The LobbyJoinEvent to pack
     * @return The packed network data
     */
    auto packLobbyJoinEvent(const events::LobbyJoinEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LobbyJoinAckEvent into NetworkData
     *
     * @param event The LobbyJoinAckEvent to pack
     * @return The packed network data
     */
    auto packLobbyJoinAckEvent(const events::LobbyJoinAckEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LobbyLeaveEvent into NetworkData
     *
     * @param event The LobbyLeaveEvent to pack
     * @return The packed network data
     */
    auto packLobbyLeaveEvent(const events::LobbyLeaveEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LobbyKickEvent into NetworkData
     *
     * @param event The LobbyKickEvent to pack
     * @return The packed network data
     */
    auto packLobbyKickEvent(const events::LobbyKickEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LobbyPlayerEvent into NetworkData
     *
     * @param event The LobbyPlayerEvent to pack
     * @return The packed network data
     */
    auto packLobbyPlayerEvent(const events::LobbyPlayerEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LobbyReadyEvent into NetworkData
     *
     * @param event The LobbyReadyEvent to pack
     * @return The packed network data
     */
    auto packLobbyReadyEvent(const events::LobbyReadyEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a LobbyMessageEvent into NetworkData
     *
     * @param event The LobbyMessageEvent to pack
     * @return The packed network data
     */
    auto packLobbyMessageEvent(const events::LobbyMessageEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a GameStartEvent into NetworkData
     *
     * @param event The GameStartEvent to pack
     * @return The packed network data
     */
    auto packGameStartEvent(const events::GameStartEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a GameAssignIdEvent into NetworkData
     *
     * @param event The GameAssignIdEvent to pack
     * @return The packed network data
     */
    auto packGameAssignIdEvent(const events::GameAssignIdEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a GameUpdateMetadataEvent into NetworkData
     *
     * @param event The GameUpdateMetadataEvent to pack
     * @return The packed network data
     */
    auto packGameUpdateMetadataEvent(const events::GameUpdateMetadataEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a GameUpdateScrollEvent into NetworkData
     *
     * @param event The GameUpdateScrollEvent to pack
     * @return The packed network data
     */
    auto packGameUpdateScrollEvent(const events::GameUpdateScrollEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a GameClientActionEvent into NetworkData
     *
     * @param event The GameClientActionEvent to pack
     * @return The packed network data
     */
    auto packGameClientActionEvent(const events::GameClientActionEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a GameFinishedEvent into NetworkData
     *
     * @param event The GameFinishedEvent to pack
     * @return The packed network data
     */
    auto packGameFinishedEvent(const events::GameFinishedEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a EntitySpawnEvent into NetworkData
     *
     * @param event The EntitySpawnEvent to pack
     * @return The packed network data
     */
    auto packEntitySpawnEvent(const events::EntitySpawnEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a EntityCollisionEvent into NetworkData
     *
     * @param event The EntityCollisionEvent to pack
     * @return The packed network data
     */
    auto packEntityCollisionEvent(const events::EntityCollisionEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a EntityKillEvent into NetworkData
     *
     * @param event The EntityKillEvent to pack
     * @return The packed network data
     */
    auto packEntityKillEvent(const events::EntityKillEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a EntityUpdatePositionEvent into NetworkData
     *
     * @param event The EntityUpdatePositionEvent to pack
     * @return The packed network data
     */
    auto packEntityUpdatePositionEvent(const events::EntityUpdatePositionEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a EntityUpdateVelocityEvent into NetworkData
     *
     * @param event The EntityUpdateVelocityEvent to pack
     * @return The packed network data
     */
    auto packEntityUpdateVelocityEvent(const events::EntityUpdateVelocityEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a EntityUpdateRectangleEvent into NetworkData
     *
     * @param event The EntityUpdateRectangleEvent to pack
     * @return The packed network data
     */
    auto packEntityUpdateRectangleEvent(const events::EntityUpdateRectangleEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a EntityUpdateScrollEvent into NetworkData
     *
     * @param event The EntityUpdateScrollEvent to pack
     * @return The packed network data
     */
    auto packEntityUpdateScrollEvent(const events::EntityUpdateScrollEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a EntityUpdateStateEvent into NetworkData
     *
     * @param event The EntityUpdateStateEvent to pack
     * @return The packed network data
     */
    auto packEntityUpdateStateEvent(const events::EntityUpdateStateEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a DevDirectConnectEvent into NetworkData
     *
     * @param event The DevDirectConnectEvent to pack
     * @return The packed network data
     */
    auto packDevDirectConnectEvent(const events::DevDirectConnectEvent &event) -> game::network::NetworkData;
}
