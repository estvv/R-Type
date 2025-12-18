/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#include "protocol/ServerProtocol.hpp"

namespace server::protocol
{
    auto handleSendPong(const std::shared_ptr<Handler> &server, const rtype::events::PongEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " PONG");

        game::network::NetworkData data = rtype::network::packPongEvent(event);

        server->sendTo(data);
    }

    auto handleSendPing(const std::shared_ptr<Handler> &server, const rtype::events::PingEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " PING");

        game::network::NetworkData data = rtype::network::packPingEvent(event);

        server->sendTo(data);
    }

    auto handleSendAckConnect(const std::shared_ptr<Handler> &server, const rtype::events::AckConnectEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " ACK_CONNECT");

        game::network::NetworkData data = rtype::network::packAckConnectEvent(event);

        server->sendTo(data);
    }

    auto handleSendDisconnect(const std::shared_ptr<Handler> &server, const rtype::events::DisconnectEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " DISCONNECT");

        game::network::NetworkData data = rtype::network::packDisconnectEvent(event);

        server->sendTo(data);
    }

    auto handleSendSpawnEntity(const std::shared_ptr<Handler> &server, const rtype::events::SpawnEntityEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " SPAWN_ENTITY");

        game::network::NetworkData data = rtype::network::packSpawnEntityEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendKillEntity(const std::shared_ptr<Handler> &server, const rtype::events::KillEntityEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " KILL_ENTITY");

        game::network::NetworkData data = rtype::network::packKillEntityEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendMoveEntity(const std::shared_ptr<Handler> &server, const rtype::events::MoveEntityEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " MOVE_ENTITY");

        game::network::NetworkData data = rtype::network::packMoveEntityEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendCollisionEntity(const std::shared_ptr<Handler> &server, const rtype::events::CollisionEntityEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " COLLISION_EVENT");

        game::network::NetworkData data = rtype::network::packCollisionEntityEvent(event);

        server->broadcast(data.getPacket());
    }
}
