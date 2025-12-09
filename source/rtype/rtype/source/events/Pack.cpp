/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Pack
*/

#include "events/Pack.hpp"

namespace rtype::events
{
    auto packPingEvent(const PingEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::PING));

        packet << event.getMessage();

        return {event.getSender(), packet};
    }

    auto packPongEvent(const PongEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::PONG));

        packet << event.getMessage();

        return {event.getSender(), packet};
    }

    auto packSpawnEvent(const SpawnEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::SPAWN_ENTITY));

        packet << event.getNetworkID() << event.getID() << event.getPosition().getX() << event.getPosition().getY();

        return {{}, packet};
    }
}
