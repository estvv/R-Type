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
     * @brief Send a CONNECT command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendConnect(const std::shared_ptr<Handler> &client, const rtype::events::ConnectEvent &event) -> void;

    /**
     * @brief Send a DISCONNECT command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendDisconnect(const std::shared_ptr<Handler> &client, const rtype::events::DisconnectEvent &event, const std::function<void()> &closeCallback) -> void;

    /**
     * @brief Send a PING command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendPing(const std::shared_ptr<Handler> &client, const rtype::events::PingEvent &event) -> void;

    /**
     * @brief Send a PONG command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendPong(const std::shared_ptr<Handler> &client, const rtype::events::PongEvent &event) -> void;

    /**
     * @brief Send a CLIENT_ACTION command
     *
     * @param client The client handler
     * @param data The network data
     */
    auto handleSendClientActionEvent(const std::shared_ptr<Handler> &client, const rtype::events::ClientActionEvent &event) -> void;
}
