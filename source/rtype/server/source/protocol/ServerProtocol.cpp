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

    auto handleReceiveConnect(const rtype::events::ConnectEvent &event) -> void
    {
        engine::logger::Logger::debug("Received CONNECT");
        engine::logger::Logger::info("Player Username: " + event.getPlayerUsername());
    }

    auto handleSendAckConnect(const std::shared_ptr<Handler> &server, const rtype::events::AckConnectEvent &event) -> void
    {
        engine::logger::Logger::debug("Sending ACK_CONNECT");

        game::network::NetworkData data = rtype::events::packAckConnectEvent(event);

        server->sendTo(data);
    }

    auto handleReceiveDisconnect(const rtype::events::DisconnectEvent &event) -> void
    {
        engine::logger::Logger::debug("Received DISCONNECT from " + event.getSender().getAddress());
    }

    auto handleSendDisconnect(const std::shared_ptr<Handler> &server, const rtype::events::DisconnectEvent &event) -> void
    {
        engine::logger::Logger::debug("Sending DISCONNECT ACK");
        game::network::NetworkData data = rtype::events::packDisconnectEvent(event);
        server->sendTo(data);
    }

    auto handleSendSpawnEntity(const std::shared_ptr<Handler> &server, const rtype::events::SpawnEvent &event) -> void
    {
        engine::logger::Logger::debug("Sending SPAWN_ENTITY");

        game::network::NetworkData data = rtype::events::packSpawnEvent(event);

        server->broadcast(data.getPacket());
    }
}
