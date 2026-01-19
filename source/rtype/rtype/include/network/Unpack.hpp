/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unpack.hpp
*/

#pragma once

#include "enums/GameAction.hpp"
#include "enums/LobbyPlayerStatus.hpp"
#include "events/Events.hpp"
#include "network/NetworkData.hpp"
#include "network/Packets.hpp"

namespace rtype::network
{
    /**
     * @brief Unpack NetworkData into a NetworkConnectEvent
     *
     * @param data The network data to unpack
     * @return The unpacked NetworkConnectEvent
     */
    auto unpackNetworkConnectEvent(const game::network::NetworkData &data) -> events::NetworkConnectEvent;

    /**
     * @brief Unpack NetworkData into an NetworkConnectAckEvent
     *
     * @param data The network data to unpack
     * @return The unpacked NetworkConnectAckEvent
     */
    auto unpackNetworkConnectAckEvent(const game::network::NetworkData &data) -> events::NetworkConnectAckEvent;

    /**
     * @brief Unpack NetworkData into a NetworkDisconnectEvent
     *
     * @param data The network data to unpack
     * @return The unpacked NetworkDisconnectEvent
     */
    auto unpackNetworkDisconnectEvent(const game::network::NetworkData &data) -> events::NetworkDisconnectEvent;

    /**
     * @brief Unpack NetworkData into a NetworkPingEvent
     *
     * @param data The network data to unpack
     * @return The unpacked NetworkPingEvent
     */
    auto unpackNetworkPingEvent(const game::network::NetworkData &data) -> events::NetworkPingEvent;

    /**
     * @brief Unpack NetworkData into a NetworkPongEvent
     *
     * @param data The network data to unpack
     * @return The unpacked NetworkPongEvent
     */
    auto unpackNetworkPongEvent(const game::network::NetworkData &data) -> events::NetworkPongEvent;

    /**
     * @brief Unpack NetworkData into a LobbyFetchEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LobbyFetchEvent
     */
    auto unpackLobbyFetchEvent(const game::network::NetworkData &data) -> events::LobbyFetchEvent;

    /**
     * @brief Unpack NetworkData into a LobbyDataEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LobbyDataEvent
     */
    auto unpackLobbyDataEvent(const game::network::NetworkData &data) -> events::LobbyDataEvent;

    /**
     * @brief Unpack NetworkData into a LeaderboardFetchEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LeaderboardFetchEvent
     */
    auto unpackLeaderboardFetchEvent(const game::network::NetworkData &data) -> events::LeaderboardFetchEvent;

    /**
     * @brief Unpack NetworkData into a LeaderboardDataEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LeaderboardDataEvent
     */
    auto unpackLeaderboardDataEvent(const game::network::NetworkData &data) -> events::LeaderboardDataEvent;

    /**
     * @brief Unpack NetworkData into a LobbyCreateEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LobbyCreateEvent
     */
    auto unpackLobbyCreateEvent(const game::network::NetworkData &data) -> events::LobbyCreateEvent;

    /**
     * @brief Unpack NetworkData into a LobbyCreateAckEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LobbyCreateAckEvent
     */
    auto unpackLobbyCreateAckEvent(const game::network::NetworkData &data) -> events::LobbyCreateAckEvent;

    /**
     * @brief Unpack NetworkData into a LobbyDeleteEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LobbyDeleteEvent
     */
    auto unpackLobbyDeleteEvent(const game::network::NetworkData &data) -> events::LobbyDeleteEvent;

    /**
     * @brief Unpack NetworkData into a LobbyJoinEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LobbyJoinEvent
     */
    auto unpackLobbyJoinEvent(const game::network::NetworkData &data) -> events::LobbyJoinEvent;

    /**
     * @brief Unpack NetworkData into a LobbyJoinAckEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LobbyJoinAckEvent
     */
    auto unpackLobbyJoinAckEvent(const game::network::NetworkData &data) -> events::LobbyJoinAckEvent;

    /**
     * @brief Unpack NetworkData into a LobbyLeaveEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LobbyLeaveEvent
     */
    auto unpackLobbyLeaveEvent(const game::network::NetworkData &data) -> events::LobbyLeaveEvent;

    /**
     * @brief Unpack NetworkData into a LobbyKickEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LobbyKickEvent
     */
    auto unpackLobbyKickEvent(const game::network::NetworkData &data) -> events::LobbyKickEvent;

    /**
     * @brief Unpack NetworkData into a LobbyPlayerEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LobbyPlayerEvent
     */
    auto unpackLobbyPlayerEvent(const game::network::NetworkData &data) -> events::LobbyPlayerEvent;

    /**
     * @brief Unpack NetworkData into a LobbyReadyEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LobbyReadyEvent
     */
    auto unpackLobbyReadyEvent(const game::network::NetworkData &data) -> events::LobbyReadyEvent;

