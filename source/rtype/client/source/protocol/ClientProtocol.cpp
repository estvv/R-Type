/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#include "protocol/ClientProtocol.hpp"

namespace client::protocol
{
    auto handleSendPing(const std::shared_ptr<Handler> &client, const NetworkData &data) -> void
    {
        engine::logger::Logger::debug("Sending PING");

        Packet pingPacket(static_cast<uint8_t>(rtype::protocol::OpCode::PING));
        pingPacket << "Ping Request from Client";

        client->sendTo({pingPacket, data.getEndpoint()});
    }

    auto handleReceivedPong(const NetworkData &data) -> void
    {
        const Packet &pongPacket = data.getPacket();

        engine::logger::Logger::debug("Received PONG");

        std::string message(pongPacket.getPayload().begin(), pongPacket.getPayload().end());

        engine::logger::Logger::info("PONG Payload: " + message);
    }
}
