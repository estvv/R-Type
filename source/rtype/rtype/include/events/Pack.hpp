/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Pack
*/

#pragma once

#include "events/AckConnectEvent.hpp"
#include "events/ConnectEvent.hpp"
#include "events/DisconnectEvent.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"
#include "events/MoveEntityEvent.hpp"
#include "events/InputEvent.hpp"
#include "network/NetworkData.hpp"
#include "protocol/GameProtocol.hpp"

namespace rtype::events
{
    /**
     * @brief Pack a PingEvent into NetworkData
     *
     * @param event The PingEvent to pack
     * @return game::network::NetworkData The packed network data
     */
    auto packPingEvent(const PingEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a PongEvent into NetworkData
     *
     * @param event The PongEvent to pack
     * @return game::network::NetworkData The packed network data
     */
    auto packPongEvent(const PongEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a ConnectEvent into NetworkData
     *
     * @param event The ConnectEvent to pack
     * @return game::network::NetworkData The packed network data
     */
    auto packConnectEvent(const ConnectEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack an AckConnectEvent into NetworkData
     *
     * @param event The AckConnectEvent to pack
     * @return game::network::NetworkData The packed network data
     */
    auto packAckConnectEvent(const AckConnectEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a DisconnectEvent into NetworkData
     *
     * @param event The DisconnectEvent to pack
     * @return game::network::NetworkData The packed network data
     */
    auto packDisconnectEvent(const DisconnectEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a SpawnEvent into NetworkData
     *
     * @param event The SpawnEvent to pack
     * @return game::network::NetworkData The packed network data
     */
    auto packSpawnEvent(const SpawnEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack a MoveEntityEvent into NetworkData
     *
     * @param event The MoveEntityEvent to pack
     * @return game::network::NetworkData The packed network data
     */
    auto packMoveEntityEvent(const MoveEntityEvent &event) -> game::network::NetworkData;

    /**
     * @brief Pack an InputEvent into NetworkData
     *
     * @param event The InputEvent to pack
     * @return game::network::NetworkData The packed network data
     */
    auto packInputEvent(const InputEvent &event) -> game::network::NetworkData;
}
