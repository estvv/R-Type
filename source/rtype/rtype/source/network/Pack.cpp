/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Pack
*/

#include "network/Pack.hpp"
#include <cmath>

namespace rtype::network
{
    auto packNetworkConnectEvent(const events::NetworkConnectEvent &event) -> game::network::NetworkData
    {
        NetworkConnectPacket packet = empty<NetworkConnectPacket>();

        std::memset(packet.username, 0, sizeof(packet.username));
        std::memcpy(packet.username, event.getUsername().c_str(), std::min(event.getUsername().size(), sizeof(packet.username) - 1));

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::NETWORK_CONNECT), packet, true}};
    }

    auto packNetworkConnectAckEvent(const events::NetworkConnectAckEvent &event) -> game::network::NetworkData
    {
        NetworkConnectAckPacket packet = empty<NetworkConnectAckPacket>();

        packet.networkId = event.getNetworkId();

        return {event.getEndpoint(), {static_cast<uint8_t>(rtype::protocol::OpCode::NETWORK_CONNECT_ACK), packet, true}};
    }

    auto packNetworkDisconnectEvent(const events::NetworkDisconnectEvent &event) -> game::network::NetworkData
    {
        NetworkDisconnectPacket packet = empty<NetworkDisconnectPacket>();

        return {event.getIssuer(), {static_cast<uint8_t>(rtype::protocol::OpCode::NETWORK_DISCONNECT), packet, true}};
    }

    auto packNetworkPingEvent(const events::NetworkPingEvent &event) -> game::network::NetworkData
    {
        NetworkPingPacket packet = empty<NetworkPingPacket>();

        packet.value = event.getValue();

        return {event.getSender(), {static_cast<uint8_t>(rtype::protocol::OpCode::NETWORK_PING), packet}};
    }

    auto packNetworkPongEvent(const events::NetworkPongEvent &event) -> game::network::NetworkData
    {
        NetworkPongPacket packet = empty<NetworkPongPacket>();

        packet.value = event.getValue();

        return {event.getSender(), {static_cast<uint8_t>(rtype::protocol::OpCode::NETWORK_PONG), packet}};
    }

    auto packLobbyFetchEvent(const events::LobbyFetchEvent &) -> game::network::NetworkData
    {
        LobbyFetchPacket packet;
        std::memset(&packet, 0, sizeof(LobbyFetchPacket));

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_FETCH), packet, true}};
    }

    auto packLobbyDataEvent(const events::LobbyDataEvent &event) -> game::network::NetworkData
    {
        LobbyDataPacket packet = empty<LobbyDataPacket>();

        packet.lobbyId = event.getLobbyId();
        packet.ownerId = event.getOwnerId();
        packet.currentPlayers = event.getCurrentPlayers();

        std::memset(packet.name, 0, sizeof(packet.name));
        std::memcpy(packet.name, event.getName().c_str(), std::min(event.getName().size(), sizeof(packet.name) - 1));

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_DATA), packet, true}};
    }

    auto packLeaderboardFetchEvent(const events::LeaderboardFetchEvent &) -> game::network::NetworkData
    {
        LeaderboardFetchPacket packet = empty<LeaderboardFetchPacket>();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LEADERBOARD_FETCH), packet, true}};
    }

    auto packLeaderboardDataEvent(const events::LeaderboardDataEvent &event) -> game::network::NetworkData
    {
        LeaderboardDataPacket packet = empty<LeaderboardDataPacket>();

        std::memset(packet.playerName, 0, sizeof(packet.playerName));
        std::memcpy(packet.playerName, event.getPlayerName().c_str(), std::min(event.getPlayerName().size(), sizeof(packet.playerName) - 1));
        packet.gamesPlayed = event.getGamesPlayed();
        packet.gamesWon = event.getGamesWon();
        packet.gamesLost = event.getGamesLost();
        packet.bulletsFired = event.getBulletsFired();
        packet.bulletsHit = event.getBulletsHit();
        packet.winRate = event.getWinRate();
        packet.accuracy = event.getAccuracy();
        packet.rank = event.getRank();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LEADERBOARD_DATA), packet, true}};
    }

    auto packLobbyCreateEvent(const events::LobbyCreateEvent &event) -> game::network::NetworkData
    {
        LobbyCreatePacket packet = empty<LobbyCreatePacket>();

        packet.maxPlayers = event.getMaxPlayers();

        std::memset(packet.name, 0, sizeof(packet.name));
        std::memcpy(packet.name, event.getLobbyName().c_str(), std::min(event.getLobbyName().size(), sizeof(packet.name) - 1));

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_CREATE), packet, true}};
    }

    auto packLobbyCreateAckEvent(const events::LobbyCreateAckEvent &event) -> game::network::NetworkData
    {
        LobbyCreateAckPacket packet = empty<LobbyCreateAckPacket>();

        packet.status = event.getStatus();
        packet.lobbyId = event.getLobbyId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_CREATE_ACK), packet, true}};
    }

    auto packLobbyDeleteEvent(const events::LobbyDeleteEvent &) -> game::network::NetworkData
    {
        LobbyDeletePacket packet;
        std::memset(&packet, 0, sizeof(LobbyDeletePacket));

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_DELETE), packet, true}};
    }

    auto packLobbyJoinEvent(const events::LobbyJoinEvent &event) -> game::network::NetworkData
    {
        LobbyJoinPacket packet = empty<LobbyJoinPacket>();

        packet.lobbyId = event.getLobbyId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_JOIN), packet, true}};
    }

    auto packLobbyJoinAckEvent(const events::LobbyJoinAckEvent &event) -> game::network::NetworkData
    {
        LobbyJoinAckPacket packet = empty<LobbyJoinAckPacket>();

        packet.status = event.getStatus();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_JOIN_ACK), packet, true}};
    }

    auto packLobbyLeaveEvent(const events::LobbyLeaveEvent &) -> game::network::NetworkData
    {
        LobbyLeavePacket packet;
        std::memset(&packet, 0, sizeof(LobbyLeavePacket));

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_LEAVE), packet, true}};
    }

    auto packLobbyKickEvent(const events::LobbyKickEvent &event) -> game::network::NetworkData
    {
        LobbyKickPacket packet = empty<LobbyKickPacket>();

        packet.kickedNetworkId = event.getKickedNetworkId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_KICK), packet, true}};
    }

    auto packLobbyPlayerEvent(const events::LobbyPlayerEvent &event) -> game::network::NetworkData
    {
        LobbyPlayerPacket packet = empty<LobbyPlayerPacket>();

        packet.networkId = event.getNetworkId();
        packet.state = static_cast<uint8_t>(event.getStatus());

        std::memset(packet.username, 0, sizeof(packet.username));
        std::memcpy(packet.username, event.getUsername().c_str(), std::min(event.getUsername().size(), sizeof(packet.username) - 1));

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_PLAYER), packet, true}};
    }

    auto packLobbyReadyEvent(const events::LobbyReadyEvent &event) -> game::network::NetworkData
    {
        LobbyReadyPacket packet = empty<LobbyReadyPacket>();

        packet.networkId = event.getNetworkId();
        packet.isReady = event.getIsReady() ? 1 : 0;

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_READY), packet, true}};
    }

    auto packLobbyMessageEvent(const events::LobbyMessageEvent &event) -> game::network::NetworkData
    {
        LobbyMessagePacket packet = empty<LobbyMessagePacket>();

        packet.networkId = event.getSenderNetworkId();

        std::memset(packet.message, 0, sizeof(packet.message));
        std::memcpy(packet.message, event.getMessage().c_str(), std::min(event.getMessage().size(), sizeof(packet.message) - 1));

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_MESSAGE), packet, true}};
    }

    auto packGameStartEvent(const events::GameStartEvent &event) -> game::network::NetworkData
    {
        GameStartPacket packet = empty<GameStartPacket>();

        packet.mapId = event.getMapId();

        return {event.getEndpoint(), {static_cast<uint8_t>(rtype::protocol::OpCode::GAME_START), packet, true}};
    }

    auto packGameAssignIdEvent(const events::GameAssignIdEvent &event) -> game::network::NetworkData
    {
        GameAssignIdPacket packet = empty<GameAssignIdPacket>();

        packet.playerNetworkId = event.getPlayerNetworkId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::GAME_ASSIGN_ID), packet, true}};
    }

    auto packGameUpdateMetadataEvent(const events::GameUpdateMetadataEvent &event) -> game::network::NetworkData
    {
        GameUpdateMetadataPacket packet = empty<GameUpdateMetadataPacket>();

        packet.playerNetworkId = event.getNetworkId();
        packet.latency = event.getLatency();
        packet.score = event.getScore();
        std::memset(packet.username, 0, sizeof(packet.username));
        std::memcpy(packet.username, event.getUsername().c_str(), std::min(event.getUsername().size(), sizeof(packet.username) - 1));
        packet.life = event.getLife();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::GAME_UPDATE_METADATA), packet}};
    }

    auto packGameUpdateScrollEvent(const events::GameUpdateScrollEvent &event) -> game::network::NetworkData
    {
        GameUpdateScrollPacket packet = empty<GameUpdateScrollPacket>();

        packet.speed = event.getSpeed();
        packet.offset = event.getOffset();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::GAME_UPDATE_SCROLL), packet, true}};
    }

    auto packGameClientActionEvent(const events::GameClientActionEvent &event) -> game::network::NetworkData
    {
        GameClientActionPacket packet = empty<GameClientActionPacket>();

        packet.networkId = event.getNetworkId();
        packet.gameAction = static_cast<uint8_t>(event.getAction());
        packet.sequenceId = event.getSequenceId();
        packet.dt = event.getDt();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::GAME_CLIENT_ACTION), packet, true}};
    }

    auto packGameFinishedEvent(const events::GameFinishedEvent &event) -> game::network::NetworkData
    {
        GameFinishedPacket packet = empty<GameFinishedPacket>();

        packet.isWin = event.getIsWin() ? 1 : 0;

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::GAME_FINISHED), packet, true}};
    }

    auto packEntitySpawnEvent(const events::EntitySpawnEvent &event) -> game::network::NetworkData
    {
        EntitySpawnPacket packet = empty<EntitySpawnPacket>();

        packet.networkId = event.getNetworkId();
        packet.ref = event.getRef();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::ENTITY_SPAWN), packet, true}};
    }

    auto packEntityCollisionEvent(const events::EntityCollisionEvent &event) -> game::network::NetworkData
    {
        EntityCollisionPacket packet = empty<EntityCollisionPacket>();

        packet.networkIdA = event.getNetworkIdA();
        packet.networkIdB = event.getNetworkIdB();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::ENTITY_COLLISION), packet, true}};
    }

    auto packEntityKillEvent(const events::EntityKillEvent &event) -> game::network::NetworkData
    {
        EntityKillPacket packet = empty<EntityKillPacket>();

        packet.networkId = event.getNetworkId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::ENTITY_KILL), packet, true}};
    }

    auto packEntityUpdatePositionEvent(const events::EntityUpdatePositionEvent &event) -> game::network::NetworkData
    {
        EntityUpdatePositionPacket packet = empty<EntityUpdatePositionPacket>();

        packet.networkId = event.getNetworkId();
        packet.x = static_cast<int16_t>(std::round(event.getPosition().getX()));
        packet.y = static_cast<int16_t>(std::round(event.getPosition().getY()));
        packet.lastProcessedInputId = event.getLastProcessedInputId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::ENTITY_UPDATE_POSITION), packet}};
    }

    auto packEntityUpdateVelocityEvent(const events::EntityUpdateVelocityEvent &event) -> game::network::NetworkData
    {
        EntityUpdateVelocityPacket packet = empty<EntityUpdateVelocityPacket>();

        packet.networkId = event.getNetworkId();
        packet.vx = event.getVelocity().getX();
        packet.vy = event.getVelocity().getY();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::ENTITY_UPDATE_VELOCITY), packet}};
    }

    auto packEntityUpdateRectangleEvent(const events::EntityUpdateRectangleEvent &event) -> game::network::NetworkData
    {
        EntityUpdateRectanglePacket packet = empty<EntityUpdateRectanglePacket>();

        packet.networkId = event.getNetworkId();
        packet.w = event.getSize().getX();
        packet.h = event.getSize().getY();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::ENTITY_UPDATE_RECTANGLE), packet}};
    }

    auto packEntityUpdateScrollEvent(const events::EntityUpdateScrollEvent &event) -> game::network::NetworkData
    {
        EntityUpdateScrollPacket packet = empty<EntityUpdateScrollPacket>();

        packet.networkId = event.getNetworkId();
        packet.speed = event.getSpeed();
        packet.offset = event.getOffset();
        packet.stopX = event.getStopX();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::ENTITY_UPDATE_SCROLL), packet, true}};
    }

    auto packEntityUpdateStateEvent(const events::EntityUpdateStateEvent &event) -> game::network::NetworkData
    {
        EntityUpdateStatePacket packet = empty<EntityUpdateStatePacket>();

        packet.networkId = event.getNetworkId();
        packet.state = static_cast<uint8_t>(event.getState());

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::ENTITY_UPDATE_STATE), packet, true}};
    }

    auto packDevDirectConnectEvent(const events::DevDirectConnectEvent &event) -> game::network::NetworkData
    {
        DevDirectConnectPacket packet = empty<DevDirectConnectPacket>();

        packet.mapId = event.getMapId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::DEV_DIRECT_CONNECT), packet, true}};
    }
}
