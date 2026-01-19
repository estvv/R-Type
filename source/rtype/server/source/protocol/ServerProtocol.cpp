/*
** EPITECH PROJECT, 2026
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

    auto handleSendLobbyData(const std::shared_ptr<Handler> &server, const rtype::events::LobbyDataEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_DATA");

        auto data = rtype::network::packLobbyDataEvent(event);

        server->sendTo(data.getPacket(), event.getTargetNetworkId());
    }

    auto handleSendLeaderboardData(const std::shared_ptr<Handler> &server, const rtype::events::LeaderboardDataEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LEADERBOARD_DATA");

        auto data = rtype::network::packLeaderboardDataEvent(event);

        server->sendTo(data.getPacket(), event.getTargetNetworkId());
    }

    auto handleSendLobbyCreateAck(const std::shared_ptr<Handler> &server, const rtype::events::LobbyCreateAckEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_CREATE_ACK");
        auto data = rtype::network::packLobbyCreateAckEvent(event);

        server->sendTo(data.getPacket(), event.getIssuer());
    }

    auto handleSendLobbyJoinAck(const std::shared_ptr<Handler> &server, const rtype::events::LobbyJoinAckEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_JOIN_ACK");

        auto data = rtype::network::packLobbyJoinAckEvent(event);

        server->sendTo(data.getPacket(), event.getNetworkId());
    }

    auto handleSendLobbyLeave(const std::shared_ptr<Handler> &server, const rtype::events::LobbyLeaveEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_LEAVE");

        game::network::NetworkData data = rtype::network::packLobbyLeaveEvent(event);

        server->sendTo(data);
    }

    auto handleSendLobbyPlayer(const std::shared_ptr<Handler> &server, const rtype::events::LobbyPlayerEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_PLAYER");

        game::network::NetworkData data = rtype::network::packLobbyPlayerEvent(event);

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

    auto handleSendGameAssignIdEvent(const std::shared_ptr<Handler> &server, const rtype::events::GameAssignIdEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " GAME_ASSIGN_PLAYER");

        game::network::NetworkData data = rtype::network::packGameAssignIdEvent(event);

        server->sendTo(data.getPacket(), event.getClientNetworkId());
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

    auto handleSendGameUpdateScroll(const std::shared_ptr<Handler> &server, const rtype::events::GameUpdateScrollEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " GAME_UPDATE_SCROLL");

        game::network::NetworkData data = rtype::network::packGameUpdateScrollEvent(event);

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
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " ENTITY_SPAWN");

        game::network::NetworkData data = rtype::network::packEntitySpawnEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendEntityCollision(const std::shared_ptr<Handler> &server, const rtype::events::EntityCollisionEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " ENTITY_COLLISION");

        game::network::NetworkData data = rtype::network::packEntityCollisionEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendEntityKill(const std::shared_ptr<Handler> &server, const rtype::events::EntityKillEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " ENTITY_KILL");

        game::network::NetworkData data = rtype::network::packEntityKillEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendEntityUpdatePosition(const std::shared_ptr<Handler> &server, const rtype::events::EntityUpdatePositionEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " ENTITY_UPDATE_POSITION");

        game::network::NetworkData data = rtype::network::packEntityUpdatePositionEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendEntityUpdateVelocity(const std::shared_ptr<Handler> &server, const rtype::events::EntityUpdateVelocityEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " ENTITY_UPDATE_VELOCITY");

        game::network::NetworkData data = rtype::network::packEntityUpdateVelocityEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendEntityUpdateRectangle(const std::shared_ptr<Handler> &server, const rtype::events::EntityUpdateRectangleEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " ENTITY_UPDATE_RECTANGLE");

        game::network::NetworkData data = rtype::network::packEntityUpdateRectangleEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendEntityUpdateScroll(const std::shared_ptr<Handler> &server, const rtype::events::EntityUpdateScrollEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " ENTITY_UPDATE_SCROLL");

        game::network::NetworkData data = rtype::network::packEntityUpdateScrollEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendEntityUpdateState(const std::shared_ptr<Handler> &server, const rtype::events::EntityUpdateStateEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " ENTITY_UPDATE_STATE");

        game::network::NetworkData data = rtype::network::packEntityUpdateStateEvent(event);

        server->broadcast(data.getPacket());
    }
}
