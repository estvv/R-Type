/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unpack.hpp
*/

#pragma once

#include "enums/GameAction.hpp"
#include "events/Events.hpp"
#include "network/NetworkData.hpp"
#include "network/Packets.hpp"

namespace rtype::network
{
    /**
     * @brief Unpack NetworkData into a ConnectEvent
     *
     * @param data The network data to unpack
     * @return ConnectEvent The unpacked ConnectEvent
     */
    auto unpackConnectEvent(const game::network::NetworkData &data) -> events::ConnectEvent;

    /**
     * @brief Unpack NetworkData into an AckConnectEvent
     *
     * @param data The network data to unpack
     * @return AckConnectEvent The unpacked AckConnectEvent
     */
    auto unpackAckConnectEvent(const game::network::NetworkData &data) -> events::AckConnectEvent;

    /**
     * @brief Unpack NetworkData into a DisconnectEvent
     *
     * @param data The network data to unpack
     * @return DisconnectEvent The unpacked DisconnectEvent
     */
    auto unpackDisconnectEvent(const game::network::NetworkData &data) -> events::DisconnectEvent;

    /**
     * @brief Unpack NetworkData into a PingEvent
     *
     * @param data The network data to unpack
     * @return PingEvent The unpacked PingEvent
     */
    auto unpackPingEvent(const game::network::NetworkData &data) -> events::PingEvent;

    /**
     * @brief Unpack NetworkData into a PongEvent
     *
     * @param data The network data to unpack
     * @return PongEvent The unpacked PongEvent
     */
    auto unpackPongEvent(const game::network::NetworkData &data) -> events::PongEvent;

    /**
     * @brief Unpack NetworkData into a ClientActionEvent
     *
     * @param data The network data to unpack
     * @return ClientActionEvent The unpacked ClientActionEvent
     */
    auto unpackClientActionEvent(const game::network::NetworkData &data) -> events::ClientActionEvent;

    /**
     * @brief Unpack NetworkData into a ReadyEvent
     *
     * @param data The network data to unpack
     * @return ReadyEvent The unpacked ReadyEvent
     */
    auto unpackReadyEvent(const game::network::NetworkData &data) -> events::ReadyEvent;

    /**
     * @brief Unpack NetworkData into a StartGameEvent
     *
     * @param data The network data to unpack
     * @return StartGameEvent The unpacked StartGameEvent
     */
    auto unpackStartGameEvent(const game::network::NetworkData &data) -> events::StartGameEvent;

    /**
     * @brief Unpack NetworkData into a FinishedGameEvent
     *
     * @param data The network data to unpack
     * @return FinishedGameEvent The unpacked FinishedGameEvent
     */
    auto unpackFinishedGameEvent(const game::network::NetworkData &data) -> events::FinishedGameEvent;

    /**
     * @brief Unpack NetworkData into an UpdateMetadataEvent
     *
     * @param data The network data to unpack
     * @return UpdateMetadataEvent The unpacked UpdateMetadataEvent
     */
    auto unpackUpdateMetadataEvent(const game::network::NetworkData &data) -> events::UpdateMetadataEvent;

    /**
     * @brief Unpack NetworkData into a SendMessageEvent
     *
     * @param data The network data to unpack
     * @return SendMessageEvent The unpacked SendMessageEvent
     */
    auto unpackSendMessageEvent(const game::network::NetworkData &data) -> events::SendMessageEvent;

    /**
     * @brief Unpack NetworkData into a SpawnEvent
     *
     * @param data The network data to unpack
     * @return SpawnEvent The unpacked SpawnEvent
     */
    auto unpackSpawnEntityEvent(const game::network::NetworkData &data) -> events::SpawnEntityEvent;

    /**
     * @brief Unpack NetworkData into a CollisionEvent
     *
     * @param data The network data to unpack
     * @return CollisionEvent The unpacked CollisionEvent
     */
    auto unpackCollisionEntityEvent(const game::network::NetworkData &data) -> events::CollisionEntityEvent;

    /**
     * @brief Unpack NetworkData into a KillEntityEvent
     *
     * @param data The network data to unpack
     * @return KillEntityEvent The unpacked KillEntityEvent
     */
    auto unpackKillEntityEvent(const game::network::NetworkData &data) -> events::KillEntityEvent;

    /**
     * @brief Unpack NetworkData into a MoveEntityEvent
     *
     * @param data The network data to unpack
     * @return MoveEntityEvent The unpacked MoveEntityEvent
     */
    auto unpackMoveEntityEvent(const game::network::NetworkData &data) -> events::MoveEntityEvent;
}
