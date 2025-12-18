/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#include "protocol/ClientProtocol.hpp"

namespace client::protocol
{
    auto handleSendConnect(const std::shared_ptr<Handler> &client, const rtype::events::ConnectEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " CONNECT");

        game::network::NetworkData data = rtype::network::packConnectEvent(event);

        client->sendTo(data);
    }

    auto handleSendDisconnect(const std::shared_ptr<Handler> &client, const rtype::events::DisconnectEvent &event, const std::function<void()> &closeCallback) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " DISCONNECT");

        game::network::NetworkData data = rtype::network::packDisconnectEvent(event);

        client->sendTo(data, closeCallback);
    }

    auto handleSendPing(const std::shared_ptr<Handler> &client, const rtype::events::PingEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " PING");

        game::network::NetworkData data = rtype::network::packPingEvent(event);

        client->sendTo(data);
    }

    auto handleSendPong(const std::shared_ptr<Handler> &client, const rtype::events::PongEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " PONG");

        game::network::NetworkData data = rtype::network::packPongEvent(event);

        client->sendTo(data);
    }

    auto handleSendClientActionEvent(const std::shared_ptr<Handler> &client, const rtype::events::ClientActionEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " CLIENT_ACTION");

        game::network::NetworkData data = rtype::network::packClientActionEvent(event);

        client->sendTo(data);
    }
}
