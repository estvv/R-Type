/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Unpack
*/

#pragma once

#include "events/ConnectEvent.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"
#include "network/NetworkData.hpp"

namespace rtype::events
{
    auto unpackPingEvent(const game::network::NetworkData &data) -> PingEvent;

    auto unpackPongEvent(const game::network::NetworkData &data) -> PongEvent;

    auto unpackConnectEvent(const game::network::NetworkData &data) -> ConnectEvent;

    auto unpackSpawnEvent(const game::network::NetworkData &data) -> SpawnEvent;
}
