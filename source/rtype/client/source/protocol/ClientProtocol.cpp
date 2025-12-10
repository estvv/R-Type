/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#include "protocol/ClientProtocol.hpp"

namespace client::protocol
{
    auto handleSendPing(const std::shared_ptr<Handler> &client, const rtype::events::PingEvent &event) -> void
    {
        engine::logger::Logger::debug("Sending PING");

        game::network::NetworkData data = rtype::events::packPingEvent(event);

        client->sendTo(data);
    }

    auto handleReceivedPong(const rtype::events::PongEvent &event) -> void
    {
        engine::logger::Logger::debug("Received PONG");
        engine::logger::Logger::info("PONG ms: " + std::to_string(event.getMS()));
    }

    auto handleSendConnect(const std::shared_ptr<Handler> &client, const rtype::events::ConnectEvent &event) -> void
    {
        engine::logger::Logger::debug("Sending CONNECT");

        game::network::NetworkData data = rtype::events::packConnectEvent(event);

        client->sendTo(data);
    }

    auto handleReceivedAckConnect(void) -> void
    {
        engine::logger::Logger::debug("Received ACK_CONNECT");
    }

    auto handleSendDisconnect(const std::shared_ptr<Handler> &client) -> void
    {
        engine::logger::Logger::debug("Sending DISCONNECT");
        game::network::NetworkData data = rtype::events::packDisconnectEvent(rtype::events::DisconnectEvent(game::network::Endpoint()));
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

    auto handleReceivedMoveEntity(const rtype::events::MoveEntityEvent &event) -> void
    {
        engine::logger::Logger::debug("Received MOVE_ENTITY");
        engine::logger::Logger::info("Move Entity at Position: (" + std::to_string(event.getPosition().getX()) + ", " + std::to_string(event.getPosition().getY()) + ")");
    }
}
