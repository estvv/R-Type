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
        return {rtype::enums::EventOrigin::NETWORK, data.getEndpoint()};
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
        return {rtype::enums::EventOrigin::NETWORK, data.getEndpoint()};
    }

    auto unpackLobbyDataEvent(const game::network::NetworkData &data) -> events::LobbyDataEvent
    {
        LobbyDataPacket pkt = empty<LobbyDataPacket>();
        game::network::Packet packet = data.getPacket();

        packet >> pkt;
        return {enums::EventOrigin::NETWORK, 0, pkt.lobbyId, pkt.ownerId, std::string(pkt.name), pkt.currentPlayers};
    }

    auto unpackLeaderboardFetchEvent(const game::network::NetworkData &data) -> events::LeaderboardFetchEvent
    {
        LeaderboardFetchPacket pkt = empty<LeaderboardFetchPacket>();
        game::network::Packet packet = data.getPacket();

        packet >> pkt;
        return {enums::EventOrigin::NETWORK, data.getEndpoint()};
    }

    auto unpackLeaderboardDataEvent(const game::network::NetworkData &data) -> events::LeaderboardDataEvent
    {
        LeaderboardDataPacket pkt = empty<LeaderboardDataPacket>();
        game::network::Packet packet = data.getPacket();

        packet >> pkt;
        return {enums::EventOrigin::NETWORK, 0, std::string(pkt.playerName), pkt.gamesPlayed, pkt.gamesWon, pkt.gamesLost, pkt.bulletsFired, pkt.bulletsHit, pkt.winRate, pkt.accuracy, pkt.rank};
    }

    auto unpackLobbyCreateEvent(const game::network::NetworkData &data) -> events::LobbyCreateEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyCreatePacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.maxPlayers, std::string(pkt.name), data.getEndpoint()};
    }

    auto unpackLobbyCreateAckEvent(const game::network::NetworkData &data) -> events::LobbyCreateAckEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyCreateAckPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.status, pkt.lobbyId, data.getEndpoint()};
    }

    auto unpackLobbyDeleteEvent(const game::network::NetworkData &data) -> events::LobbyDeleteEvent
    {
        return {rtype::enums::EventOrigin::NETWORK, data.getEndpoint()};
    }

    auto unpackLobbyJoinEvent(const game::network::NetworkData &data) -> events::LobbyJoinEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyJoinPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.lobbyId, data.getEndpoint()};
    }

    auto unpackLobbyJoinAckEvent(const game::network::NetworkData &data) -> events::LobbyJoinAckEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyJoinAckPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, 0, pkt.status};
    }

    auto unpackLobbyLeaveEvent(const game::network::NetworkData &data) -> events::LobbyLeaveEvent
    {
        return {rtype::enums::EventOrigin::NETWORK, data.getEndpoint()};
    }

    auto unpackLobbyKickEvent(const game::network::NetworkData &data) -> events::LobbyKickEvent
    {
        game::network::Packet packet = data.getPacket();
        LobbyKickPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.kickedNetworkId, data.getEndpoint()};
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

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, std::string(pkt.message)};
    }

    auto unpackGameStartEvent(const game::network::NetworkData &data) -> events::GameStartEvent
    {
        game::network::Packet packet = data.getPacket();
        GameStartPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.mapId, data.getEndpoint()};
    }

    auto unpackGameAssignIdEvent(const game::network::NetworkData &data) -> events::GameAssignIdEvent
    {
        game::network::Packet packet = data.getPacket();
        GameAssignIdPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, 0, pkt.playerNetworkId};
    }

    auto unpackGameUpdateMetadataEvent(const game::network::NetworkData &data) -> events::GameUpdateMetadataEvent
    {
        game::network::Packet packet = data.getPacket();
        GameUpdateMetadataPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.playerNetworkId, pkt.score, pkt.latency, static_cast<std::string>(pkt.username), pkt.life};
    }

    auto unpackGameUpdateScrollEvent(const game::network::NetworkData &data) -> events::GameUpdateScrollEvent
    {
        game::network::Packet packet = data.getPacket();
        GameUpdateScrollPacket pkt = {};

        packet >> pkt;

        return {enums::EventOrigin::NETWORK, pkt.speed, pkt.offset};
    }

    auto unpackGameClientActionEvent(const game::network::NetworkData &data) -> events::GameClientActionEvent
    {
        game::network::Packet packet = data.getPacket();
        GameClientActionPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, static_cast<rtype::enums::GameAction>(pkt.gameAction), pkt.sequenceId, pkt.dt};
    }

    auto unpackGameFinishedEvent(const game::network::NetworkData &data) -> events::GameFinishedEvent
    {
        game::network::Packet packet = data.getPacket();
        GameFinishedPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.isWin != 0};
    }

    auto unpackEntitySpawnEvent(const game::network::NetworkData &data) -> events::EntitySpawnEvent
    {
        game::network::Packet packet = data.getPacket();
        EntitySpawnPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.ref};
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

    auto unpackEntityUpdatePositionEvent(const game::network::NetworkData &data) -> events::EntityUpdatePositionEvent
    {
        game::network::Packet packet = data.getPacket();
        EntityUpdatePositionPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.x, pkt.y, pkt.lastProcessedInputId};
    }

    auto unpackEntityUpdateVelocityEvent(const game::network::NetworkData &data) -> events::EntityUpdateVelocityEvent
    {
        game::network::Packet packet = data.getPacket();
        EntityUpdateVelocityPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.vx, pkt.vy};
    }

    auto unpackEntityUpdateScrollEvent(const game::network::NetworkData &data) -> events::EntityUpdateScrollEvent
    {
        game::network::Packet packet = data.getPacket();
        EntityUpdateScrollPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.speed, pkt.offset, pkt.stopX};
    }

    auto unpackEntityUpdateStateEvent(const game::network::NetworkData &data) -> events::EntityUpdateStateEvent
    {
        game::network::Packet packet = data.getPacket();
        EntityUpdateStatePacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, static_cast<enums::STATE_TYPE>(pkt.state)};
    }

    auto unpackEntityUpdateRectangleEvent(const game::network::NetworkData &data) -> events::EntityUpdateRectangleEvent
    {
        game::network::Packet packet = data.getPacket();
        EntityUpdateRectanglePacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.networkId, pkt.w, pkt.h};
    }

    auto unpackDevDirectConnectEvent(const game::network::NetworkData &data) -> events::DevDirectConnectEvent
    {
        game::network::Packet packet = data.getPacket();
        DevDirectConnectPacket pkt = {};

        packet >> pkt;

        return {rtype::enums::EventOrigin::NETWORK, pkt.mapId, data.getEndpoint()};
    }
}
