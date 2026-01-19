/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#pragma once

#include <cstdint>
#include <functional>

#include "ecs/Registry.hpp"
#include "logger/Logger.hpp"

#include "enums/OpCode.hpp"

#include "network/handlers/ClientHandler.hpp"

#include "events/Events.hpp"
#include "network/Pack.hpp"

namespace client::protocol
{
    using Handler = game::network::handlers::ClientHandler;

    /**
     * @brief Send a NETWORK_CONNECT command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendNetworkConnect(const std::shared_ptr<Handler> &client, const rtype::events::NetworkConnectEvent &event) -> void;

    /**
     * @brief Send a NETWORK_DISCONNECT command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendNetworkDisconnect(const std::shared_ptr<Handler> &client, const rtype::events::NetworkDisconnectEvent &event) -> void;

    /**
     * @brief Send a NETWORK_PING command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendNetworkPing(const std::shared_ptr<Handler> &client, const rtype::events::NetworkPingEvent &event) -> void;

    /**
     * @brief Send a NETWORK_PONG command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendNetworkPong(const std::shared_ptr<Handler> &client, const rtype::events::NetworkPongEvent &event) -> void;

    /**
     * @brief Send a LOBBY_FETCH command
     *
     * @param client The client handler
     * @param event The lobby fetch event
     */
    auto handleSendLobbyFetch(const std::shared_ptr<Handler> &client, const rtype::events::LobbyFetchEvent &event) -> void;

    /**
     * @brief Send a LEADERBOARD_FETCH command
     *
     * @param client The client handler
     * @param event The leaderboard fetch event
     */
    auto handleSendLeaderboardFetch(const std::shared_ptr<Handler> &client, const rtype::events::LeaderboardFetchEvent &event) -> void;

    /**
     * @brief Send a LOBBY_AVAILABLE command
     *
     * @param client The client handler
     * @param event The lobby available event
     */
    auto handleSendLobbyCreate(const std::shared_ptr<Handler> &client, const rtype::events::LobbyCreateEvent &event) -> void;

    /**
     * @brief Send a LOBBY_DELETE command
     *
     * @param client The client handler
     * @param event The lobby delete event
     */
    auto handleSendLobbyDelete(const std::shared_ptr<Handler> &client, const rtype::events::LobbyDeleteEvent &event) -> void;

    /**
     * @brief Send a LOBBY_JOIN command
     *
     * @param client The client handler
     * @param event The lobby join event
     */
    auto handleSendLobbyJoin(const std::shared_ptr<Handler> &client, const rtype::events::LobbyJoinEvent &event) -> void;

    /**
     * @brief Send a LOBBY_LEAVE command
     *
     * @param client The client handler
     * @param event The lobby leave event
     */
    auto handleSendLobbyLeave(const std::shared_ptr<Handler> &client, const rtype::events::LobbyLeaveEvent &event) -> void;

    /**
     * @brief Send a LOBBY_KICK command
     *
     * @param client The client handler
     * @param event The lobby kick event
     */
    auto handleSendLobbyKick(const std::shared_ptr<Handler> &client, const rtype::events::LobbyKickEvent &event) -> void;

    /**
     * @brief Send a LOBBY_READY command
     *
     * @param client The client handler
     * @param event The lobby ready event
     */
    auto handleSendLobbyReady(const std::shared_ptr<Handler> &client, const rtype::events::LobbyReadyEvent &event) -> void;

    /**
     * @brief Send a LOBBY_MESSAGE command
     *
     * @param client The client handler
     * @param event The lobby message event
     */
    auto handleSendLobbyMessage(const std::shared_ptr<Handler> &client, const rtype::events::LobbyMessageEvent &event) -> void;

    /**
     * @brief Send a GAME_CLIENT_ACTION command
     *
     * @param client The client handler
     * @param event The game client action event
     */
    auto handleSendGameClientAction(const std::shared_ptr<Handler> &client, const rtype::events::GameClientActionEvent &event) -> void;

    /**
     * @brief Send a DEV_DIRECT_CONNECT command
     *
     * @param client The client handler
     * @param event The dev direct connect event
     */
    auto handleSendDevDirectConnect(const std::shared_ptr<Handler> &client, const rtype::events::DevDirectConnectEvent &event) -> void;
}
