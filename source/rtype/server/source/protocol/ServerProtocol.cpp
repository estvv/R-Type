/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#include "protocol/ServerProtocol.hpp"

namespace server::protocol
{
    auto handleSendNetworkConnectAck(const std::shared_ptr<Handler> &server, const rtype::events::NetworkConnectAckEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " NETWORK_CONNECT_ACK");

        game::network::NetworkData data = rtype::network::packNetworkConnectAckEvent(event);

        server->sendTo(data);
    }

    auto handleSendNetworkDisconnect(const std::shared_ptr<Handler> &server, const rtype::events::NetworkDisconnectEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " NETWORK_DISCONNECT");

        game::network::NetworkData data = rtype::network::packNetworkDisconnectEvent(event);

        server->sendTo(data);
    }

    auto handleSendNetworkPing(const std::shared_ptr<Handler> &server, const rtype::events::NetworkPingEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " PING");

        game::network::NetworkData data = rtype::network::packNetworkPingEvent(event);

        server->sendTo(data);
    }

    auto handleSendNetworkPong(const std::shared_ptr<Handler> &server, const rtype::events::NetworkPongEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " NETWORK_PONG");

        game::network::NetworkData data = rtype::network::packNetworkPongEvent(event);

        server->sendTo(data);
    }

    auto handleSendLobbyFetchAck(const std::shared_ptr<Handler> &server, const rtype::events::LobbyFetchAckEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_FETCH_ACK");

        game::network::NetworkData data = rtype::network::packLobbyFetchAckEvent(event);

        server->sendTo(data);
    }

    auto handleSendLobbyCreateAck(const std::shared_ptr<Handler> &server, const rtype::events::LobbyCreateAckEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_CREATE_ACK");

        game::network::NetworkData data = rtype::network::packLobbyCreateAckEvent(event);

        server->sendTo(data);
    }

    auto handleSendLobbyJoinAck(const std::shared_ptr<Handler> &server, const rtype::events::LobbyJoinAckEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_JOIN_ACK");

        game::network::NetworkData data = rtype::network::packLobbyJoinAckEvent(event);

        server->sendTo(data);
    }

    auto handleSendLobbyLeave(const std::shared_ptr<Handler> &server, const rtype::events::LobbyLeaveEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_LEAVE");

        game::network::NetworkData data = rtype::network::packLobbyLeaveEvent(event);

        server->sendTo(data);
    }

    auto handleSendLobbyPlayerJoined(const std::shared_ptr<Handler> &server, const rtype::events::LobbyPlayerJoinedEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_PLAYER_JOINED");

        game::network::NetworkData data = rtype::network::packLobbyPlayerJoinedEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendLobbyPlayerLeft(const std::shared_ptr<Handler> &server, const rtype::events::LobbyPlayerLeftEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_PLAYER_LEFT");

        game::network::NetworkData data = rtype::network::packLobbyPlayerLeftEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendLobbyReady(const std::shared_ptr<Handler> &server, const rtype::events::LobbyReadyEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_READY");

        game::network::NetworkData data = rtype::network::packLobbyReadyEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendLobbyMessage(const std::shared_ptr<Handler> &server, const rtype::events::LobbyMessageEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_MESSAGE");

        game::network::NetworkData data = rtype::network::packLobbyMessageEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendLobbyStatus(const std::shared_ptr<Handler> &server, const rtype::events::LobbyStatusEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_STATUS");

        game::network::NetworkData data = rtype::network::packLobbyStatusEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendGameStart(const std::shared_ptr<Handler> &server, const rtype::events::GameStartEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " GAME_START");

        game::network::NetworkData data = rtype::network::packGameStartEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendGameUpdateMetadata(const std::shared_ptr<Handler> &server, const rtype::events::GameUpdateMetadataEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " GAME_UPDATE_METADATA");

        game::network::NetworkData data = rtype::network::packGameUpdateMetadataEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendGameFinished(const std::shared_ptr<Handler> &server, const rtype::events::GameFinishedEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " GAME_FINISHED");

        game::network::NetworkData data = rtype::network::packGameFinishedEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendEntitySpawn(const std::shared_ptr<Handler> &server, const rtype::events::EntitySpawnEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " SPAWN_ENTITY");

        game::network::NetworkData data = rtype::network::packEntitySpawnEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendEntityKill(const std::shared_ptr<Handler> &server, const rtype::events::EntityKillEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " KILL_ENTITY");

        game::network::NetworkData data = rtype::network::packEntityKillEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendEntityMove(const std::shared_ptr<Handler> &server, const rtype::events::EntityMoveEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " MOVE_ENTITY");

        game::network::NetworkData data = rtype::network::packEntityMoveEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendEntityCollision(const std::shared_ptr<Handler> &server, const rtype::events::EntityCollisionEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " COLLISION_EVENT");

        game::network::NetworkData data = rtype::network::packEntityCollisionEvent(event);

        server->broadcast(data.getPacket());
    }
}
