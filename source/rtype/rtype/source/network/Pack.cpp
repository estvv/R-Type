/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Pack
*/

#include "network/Pack.hpp"

namespace rtype::network
{
    auto packNetworkConnectEvent(const events::NetworkConnectEvent &event) -> game::network::NetworkData
    {
        NetworkConnectPacket packet = empty<NetworkConnectPacket>();

        std::strncpy(packet.username, event.getPlayerUsername().c_str(), sizeof(packet.username) - 1);
        packet.username[sizeof(packet.username) - 1] = '\0';

        return {event.getSender(), {static_cast<uint8_t>(rtype::protocol::OpCode::NETWORK_CONNECT), packet}};
    }

    auto packNetworkConnectAckEvent(const events::NetworkConnectAckEvent &event) -> game::network::NetworkData
    {
        NetworkConnectAckPacket packet = empty<NetworkConnectAckPacket>();

        packet.networkId = event.getNetworkId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::NETWORK_CONNECT_ACK), packet}};
    }

    auto packNetworkDisconnectEvent(const events::NetworkDisconnectEvent &event) -> game::network::NetworkData
    {
        NetworkDisconnectPacket packet = empty<NetworkDisconnectPacket>();

        packet.networkId = event.getNetworkId();

        return {event.getSender(), {static_cast<uint8_t>(rtype::protocol::OpCode::NETWORK_DISCONNECT), packet}};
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

    auto packLobbyFetchEvent(const events::LobbyFetchEvent &event) -> game::network::NetworkData
    {
        LobbyFetchPacket packet = empty<LobbyFetchPacket>();

        packet.networkId = event.getNetworkId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_FETCH), packet}};
    }

    auto packLobbyFetchAckEvent(const events::LobbyFetchAckEvent &event) -> game::network::NetworkData
    {
        LobbyFetchAckPacket packet = empty<LobbyFetchAckPacket>();

        packet.lobbyCount = event.getLobbyCounter();

        for (const auto &lobby : event.getLobbies()) {
            LobbyInfoPacket info = empty<LobbyInfoPacket>();

            info.id = lobby.id;
            info.currentPlayers = lobby.currentPlayers;
            info.maxPlayers = lobby.maxPlayers;

            std::strncpy(info.name, lobby.name.c_str(), sizeof(info.name) - 1);
            info.name[sizeof(info.name) - 1] = '\0';

            std::memcpy(&packet.lobbies[packet.lobbyCount - 1], &info, sizeof(LobbyInfoPacket)); // TODO malloc ?
        }

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_FETCH_ACK), packet}};
    }

    auto packLobbyCreateEvent(const events::LobbyCreateEvent &event) -> game::network::NetworkData
    {
        LobbyCreatePacket packet = empty<LobbyCreatePacket>();

        packet.networkId = event.getNetworkId();
        packet.maxPlayers = event.getMaxPlayers();

        std::strncpy(packet.name, event.getLobbyName().c_str(), sizeof(packet.name) - 1);
        packet.name[sizeof(packet.name) - 1] = '\0';

        std::strncpy(packet.password, event.getLobbyPassword().c_str(), sizeof(packet.password) - 1);
        packet.password[sizeof(packet.password) - 1] = '\0';

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_CREATE), packet}};
    }

    auto packLobbyCreateAckEvent(const events::LobbyCreateAckEvent &event) -> game::network::NetworkData
    {
        LobbyCreateAckPacket packet = empty<LobbyCreateAckPacket>();

        packet.status = event.getStatus();
        packet.lobbyId = event.getLobbyId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_CREATE_ACK), packet}};
    }

    auto packLobbyDeleteEvent(const events::LobbyDeleteEvent &event) -> game::network::NetworkData
    {
        LobbyDeletePacket packet = empty<LobbyDeletePacket>();

        packet.networkId = event.getNetworkId();
        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_DELETE), packet}};
    }

    auto packLobbyJoinEvent(const events::LobbyJoinEvent &event) -> game::network::NetworkData
    {
        LobbyJoinPacket packet = empty<LobbyJoinPacket>();

        packet.networkId = event.getNetworkId();
        packet.lobbyId = event.getLobbyId();

        std::strncpy(packet.password, event.getLobbyPassword().c_str(), sizeof(packet.password) - 1);
        packet.password[sizeof(packet.password) - 1] = '\0';

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_JOIN), packet}};
    }

    auto packLobbyJoinAckEvent(const events::LobbyJoinAckEvent &event) -> game::network::NetworkData
    {
        LobbyJoinAckPacket packet = empty<LobbyJoinAckPacket>();

        packet.status = event.getStatus();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_JOIN_ACK), packet}};
    }

    auto packLobbyLeaveEvent(const events::LobbyLeaveEvent &event) -> game::network::NetworkData
    {
        LobbyLeavePacket packet = empty<LobbyLeavePacket>();

        packet.networkId = event.getNetworkId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_LEAVE), packet}};
    }

    auto packLobbyKickEvent(const events::LobbyKickEvent &event) -> game::network::NetworkData
    {
        LobbyKickPacket packet = empty<LobbyKickPacket>();

        packet.ownerNetworkId = event.getOwnerNetworkId();
        packet.kickedNetworkId = event.getKickedNetworkId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_KICK), packet}};
    }

    auto packLobbyPlayerJoinedEvent(const events::LobbyPlayerJoinedEvent &event) -> game::network::NetworkData
    {
        LobbyPlayerJoinedPacket packet = empty<LobbyPlayerJoinedPacket>();

        packet.networkId = event.getNetworkId();

        std::strncpy(packet.username, event.getUsername().c_str(), sizeof(packet.username) - 1);
        packet.username[sizeof(packet.username) - 1] = '\0';

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_PLAYER_JOINED), packet}};
    }

    auto packLobbyPlayerLeftEvent(const events::LobbyPlayerLeftEvent &event) -> game::network::NetworkData
    {
        LobbyPlayerLeftPacket packet = empty<LobbyPlayerLeftPacket>();

        packet.networkId = event.getNetworkId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_PLAYER_LEFT), packet}};
    }

    auto packLobbyReadyEvent(const events::LobbyReadyEvent &event) -> game::network::NetworkData
    {
        LobbyReadyPacket packet = empty<LobbyReadyPacket>();

        packet.networkId = event.getNetworkId();
        packet.isReady = event.getIsReady() ? 1 : 0;

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_READY), packet}};
    }

    auto packLobbyMessageEvent(const events::LobbyMessageEvent &event) -> game::network::NetworkData
    {
        LobbyMessagePacket packet = empty<LobbyMessagePacket>();

        packet.playerNetworkId = event.getSenderNetworkId();

        std::strncpy(packet.message, event.getMessage().c_str(), sizeof(packet.message) - 1);
        packet.message[sizeof(packet.message) - 1] = '\0';

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_MESSAGE), packet}};
    }

    auto packLobbyStatusEvent(const events::LobbyStatusEvent &event) -> game::network::NetworkData
    {
        LobbyStatusPacket packet = empty<LobbyStatusPacket>();

        packet.ownerNetworkId = event.getOwnerNetworkId();
        packet.lobbyId = event.getLobbyId();
        packet.playerCount = event.getCurrentPlayers();

        for (const auto &player : event.getPlayers()) {
            PlayerInfo info = empty<PlayerInfo>();

            info.networkId = player.networkId;
            info.isReady = player.isReady ? 1 : 0;

            std::strncpy(info.username, player.name.c_str(), sizeof(info.username) - 1);
            info.username[sizeof(info.username) - 1] = '\0';

            std::memcpy(&packet.players[&player - &event.getPlayers().front()], &info, sizeof(PlayerInfo));
        }

        for (const auto &message : event.getMessages()) {
            MessageInfo info = empty<MessageInfo>();

            info.senderNetworkId = message.senderNetworkId;

            std::strncpy(info.message, message.message.c_str(), sizeof(info.message) - 1);
            info.message[sizeof(info.message) - 1] = '\0';

            std::memcpy(&packet.messages[&message - &event.getMessages().front()], &info, sizeof(MessageInfo));
        }
        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_STATUS), packet}};
    }

    auto packGameStartEvent(const events::GameStartEvent &event) -> game::network::NetworkData
    {
        GameStartPacket packet = empty<GameStartPacket>();

        packet.mapId = event.getMapId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::GAME_START), packet}};
    }

    auto packGameUpdateMetadataEvent(const events::GameUpdateMetadataEvent &event) -> game::network::NetworkData
    {
        GameUpdateMetadataPacket packet = empty<GameUpdateMetadataPacket>();

        packet.playerNetworkId = event.getNetworkId();
        packet.latency = event.getLatency();
        packet.score = event.getScore();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::GAME_UPDATE_METADATA), packet}};
    }

    auto packGameClientActionEvent(const events::GameClientActionEvent &event) -> game::network::NetworkData
    {
        GameClientActionPacket packet = empty<GameClientActionPacket>();

        packet.networkId = event.getNetworkId();
        packet.gameAction = static_cast<uint8_t>(event.getAction());

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::GAME_CLIENT_ACTION), packet}};
    }

    auto packGameFinishedEvent(const events::GameFinishedEvent &) -> game::network::NetworkData
    {
        GameFinishedPacket packet = empty<GameFinishedPacket>();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::GAME_FINISHED), packet}};
    }

    auto packEntitySpawnEvent(const events::EntitySpawnEvent &event) -> game::network::NetworkData
    {
        EntitySpawnPacket packet = empty<EntitySpawnPacket>();

        packet.networkId = event.getNetworkId();
        packet.ref = event.getRef();
        packet.x = static_cast<int16_t>(event.getPosition().getX());
        packet.y = static_cast<int16_t>(event.getPosition().getY());

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::ENTITY_SPAWN), packet}};
    }

    auto packEntityKillEvent(const events::EntityKillEvent &event) -> game::network::NetworkData
    {
        EntityKillPacket packet = empty<EntityKillPacket>();

        packet.networkId = event.getNetworkId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::ENTITY_KILL), packet}};
    }

    auto packEntityCollisionEvent(const events::EntityCollisionEvent &event) -> game::network::NetworkData
    {
        EntityCollisionPacket packet = empty<EntityCollisionPacket>();

        packet.networkIdA = event.getNetworkIdA();
        packet.networkIdB = event.getNetworkIdB();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::ENTITY_COLLISION), packet}};
    }

    auto packEntityMoveEvent(const events::EntityMoveEvent &event) -> game::network::NetworkData
    {
        EntityMovePacket packet = empty<EntityMovePacket>();

        packet.networkId = event.getNetworkId();
        packet.x = static_cast<int16_t>(event.getPosition().getX());
        packet.y = static_cast<int16_t>(event.getPosition().getY());

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::ENTITY_MOVE), packet}};
    }

    auto packDevDirectConnectEvent(const events::DevDirectConnectEvent &event) -> game::network::NetworkData
    {
        DevDirectConnectPacket packet = empty<DevDirectConnectPacket>();

        packet.mapId = event.getMapId();

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::DEV_DIRECT_CONNECT), packet}};
    }
}
