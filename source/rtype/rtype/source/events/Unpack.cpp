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

        return {data.getEndpoint(), ms};
    }

    auto unpackPongEvent(const game::network::NetworkData &data) -> PongEvent
    {
        game::network::Packet packet = data.getPacket();
        int ms = -1;

        packet >> ms;

        return {data.getEndpoint(), ms};
    }

    auto unpackConnectEvent(const game::network::NetworkData &data) -> ConnectEvent
    {
        game::network::Packet packet = data.getPacket();
        std::string playerUsername;

        packet >> playerUsername;

        return {data.getEndpoint(), playerUsername};
    }

    auto unpackAckConnectEvent(const game::network::NetworkData &data) -> AckConnectEvent
    {
        return {data.getEndpoint()};
    }

    auto unpackDisconnectEvent(const game::network::NetworkData &data) -> DisconnectEvent
    {
        return {data.getEndpoint()};
    }

    auto unpackSpawnEvent(const game::network::NetworkData &data) -> SpawnEvent
    {
        game::network::Packet packet = data.getPacket();
        int networkId = -1;
        int id = -1;
        float x = -1;
        float y = -1;

        packet >> networkId >> id >> x >> y;

        return {networkId, id, x, y};
    }

    auto unpackMoveEntityEvent(const game::network::NetworkData &data) -> MoveEntityEvent
    {
        game::network::Packet packet = data.getPacket();
        float x = -1;
        float y = -1;

        packet >> x >> y;

        return {x, y};
    }
}
