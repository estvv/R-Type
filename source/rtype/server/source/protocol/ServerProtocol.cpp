/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#include "protocol/ServerProtocol.hpp"

namespace server::protocol
{
    auto handleReceivedPing(const NetworkData &data) -> void
    {
        const Packet &pingPacket = data.getPacket();

        engine::logger::Logger::debug("Received PING");

        std::string message(pingPacket.getPayload().begin(), pingPacket.getPayload().end());

        engine::logger::Logger::info("PING Payload: " + message);
    }

    auto handleSendPong(const std::shared_ptr<Handler> &server, const NetworkData &data) -> void
    {
        engine::logger::Logger::debug("Sending PONG");

        Packet pongPacket(static_cast<uint8_t>(rtype::protocol::OpCode::PONG));
        pongPacket << "Pong Response from Server";

        NetworkData pongData(pongPacket, data.getEndpoint());

        server->sendTo(pongData.getPacket(), pongData.getEndpoint());
    }
}
