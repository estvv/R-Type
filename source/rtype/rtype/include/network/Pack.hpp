/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Pack
*/

#pragma once

#include "events/Events.hpp"
#include "network/Packets.hpp"
#include "enums/OpCode.hpp"
#include "network/NetworkData.hpp"

namespace rtype::network
{
    /**
     * @brief Pack a ConnectEvent into NetworkData
     *
     * @param event The ConnectEvent to pack
     * @return The packed network data
     */
    auto packConnectEvent(const events::ConnectEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack an AckConnectEvent into NetworkData
     *
     * @param event The AckConnectEvent to pack
     * @return The packed network data
     */
    auto packAckConnectEvent(const events::AckConnectEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a DisconnectEvent into NetworkData
     *
     * @param event The DisconnectEvent to pack
     * @return The packed network data
     */
    auto packDisconnectEvent(const events::DisconnectEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a PingEvent into NetworkData
     *
     * @param event The PingEvent to pack
     * @return The packed network data
     */
    auto packPingEvent(const events::PingEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a PongEvent into NetworkData
     *
     * @param event The PongEvent to pack
     * @return The packed network data
     */
    auto packPongEvent(const events::PongEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a ClientActionEvent into NetworkData
     *
     * @param event The ClientActionEvent to pack
     * @return The packed network data
     */
    auto packClientActionEvent(const events::ClientActionEvent &event) -> game::network::NetworkData;

    auto packReadyEvent(const events::ReadyEvent &event) -> game::network::NetworkData;

    auto packStartGameEvent(const events::StartGameEvent &event) -> game::network::NetworkData;

    auto packFinishedGameEvent(const events::FinishedGameEvent &event) -> game::network::NetworkData;

    auto packUpdateMetadataEvent(const events::UpdateMetadataEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a SpawnEvent into NetworkData
     *
     * @param event The SpawnEvent to pack
     * @return The packed network data
     */
    auto packSpawnEntityEvent(const events::SpawnEntityEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a CollisionEvent into NetworkData
     *
     * @param event
     * @return game::network::NetworkData
     */
    auto packCollisionEntityEvent(const events::CollisionEntityEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a KillEntityEvent into NetworkData
     *
     * @param event The KillEntityEvent to pack
     * @return The packed network data
     */
    auto packKillEntityEvent(const events::KillEntityEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a MoveEntityEvent into NetworkData
     *
     * @param event The MoveEntityEvent to pack
     * @return The packed network data
     */
    auto packMoveEntityEvent(const events::MoveEntityEvent &event) -> game::network::NetworkData;
}
