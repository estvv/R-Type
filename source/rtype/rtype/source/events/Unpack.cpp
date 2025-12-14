/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unpack.cpp
*/

#include "events/Unpack.hpp"

namespace rtype::events
{
    auto unpackPingEvent(const game::network::NetworkData &data) -> PingEvent
    {
        game::network::Packet packet = data.getPacket();
        int ms = -1;

        packet >> ms;

        return {rtype::events::EventOrigin::NETWORK, data.getEndpoint(), ms};
    }

    auto unpackPongEvent(const game::network::NetworkData &data) -> PongEvent
    {
        game::network::Packet packet = data.getPacket();
        int ms = -1;

        packet >> ms;

        return {rtype::events::EventOrigin::NETWORK, data.getEndpoint(), ms};
    }

    auto unpackConnectEvent(const game::network::NetworkData &data) -> ConnectEvent
    {
        game::network::Packet packet = data.getPacket();
        std::string playerUsername;

        packet >> playerUsername;

        return {rtype::events::EventOrigin::NETWORK, data.getEndpoint(), playerUsername};
    }

    auto unpackAckConnectEvent(const game::network::NetworkData &data) -> AckConnectEvent
    {
        game::network::Packet packet = data.getPacket();
        int playerId = -1;

        packet >> playerId;

        return {rtype::events::EventOrigin::NETWORK, data.getEndpoint(), playerId};
    }

    auto unpackDisconnectEvent(const game::network::NetworkData &data) -> DisconnectEvent
    {
        game::network::Packet packet = data.getPacket();
        int networkId = -1;

        packet >> networkId;

        return {rtype::events::EventOrigin::NETWORK, data.getEndpoint(), networkId};
    }

    auto unpackSpawnEvent(const game::network::NetworkData &data) -> SpawnEvent
    {
        game::network::Packet packet = data.getPacket();
        int networkId = -1;
        int id = -1;
        float x = -1;
        float y = -1;

        packet >> networkId >> id >> x >> y;

        return {rtype::events::EventOrigin::NETWORK, networkId, id, x, y};
    }

    auto unpackCollisionEvent(const game::network::NetworkData &data) -> CollisionEvent
    {
        game::network::Packet packet = data.getPacket();
        int networkId = -1;
        engine::ecs::Entity entityA{0};
        engine::ecs::Entity entityB{0};

        packet >> networkId >> entityA >> entityB;

        return {rtype::events::EventOrigin::NETWORK, networkId, entityA, entityB};
    }

    auto unpackKillEntityEvent(const game::network::NetworkData &data) -> KillEntityEvent
    {
        game::network::Packet packet = data.getPacket();
        int networkId = -1;

        packet >> networkId;

        return {rtype::events::EventOrigin::NETWORK, networkId};
    }

    auto unpackMoveEntityEvent(const game::network::NetworkData &data) -> MoveEntityEvent
    {
        game::network::Packet packet = data.getPacket();
        int networkId = -1;
        float x = -1;
        float y = -1;

        packet >> networkId >> x >> y;

        return {rtype::events::EventOrigin::NETWORK, networkId, x, y};
    }

    auto unpackInputEvent(const game::network::NetworkData &data) -> InputEvent
    {
        game::network::Packet packet = data.getPacket();
        int networkId = -1;
        uint8_t actionByte = 0;

        packet >> networkId >> actionByte;

        auto action = static_cast<rtype::enums::GameAction>(actionByte);

        return {rtype::events::EventOrigin::NETWORK, networkId, action};
    }
}
