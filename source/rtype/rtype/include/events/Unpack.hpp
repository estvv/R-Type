/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unpack.hpp
*/

#pragma once

#include "enums/GameAction.hpp"
#include "events/AckConnectEvent.hpp"
#include "events/CollisionEvent.hpp"
#include "events/ConnectEvent.hpp"
#include "events/DisconnectEvent.hpp"
#include "events/InputEvent.hpp"
#include "events/KillEntityEvent.hpp"
#include "events/MoveEntityEvent.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"

#include "network/NetworkData.hpp"

namespace rtype::events
{
    /**
     * @brief Unpack NetworkData into a PingEvent
     *
     * @param data The network data to unpack
     * @return PingEvent The unpacked PingEvent
     */
    auto unpackPingEvent(const game::network::NetworkData &data) -> PingEvent;

    /**
     * @brief Unpack NetworkData into a PongEvent
     *
     * @param data The network data to unpack
     * @return PongEvent The unpacked PongEvent
     */
    auto unpackPongEvent(const game::network::NetworkData &data) -> PongEvent;

    /**
     * @brief Unpack NetworkData into a ConnectEvent
     *
     * @param data The network data to unpack
     * @return ConnectEvent The unpacked ConnectEvent
     */
    auto unpackConnectEvent(const game::network::NetworkData &data) -> ConnectEvent;

    /**
     * @brief Unpack NetworkData into an AckConnectEvent
     *
     * @param data The network data to unpack
     * @return AckConnectEvent The unpacked AckConnectEvent
     */
    auto unpackAckConnectEvent(const game::network::NetworkData &data) -> AckConnectEvent;

    /**
     * @brief Unpack NetworkData into a DisconnectEvent
     *
     * @param data The network data to unpack
     * @return DisconnectEvent The unpacked DisconnectEvent
     */
    auto unpackDisconnectEvent(const game::network::NetworkData &data) -> DisconnectEvent;

    /**
     * @brief Unpack NetworkData into a SpawnEvent
     *
     * @param data The network data to unpack
     * @return SpawnEvent The unpacked SpawnEvent
     */
    auto unpackSpawnEvent(const game::network::NetworkData &data) -> SpawnEvent;

    /**
     * @brief Unpack NetworkData into a CollisionEvent
     *
     * @param data The network data to unpack
     * @return CollisionEvent The unpacked CollisionEvent
     */
    auto unpackCollisionEvent(const game::network::NetworkData &data) -> CollisionEvent;

    /**
     * @brief Unpack NetworkData into a KillEntityEvent
     *
     * @param data The network data to unpack
     * @return KillEntityEvent The unpacked KillEntityEvent
     */
    auto unpackKillEntityEvent(const game::network::NetworkData &data) -> KillEntityEvent;

    /**
     * @brief Unpack NetworkData into a MoveEntityEvent
     *
     * @param data The network data to unpack
     * @return MoveEntityEvent The unpacked MoveEntityEvent
     */
    auto unpackMoveEntityEvent(const game::network::NetworkData &data) -> MoveEntityEvent;

    /**
     * @brief Unpack NetworkData into a InputEvent
     *
     * @param data The network data to unpack
     * @return InputEvent The unpacked InputEvent
     */
    auto unpackInputEvent(const game::network::NetworkData &data) -> InputEvent;
}
