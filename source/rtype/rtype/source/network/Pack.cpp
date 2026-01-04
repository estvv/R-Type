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

        std::memset(packet.username, 0, sizeof(packet.username));
        std::memcpy(packet.username, event.getUsername().c_str(), std::min(event.getUsername().size(), sizeof(packet.username) - 1));

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::NETWORK_CONNECT), packet}};
    }

    auto packNetworkConnectAckEvent(const events::NetworkConnectAckEvent &event) -> game::network::NetworkData
    {
        NetworkConnectAckPacket packet = empty<NetworkConnectAckPacket>();

        packet.networkId = event.getNetworkId();

        return {event.getEndpoint(), {static_cast<uint8_t>(rtype::protocol::OpCode::NETWORK_CONNECT_ACK), packet}};
    }

    auto packNetworkDisconnectEvent(const events::NetworkDisconnectEvent &event) -> game::network::NetworkData
    {
        NetworkDisconnectPacket packet = empty<NetworkDisconnectPacket>();

        packet.networkId = event.getNetworkId();

        return {event.getEndpoint(), {static_cast<uint8_t>(rtype::protocol::OpCode::NETWORK_DISCONNECT), packet}};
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

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_FETCH_ACK), packet}};
    }

    auto packLobbyCreateEvent(const events::LobbyCreateEvent &event) -> game::network::NetworkData
    {
        LobbyCreatePacket packet = empty<LobbyCreatePacket>();

        packet.networkId = event.getNetworkId();
        packet.maxPlayers = event.getMaxPlayers();

        std::memset(packet.name, 0, sizeof(packet.name));
        std::memcpy(packet.name, event.getLobbyName().c_str(), std::min(event.getLobbyName().size(), sizeof(packet.name) - 1));

        std::memset(packet.password, 0, sizeof(packet.password));
        std::memcpy(packet.password, event.getLobbyPassword().c_str(), std::min(event.getLobbyPassword().size(), sizeof(packet.password) - 1));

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

        std::memset(packet.password, 0, sizeof(packet.password));
        std::memcpy(packet.password, event.getLobbyPassword().c_str(), std::min(event.getLobbyPassword().size(), sizeof(packet.password) - 1));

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

    auto packLobbyPlayerEvent(const events::LobbyPlayerEvent &event) -> game::network::NetworkData
    {
        LobbyPlayerPacket packet = empty<LobbyPlayerPacket>();

        packet.networkId = event.getNetworkId();
        packet.state = static_cast<uint8_t>(event.getStatus());

        std::memset(packet.username, 0, sizeof(packet.username));
        std::memcpy(packet.username, event.getUsername().c_str(), std::min(event.getUsername().size(), sizeof(packet.username) - 1));

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_PLAYER), packet}};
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

        std::memset(packet.message, 0, sizeof(packet.message));
        std::memcpy(packet.message, event.getMessage().c_str(), std::min(event.getMessage().size(), sizeof(packet.message) - 1));

        return {{}, {static_cast<uint8_t>(rtype::protocol::OpCode::LOBBY_MESSAGE), packet}};
    }

    auto packLobbyStatusEvent(const events::LobbyStatusEvent &event) -> game::network::NetworkData
    {
        LobbyStatusPacket packet = empty<LobbyStatusPacket>();

        packet.lobbyId = event.getLobbyId();

        std::memset(packet.lobbyName, 0, sizeof(packet.lobbyName));
        std::memcpy(packet.lobbyName, event.getLobbyName().c_str(), std::min(event.getLobbyName().size(), sizeof(packet.lobbyName) - 1));

        packet.ownerNetworkId = event.getOwnerNetworkId();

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
        packet.x = event.getPosition().getX();
        packet.y = event.getPosition().getY();
        packet.vx = event.getVelocity().getX();
        packet.vy = event.getVelocity().getY();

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
