/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Unpack
*/

#pragma once

#include "events/AckConnectEvent.hpp"
#include "events/ConnectEvent.hpp"
#include "events/DisconnectEvent.hpp"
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
}