    /**
     * @brief Unpack NetworkData into a LobbyMessageEvent
     *
     * @param data The network data to unpack
     * @return The unpacked LobbyMessageEvent
     */
    auto unpackLobbyMessageEvent(const game::network::NetworkData &data) -> events::LobbyMessageEvent;

    /**
     * @brief Unpack NetworkData into a GameStartEvent
     *
     * @param data The network data to unpack
     * @return The unpacked GameStartEvent
     */
    auto unpackGameStartEvent(const game::network::NetworkData &data) -> events::GameStartEvent;

    /**
     * @brief Unpack NetworkData into a GameAssignIdEvent
     *
     * @param data The network data to unpack
     * @return The unpacked GameAssignIdEvent
     */
    auto unpackGameAssignIdEvent(const game::network::NetworkData &data) -> events::GameAssignIdEvent;

    /**
     * @brief Unpack NetworkData into a GameUpdateMetadataEvent
     *
     * @param data The network data to unpack
     * @return The unpacked GameUpdateMetadataEvent
     */
    auto unpackGameUpdateMetadataEvent(const game::network::NetworkData &data) -> events::GameUpdateMetadataEvent;

    /**
     * @brief Unpack a GameUpdateScrollPacket into GameUpdateScrollEvent
     *
     * @param data The network data
     * @return The unpacked GameUpdateScrollEvent
     */
    auto unpackGameUpdateScrollEvent(const game::network::NetworkData &data) -> events::GameUpdateScrollEvent;

    /**
     * @brief Unpack a GameClientActionPacket into GameClientActionEvent
     *
     * @param data The network data to unpack
     * @return The unpacked GameClientActionEvent
     */
    auto unpackGameClientActionEvent(const game::network::NetworkData &data) -> events::GameClientActionEvent;

    /**
     * @brief Unpack NetworkData into a GameFinishedEvent
     *
     * @param data The network data to unpack
     * @return The unpacked GameFinishedEvent
     */
    auto unpackGameFinishedEvent(const game::network::NetworkData &data) -> events::GameFinishedEvent;

    /**
     * @brief Unpack NetworkData into a EntitySpawnEvent
     *
     * @param data The network data to unpack
     * @return The unpacked EntitySpawnEvent
     */
    auto unpackEntitySpawnEvent(const game::network::NetworkData &data) -> events::EntitySpawnEvent;

    /**
     * @brief Unpack NetworkData into a EntityCollisionEvent
     *
     * @param data The network data to unpack
     * @return The unpacked EntityCollisionEvent
     */
    auto unpackEntityCollisionEvent(const game::network::NetworkData &data) -> events::EntityCollisionEvent;

    /**
     * @brief Unpack NetworkData into a EntityKillEvent
     *
     * @param data The network data to unpack
     * @return The unpacked EntityKillEvent
     */
    auto unpackEntityKillEvent(const game::network::NetworkData &data) -> events::EntityKillEvent;

    /**
     * @brief Unpack NetworkData into a EntityUpdatePositionEvent
     *
     * @param data The network data to unpack
     * @return The unpacked EntityUpdatePositionEvent
     */
    auto unpackEntityUpdatePositionEvent(const game::network::NetworkData &data) -> events::EntityUpdatePositionEvent;

    /**
     * @brief Unpack NetworkData into a EntityUpdateVelocityEvent
     *
     * @param data The network data to unpack
     * @return The unpacked EntityUpdateVelocityEvent
     */
    auto unpackEntityUpdateVelocityEvent(const game::network::NetworkData &data) -> events::EntityUpdateVelocityEvent;

    /**
     * @brief Unpack NetworkData into a EntityUpdateRectangleEvent
     *
     * @param data The network data to unpack
     * @return The unpacked EntityUpdateRectangleEvent
     */
    auto unpackEntityUpdateRectangleEvent(const game::network::NetworkData &data) -> events::EntityUpdateRectangleEvent;

    /**
     * @brief Unpack NetworkData into a EntityUpdateScrollEvent
     *
     * @param data The network data to unpack
     * @return The unpacked EntityUpdateScrollEvent
     */
    auto unpackEntityUpdateScrollEvent(const game::network::NetworkData &data) -> events::EntityUpdateScrollEvent;

    /**
     * @brief Unpack NetworkData into a EntityUpdateStateEvent
     *
     * @param data The network data to unpack
     * @return The unpacked EntityUpdateStateEvent
     */
    auto unpackEntityUpdateStateEvent(const game::network::NetworkData &data) -> events::EntityUpdateStateEvent;

    /**
     * @brief Unpack NetworkData into a DevDirectConnectEvent
     *
     * @param data The network data to unpack
     * @return The unpacked DevDirectConnectEvent
     */
    auto unpackDevDirectConnectEvent(const game::network::NetworkData &data) -> events::DevDirectConnectEvent;
}
