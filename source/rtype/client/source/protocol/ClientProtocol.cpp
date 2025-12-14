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

    auto handleReceivedDisconnect(void) -> void
    {
        engine::logger::Logger::warn("Server requested DISCONNECT. Closing connection.");
    }

    auto handleReceivedSpawnEntity(const rtype::events::SpawnEvent &event) -> void
    {
        engine::logger::Logger::debug("Received NEW_ENTITY");
        engine::logger::Logger::info("Spawning Entity ID: " + std::to_string(event.getID()) + " at Position: (" + std::to_string(event.getPosition().getX()) + ", " +
                                     std::to_string(event.getPosition().getY()) + ")");
    }

    auto handleReceivedCollision(const rtype::events::CollisionEvent &event) -> void
    {
        engine::logger::Logger::debug("Received COLLISION_EVENT");
        engine::logger::Logger::info("Collision between Entity A ID: " + std::to_string(event.getEntityA()) + " and Entity B ID: " + std::to_string(event.getEntityB()));
    }

    auto handleReceivedMoveEntity(const rtype::events::MoveEntityEvent &event) -> void
    {
        engine::logger::Logger::debug("Received MOVE_ENTITY");
        engine::logger::Logger::info("Move Entity at Position: (" + std::to_string(event.getVelocity().getX()) + ", " + std::to_string(event.getVelocity().getY()) + ")");
    }
}
