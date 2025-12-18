/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Pack
*/

#include "network/Pack.hpp"

namespace rtype::network
{
    auto packConnectEvent(const events::ConnectEvent &event) -> game::network::NetworkData
    {
        ConnectPacket connectPacket = empty<ConnectPacket>();

        if (event.getPlayerUsername().length() > 32) {
            connectPacket.size = 32;
        } else {
            connectPacket.size = event.getPlayerUsername().length();
        }
        std::memcpy(connectPacket.username, event.getPlayerUsername().c_str(), connectPacket.size);

        return {event.getSender(), {static_cast<uint8_t>(rtype::protocol::OpCode::CONNECT), connectPacket}};
    }

    auto packAckConnectEvent(const events::AckConnectEvent &event) -> game::network::NetworkData
    {
        AckConnectPacket ackConnectPacket = empty<AckConnectPacket>();

        ackConnectPacket.networkId = event.getNetworkId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::CONNECT_ACK), ackConnectPacket}};
    }

    auto packDisconnectEvent(const events::DisconnectEvent &event) -> game::network::NetworkData
    {
        DisconnectPacket disconnectPacket = empty<DisconnectPacket>();

        disconnectPacket.networkId = event.getNetworkId();

        return {event.getSender(), {static_cast<uint8_t>(rtype::protocol::OpCode::DISCONNECT), disconnectPacket}};
    }

    auto packPingEvent(const events::PingEvent &event) -> game::network::NetworkData
    {
        PingPacket pingPacket = empty<PingPacket>();

        pingPacket.value = event.getValue();

        return {event.getSender(), {static_cast<uint8_t>(rtype::protocol::OpCode::PING), pingPacket}};
    }

    auto packPongEvent(const events::PongEvent &event) -> game::network::NetworkData
    {
        PongPacket pongPacket = empty<PongPacket>();

        pongPacket.value = event.getValue();

        return {event.getSender(), {static_cast<uint8_t>(rtype::protocol::OpCode::PONG), pongPacket}};
    }

    auto packClientActionEvent(const events::ClientActionEvent &event) -> game::network::NetworkData
    {
        ClientActionPacket clientActionPacket = empty<ClientActionPacket>();

        clientActionPacket.networkId = event.getNetworkId();
        clientActionPacket.gameAction = static_cast<uint8_t>(event.getAction());

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::CLIENT_ACTION), clientActionPacket}};
    }

    auto packReadyEvent(const events::ReadyEvent &) -> game::network::NetworkData
    {
        ReadyPacket readyPacket = empty<ReadyPacket>();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::READY), readyPacket}};
    }

    // auto packStartGame(const events::ReadyEvent &event) -> game::network::NetworkData
    // {
    //     ReadyPacket readyPacket = empty<ReadyPacket>();

    //     return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::READY), readyPacket}};
    // }

    auto packSpawnEntityEvent(const events::SpawnEntityEvent &event) -> game::network::NetworkData
    {
        SpawnEntityPacket spawnEntityPacket = empty<SpawnEntityPacket>();

        spawnEntityPacket.networkId = event.getNetworkId();
        spawnEntityPacket.ref = event.getRef();
        spawnEntityPacket.x = static_cast<int16_t>(event.getPosition().getX());
        spawnEntityPacket.y = static_cast<int16_t>(event.getPosition().getY());

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::SPAWN_ENTITY), spawnEntityPacket}};
    }

    auto packKillEntityEvent(const events::KillEntityEvent &event) -> game::network::NetworkData
    {
        KillEntityPacket killEntityPacket = empty<KillEntityPacket>();

        killEntityPacket.networkId = event.getNetworkId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::KILL_ENTITY), killEntityPacket}};
    }

    auto packCollisionEntityEvent(const events::CollisionEntityEvent &event) -> game::network::NetworkData
    {
        CollisionEntityPacket collisionEntityPacket = empty<CollisionEntityPacket>();

        collisionEntityPacket.networkIdA = event.getNetworkIdA();
        collisionEntityPacket.networkIdB = event.getNetworkIdB();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::COLLISION_ENTITY), collisionEntityPacket}};
    }

    auto packMoveEntityEvent(const events::MoveEntityEvent &event) -> game::network::NetworkData
    {
        MoveEntityPacket moveEntityPacket = empty<MoveEntityPacket>();

        moveEntityPacket.networkId = event.getNetworkId();
        moveEntityPacket.x = event.getPosition().getX();
        moveEntityPacket.y = event.getPosition().getY();
        moveEntityPacket.vx = event.getVelocity().getX();
        moveEntityPacket.vy = event.getVelocity().getY();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::MOVE_ENTITY), moveEntityPacket}};
    }
}
