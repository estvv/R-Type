/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Pack
*/

#include "events/Pack.hpp"

namespace rtype::events
{
    auto packPingEvent(const PingEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::PING));

        packet << event.getMS();

        return {event.getSender(), packet};
    }

    auto packPongEvent(const PongEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::PONG));

        packet << event.getMS();

        return {event.getSender(), packet};
    }

    auto packConnectEvent(const ConnectEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::CONNECT));

        packet << event.getPlayerUsername();

        return {event.getSender(), packet};
    }

    auto packAckConnectEvent(const AckConnectEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::CONNECT_ACK));

        packet << event.getNetworkId();

        return {event.getSender(), packet};
    }

    auto packDisconnectEvent(const DisconnectEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::DISCONNECT));

        packet << event.getNetworkId();

        return {event.getSender(), packet};
    }

    auto packSpawnEvent(const SpawnEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::SPAWN_ENTITY));

        packet << event.getNetworkId() << event.getID() << event.getPosition().getX() << event.getPosition().getY();

        return {{}, packet};
    }

    auto packKillEntityEvent(const KillEntityEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::KILL_ENTITY));

        packet << event.getNetworkId();

        return {{}, packet};
    }

    auto packMoveEntityEvent(const MoveEntityEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::MOVE_ENTITY));

        packet << event.getNetworkId() << event.getVelocity().getX() << event.getVelocity().getY();

        return {{}, packet};
    }

    auto packInputEvent(const InputEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::INPUT));

        packet << event.getNetworkId() << static_cast<uint8_t>(event.getAction());

        return {{}, packet};
    }

    auto packCollisionEvent(const CollisionEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::COLLISION));

        packet << event.getEntityA() << event.getEntityB();

        return {{}, packet};
    }

    auto packDeathEvent(const DeathEvent &event) -> game::network::NetworkData
    {
        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::DESTROY_ENTITY));

        packet << event.getNetworkId();

        return {{}, packet};
    }
}
