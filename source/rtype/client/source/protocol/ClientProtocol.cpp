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

        game::network::NetworkData data = rtype::events::packConnectEvent(event);

        client->sendTo(data);
    }

    auto handleSendDisconnect(const std::shared_ptr<Handler> &client, const rtype::events::DisconnectEvent &event, const std::function<void()> &closeCallback) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " DISCONNECT");

        game::network::NetworkData data = rtype::events::packDisconnectEvent(event);

        client->sendTo(data, closeCallback);
    }

    auto handleSendPing(const std::shared_ptr<Handler> &client, const rtype::events::PingEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " PING");

        game::network::NetworkData data = rtype::events::packPingEvent(event);

        client->sendTo(data);
    }

    auto handleSendPong(const std::shared_ptr<Handler> &client, const rtype::events::PongEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " PONG");

        game::network::NetworkData data = rtype::events::packPongEvent(event);

        client->sendTo(data);
    }

    auto handleSendInput(const std::shared_ptr<Handler> &client, const rtype::events::InputEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " INPUT");

        game::network::NetworkData data = rtype::events::packInputEvent(event);

        client->sendTo(data);
    }
<<<<<<< HEAD
=======

    auto handleSendShoot(const std::shared_ptr<Handler> &client, const rtype::events::ShootRequestEvent &event) -> void
    {
        engine::logger::Logger::debug("Sending SHOOT (request)");

        game::network::Packet packet(static_cast<uint8_t>(rtype::protocol::OpCode::SHOOT));
        packet << static_cast<float>(event.getPosition().getX()) << static_cast<float>(event.getPosition().getY());

        client->sendTo({packet, client->getServerEndpoint()});
    }

    auto handleReceivedShoot(const rtype::events::ShootEvent &event) -> void
    {
        engine::logger::Logger::debug("Received SHOOT");
        engine::logger::Logger::info("Missile spawned at Position: (" + std::to_string(event.getPosition().getX()) + ", " +
                                     std::to_string(event.getPosition().getY()) + ") with ID: " + std::to_string(event.getMissileID()));
    }
>>>>>>> a0f6439 (add: handlesendshoot and handlereceivedshoot function)
}
