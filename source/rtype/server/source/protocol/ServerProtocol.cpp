/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#include "protocol/ServerProtocol.hpp"
#include "events/ConnectEvent.hpp"

namespace server::protocol
{
    auto handleSendPong(const std::shared_ptr<Handler> &server, const rtype::events::PongEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " PONG");

        game::network::NetworkData data = rtype::events::packPongEvent(event);

        server->sendTo(data);
    }

    auto handleSendPing(const std::shared_ptr<Handler> &server, const rtype::events::PingEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " PING");

        game::network::NetworkData data = rtype::events::packPingEvent(event);

        server->sendTo(data);
    }

    auto handleSendAckConnect(const std::shared_ptr<Handler> &server, const rtype::events::AckConnectEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " ACK_CONNECT");

        game::network::NetworkData data = rtype::events::packAckConnectEvent(event);

        server->sendTo(data);
    }

    auto handleSendDisconnect(const std::shared_ptr<Handler> &server, const rtype::events::DisconnectEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " DISCONNECT");

        game::network::NetworkData data = rtype::events::packDisconnectEvent(event);

        server->sendTo(data);
    }

    auto handleSendSpawnEntity(const std::shared_ptr<Handler> &server, const rtype::events::SpawnEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " SPAWN_ENTITY");

        game::network::NetworkData data = rtype::events::packSpawnEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendKillEntity(const std::shared_ptr<Handler> &server, const rtype::events::KillEntityEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_MAGENTA) + " KILL_ENTITY");

        game::network::NetworkData data = rtype::events::packKillEntityEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendMoveEntity(const std::shared_ptr<Handler> &server, const rtype::events::MoveEntityEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " MOVE_ENTITY");

        game::network::NetworkData data = rtype::events::packMoveEntityEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendCollision(const std::shared_ptr<Handler> &server, const rtype::events::CollisionEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " COLLISION_EVENT");

        game::network::NetworkData data = rtype::events::packCollisionEvent(event);

        server->broadcast(data.getPacket());
    }

    auto handleSendDeath(const std::shared_ptr<Handler> &server, const rtype::events::DeathEvent &event) -> void
    {
        engine::logger::Logger::debug(engine::logger::Logger::coloring("Sending", MY_RED) + " DEATH_EVENT");

        game::network::NetworkData data = rtype::events::packDeathEvent(event);

        server->broadcast(data.getPacket());
    }
}
