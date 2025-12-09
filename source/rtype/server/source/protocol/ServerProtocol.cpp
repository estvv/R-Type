/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#include "protocol/ServerProtocol.hpp"

namespace server::protocol
{
    auto handleReceivedPing(const rtype::events::PingEvent &event) -> void
    {
        engine::logger::Logger::debug("Received PING");
        engine::logger::Logger::info("PING ms: " + std::to_string(event.getMS()));
    }

    auto handleSendPong(const std::shared_ptr<Handler> &server, const rtype::events::PongEvent &event) -> void
    {
        engine::logger::Logger::debug("Sending PONG");

        game::network::NetworkData data = rtype::events::packPongEvent(event);

        server->sendTo(data);
    }

    auto handleSendSpawnEntity(const std::shared_ptr<Handler> &server, const rtype::events::SpawnEvent &event) -> void
    {
        engine::logger::Logger::debug("Sending SPAWN_ENTITY");

        game::network::NetworkData data = rtype::events::packSpawnEvent(event);

        server->broadcast(data.getPacket());
    }
}
