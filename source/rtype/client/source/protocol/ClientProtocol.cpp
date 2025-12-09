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
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " CONNECT");

        game::network::NetworkData data = rtype::events::packConnectEvent(event);

        client->sendTo(data);
    }

    auto handleSendDisconnect(const std::shared_ptr<Handler> &client, const rtype::events::DisconnectEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " DISCONNECT");

        game::network::NetworkData data = rtype::events::packDisconnectEvent(event);

        client->sendTo(data);
    }

    auto handleSendPing(const std::shared_ptr<Handler> &client, const rtype::events::PingEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " PING");

        game::network::NetworkData data = rtype::events::packPingEvent(event);

        client->sendTo(data);
    }

    auto handleSendPong(const std::shared_ptr<Handler> &client, const rtype::events::PongEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " PONG");

        game::network::NetworkData data = rtype::events::packPongEvent(event);

        client->sendTo(data);
    }

    auto handleSendInput(const std::shared_ptr<Handler> &client, const rtype::events::InputEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " INPUT");

        game::network::NetworkData data = rtype::events::packInputEvent(event);

        client->sendTo(data);
    }
}
