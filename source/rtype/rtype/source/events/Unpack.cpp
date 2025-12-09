/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Unpack
*/

#include "events/Unpack.hpp"

namespace rtype::events
{
    auto unpackPingEvent(const game::network::NetworkData &data) -> PingEvent
    {
        game::network::Packet packet = data.getPacket();
        std::string           message;

        packet >> message;

        return {data.getEndpoint(), message};
    }

    auto unpackPongEvent(const game::network::NetworkData &data) -> PongEvent
    {
        game::network::Packet packet = data.getPacket();
        std::string           message;

        packet >> message;

        return {data.getEndpoint(), message};
    }

    auto unpackSpawnEvent(const game::network::NetworkData &data) -> SpawnEvent
    {
        game::network::Packet packet = data.getPacket();
        int                   networkId;
        int                   id;
        float                 x;
        float                 y;

        packet >> networkId >> id >> x >> y;

        return {networkId, id, x, y};
    }
}
