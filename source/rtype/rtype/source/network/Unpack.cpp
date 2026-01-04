/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unpack
*/

#include "network/Unpack.hpp"

namespace rtype::network
{
    auto unpackNetworkConnectEvent(const game::network::NetworkData &data) -> events::NetworkConnectEvent
    {
        game::network::Packet packet = data.getPacket();
        NetworkConnectPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, static_cast<std::string>(pkt.username), data.getEndpoint()};
    }

    auto unpackNetworkConnectAckEvent(const game::network::NetworkData &data) -> events::NetworkConnectAckEvent
    {
        game::network::Packet packet = data.getPacket();
        NetworkConnectAckPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, data.getEndpoint()};
    }

    auto unpackNetworkDisconnectEvent(const game::network::NetworkData &data) -> events::NetworkDisconnectEvent
    {
        game::network::Packet packet = data.getPacket();
        NetworkDisconnectPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, data.getEndpoint(), pkt.networkId};
    }

    auto unpackNetworkPingEvent(const game::network::NetworkData &data) -> events::NetworkPingEvent
    {
        game::network::Packet packet = data.getPacket();
        NetworkPingPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, data.getEndpoint(), pkt.value};
    }

    auto unpackNetworkPongEvent(const game::network::NetworkData &data) -> events::NetworkPongEvent
    {
        game::network::Packet packet = data.getPacket();
        NetworkPongPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, data.getEndpoint(), pkt.value};
    }

    auto unpackLobbyFetchEvent(const game::network::NetworkData &data) -> events::LobbyFetchEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyFetchPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId};
    }

    auto unpackLobbyFetchAckEvent(const game::network::NetworkData &data) -> events::LobbyFetchAckEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyFetchAckPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.lobbyCount};
    }

    auto unpackLobbyCreateEvent(const game::network::NetworkData &data) -> events::LobbyCreateEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyCreatePacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.maxPlayers, std::string(pkt.name), std::string(pkt.password)};
    }

    auto unpackLobbyCreateAckEvent(const game::network::NetworkData &data) -> events::LobbyCreateAckEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyCreateAckPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, 0, pkt.status, pkt.lobbyId};
    }

    auto unpackLobbyDeleteEvent(const game::network::NetworkData &data) -> events::LobbyDeleteEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyDeletePacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId};
    }

    auto unpackLobbyJoinEvent(const game::network::NetworkData &data) -> events::LobbyJoinEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyJoinPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.lobbyId, static_cast<std::string>(pkt.password)};
    }

    auto unpackLobbyJoinAckEvent(const game::network::NetworkData &data) -> events::LobbyJoinAckEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyJoinAckPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.status};
    }

    auto unpackLobbyLeaveEvent(const game::network::NetworkData &data) -> events::LobbyLeaveEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyLeavePacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId};
    }

    auto unpackLobbyKickEvent(const game::network::NetworkData &data) -> events::LobbyKickEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyKickPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.ownerNetworkId, pkt.kickedNetworkId};
    }

    auto unpackLobbyPlayerEvent(const game::network::NetworkData &data) -> events::LobbyPlayerEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyPlayerPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, static_cast<rtype::enums::LobbyPlayerStatus>(pkt.state), static_cast<std::string>(pkt.username)};
    }

    auto unpackLobbyReadyEvent(const game::network::NetworkData &data) -> events::LobbyReadyEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyReadyPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.isReady != 0};
    }

    auto unpackLobbyMessageEvent(const game::network::NetworkData &data) -> events::LobbyMessageEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyMessagePacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.playerNetworkId, std::string(pkt.message)};
    }

    auto unpackLobbyStatusEvent(const game::network::NetworkData &data) -> events::LobbyStatusEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyStatusPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.lobbyId, static_cast<std::string>(pkt.lobbyName), pkt.isPrivate != 0, pkt.ownerNetworkId, pkt.currentPlayers};
    }

    auto unpackGameStartEvent(const game::network::NetworkData &data) -> events::GameStartEvent
    {
        game::network::Packet packet = data.getPacket();
        GameStartPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.mapId};
    }

    auto unpackGameUpdateMetadataEvent(const game::network::NetworkData &data) -> events::GameUpdateMetadataEvent
    {
        game::network::Packet packet = data.getPacket();
        GameUpdateMetadataPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.playerNetworkId, pkt.score, pkt.latency};
    }

    auto unpackGameClientActionEvent(const game::network::NetworkData &data) -> events::GameClientActionEvent
    {
        game::network::Packet packet = data.getPacket();
        GameClientActionPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, static_cast<rtype::enums::GameAction>(pkt.gameAction)};
    }

    auto unpackGameFinishedEvent(const game::network::NetworkData &data) -> events::GameFinishedEvent
    {
        game::network::Packet packet = data.getPacket();
        GameFinishedPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK};
    }

    auto unpackEntitySpawnEvent(const game::network::NetworkData &data) -> events::EntitySpawnEvent
    {
        game::network::Packet packet = data.getPacket();
        EntitySpawnPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.ref, pkt.x, pkt.y, pkt.vx, pkt.vy};
    }

    auto unpackEntityCollisionEvent(const game::network::NetworkData &data) -> events::EntityCollisionEvent
    {
        game::network::Packet packet = data.getPacket();
        EntityCollisionPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkIdA, pkt.networkIdB};
    }

    auto unpackEntityKillEvent(const game::network::NetworkData &data) -> events::EntityKillEvent
    {
        game::network::Packet packet = data.getPacket();
        EntityKillPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId};
    }

    auto unpackEntityMoveEvent(const game::network::NetworkData &data) -> events::EntityMoveEvent
    {
        game::network::Packet packet = data.getPacket();
        EntityMovePacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.x, pkt.y, pkt.vx, pkt.vy};
    }

    auto unpackDevDirectConnectEvent(const game::network::NetworkData &data) -> events::DevDirectConnectEvent
    {
        game::network::Packet packet = data.getPacket();
        DevDirectConnectPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.mapId, data.getEndpoint()};
    }
}
