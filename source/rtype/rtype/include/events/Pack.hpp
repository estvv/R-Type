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
#include "network/NetworkData.hpp"
#include "protocol/GameProtocol.hpp"

namespace rtype::events
{
    auto packPingEvent(const PingEvent &event) -> game::network::NetworkData;

    auto packPongEvent(const PongEvent &event) -> game::network::NetworkData;

    auto packConnectEvent(const ConnectEvent &event) -> game::network::NetworkData;

    auto packAckConnectEvent(const AckConnectEvent &event) -> game::network::NetworkData;

    auto packDisconnectEvent(const DisconnectEvent &event) -> game::network::NetworkData;

    auto packSpawnEvent(const SpawnEvent &event) -> game::network::NetworkData;
}
