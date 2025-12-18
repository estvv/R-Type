/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unpack
*/

#include "network/Unpack.hpp"

namespace rtype::network
{
    auto unpackConnectEvent(const game::network::NetworkData &data) -> events::ConnectEvent
    {
        game::network::Packet packet = data.getPacket();
        ConnectPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, data.getEndpoint(), {pkt.username, pkt.size}};
    }

    auto unpackAckConnectEvent(const game::network::NetworkData &data) -> events::AckConnectEvent
    {
        game::network::Packet packet = data.getPacket();
        AckConnectPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId};
    }

    auto unpackDisconnectEvent(const game::network::NetworkData &data) -> events::DisconnectEvent
    {
        game::network::Packet packet = data.getPacket();
        DisconnectPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, data.getEndpoint(), pkt.networkId};
    }

    auto unpackPingEvent(const game::network::NetworkData &data) -> events::PingEvent
    {
        game::network::Packet packet = data.getPacket();
        PingPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, data.getEndpoint(), pkt.value};
    }

    auto unpackPongEvent(const game::network::NetworkData &data) -> events::PongEvent
    {
        game::network::Packet packet = data.getPacket();
        PongPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, data.getEndpoint(), pkt.value};
    }

    auto unpackClientActionEvent(const game::network::NetworkData &data) -> events::ClientActionEvent
    {
        game::network::Packet packet = data.getPacket();
        ClientActionPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, static_cast<rtype::enums::GameAction>(pkt.gameAction)};
    }

    auto unpackReadyEvent(const game::network::NetworkData &data) -> events::ReadyEvent
    {
        game::network::Packet packet = data.getPacket();
        ReadyPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK};
    }

    auto unpackStartGameEvent(const game::network::NetworkData &data) -> events::StartGameEvent
    {
        game::network::Packet packet = data.getPacket();
        StartGamePacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.numberOfPlayers}; //! TODO FIX AVC VRAIS VALEURS PROTOCOLES
    }

    auto unpackFinishedGameEvent(const game::network::NetworkData &data) -> events::FinishedGameEvent
    {
        game::network::Packet packet = data.getPacket();
        FinishedGamePacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK};
    }

    auto unpackUpdateMetadataEvent(const game::network::NetworkData &data) -> events::UpdateMetadataEvent
    {
        game::network::Packet packet = data.getPacket();
        UpdateMetadataPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.playerNetworkId, pkt.score, pkt.latency};
    }

    auto unpackSendMessageEvent(const game::network::NetworkData &data) -> events::SendMessageEvent
    {
        game::network::Packet packet = data.getPacket();
        SendMessagePacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.playerNetworkId, std::string(pkt.message, pkt.size)};
    }

    auto unpackSpawnEntityEvent(const game::network::NetworkData &data) -> events::SpawnEntityEvent
    {
        game::network::Packet packet = data.getPacket();
        SpawnEntityPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.ref, pkt.x, pkt.y};
    }

    auto unpackCollisionEntityEvent(const game::network::NetworkData &data) -> events::CollisionEntityEvent
    {
        game::network::Packet packet = data.getPacket();
        CollisionEntityPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkIdA, pkt.networkIdB};
    }

    auto unpackKillEntityEvent(const game::network::NetworkData &data) -> events::KillEntityEvent
    {
        game::network::Packet packet = data.getPacket();
        KillEntityPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId};
    }

    auto unpackMoveEntityEvent(const game::network::NetworkData &data) -> events::MoveEntityEvent
    {
        game::network::Packet packet = data.getPacket();
        MoveEntityPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.x, pkt.y, pkt.vx, pkt.vy};
    }
}
