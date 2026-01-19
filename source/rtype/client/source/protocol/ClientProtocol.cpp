/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#include "protocol/ClientProtocol.hpp"

namespace client::protocol
{
    auto handleSendNetworkConnect(const std::shared_ptr<Handler> &client, const rtype::events::NetworkConnectEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " NETWORK_CONNECT");

        game::network::NetworkData data = rtype::network::packNetworkConnectEvent(event);

        client->sendTo(data);
    }

    auto handleSendNetworkDisconnect(const std::shared_ptr<Handler> &client, const rtype::events::NetworkDisconnectEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " NETWORK_DISCONNECT");

        game::network::NetworkData data = rtype::network::packNetworkDisconnectEvent(event);

        client->sendTo(data);
    }

    auto handleSendNetworkPing(const std::shared_ptr<Handler> &client, const rtype::events::NetworkPingEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " NETWORK_PING");

        game::network::NetworkData data = rtype::network::packNetworkPingEvent(event);

        client->sendTo(data);
    }

    auto handleSendNetworkPong(const std::shared_ptr<Handler> &client, const rtype::events::NetworkPongEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " NETWORK_PONG");

        game::network::NetworkData data = rtype::network::packNetworkPongEvent(event);

        client->sendTo(data);
    }

    auto handleSendLobbyFetch(const std::shared_ptr<Handler> &client, const rtype::events::LobbyFetchEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_FETCH");

        game::network::NetworkData data = rtype::network::packLobbyFetchEvent(event);

        client->sendTo(data);
    }

    auto handleSendLeaderboardFetch(const std::shared_ptr<Handler> &client, const rtype::events::LeaderboardFetchEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LEADERBOARD_FETCH");

        game::network::NetworkData data = rtype::network::packLeaderboardFetchEvent(event);

        client->sendTo(data);
    }

    auto handleSendLobbyCreate(const std::shared_ptr<Handler> &client, const rtype::events::LobbyCreateEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_CREATE");

        game::network::NetworkData data = rtype::network::packLobbyCreateEvent(event);

        client->sendTo(data);
    }

    auto handleSendLobbyDelete(const std::shared_ptr<Handler> &client, const rtype::events::LobbyDeleteEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_DELETE");

        game::network::NetworkData data = rtype::network::packLobbyDeleteEvent(event);

        client->sendTo(data);
    }

    auto handleSendLobbyJoin(const std::shared_ptr<Handler> &client, const rtype::events::LobbyJoinEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_JOIN");

        game::network::NetworkData data = rtype::network::packLobbyJoinEvent(event);

        client->sendTo(data);
    }

    auto handleSendLobbyLeave(const std::shared_ptr<Handler> &client, const rtype::events::LobbyLeaveEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_LEAVE");

        game::network::NetworkData data = rtype::network::packLobbyLeaveEvent(event);

        client->sendTo(data);
    }

    auto handleSendLobbyKick(const std::shared_ptr<Handler> &client, const rtype::events::LobbyKickEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_KICK");

        game::network::NetworkData data = rtype::network::packLobbyKickEvent(event);

        client->sendTo(data);
    }

    auto handleSendLobbyReady(const std::shared_ptr<Handler> &client, const rtype::events::LobbyReadyEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_READY");

        game::network::NetworkData data = rtype::network::packLobbyReadyEvent(event);

        client->sendTo(data);
    }

    auto handleSendLobbyMessage(const std::shared_ptr<Handler> &client, const rtype::events::LobbyMessageEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " LOBBY_MESSAGE");

        game::network::NetworkData data = rtype::network::packLobbyMessageEvent(event);

        client->sendTo(data);
    }

    auto handleSendGameClientAction(const std::shared_ptr<Handler> &client, const rtype::events::GameClientActionEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " GAME_CLIENT_ACTION");

        game::network::NetworkData data = rtype::network::packGameClientActionEvent(event);

        client->sendTo(data);
    }

    auto handleSendDevDirectConnect(const std::shared_ptr<Handler> &client, const rtype::events::DevDirectConnectEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " DEV_DIRECT_CONNECT");

        game::network::NetworkData data = rtype::network::packDevDirectConnectEvent(event);

        client->sendTo(data);
    }
}
