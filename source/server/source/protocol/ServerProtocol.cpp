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

        logger::Logger::info("Received PING");

        std::size_t i = 0;

        for (const auto &byte : pingPacket.getPayload()) {
            logger::Logger::info("Payload at " + std::to_string(i) + " byte: " + std::to_string(byte));
            i++;
        }
    }

    auto handleSendPong(const std::shared_ptr<Handler> &server, const NetworkData &data) -> void
    {
        logger::Logger::info("Sending PONG");

        Packet pongPacket(static_cast<uint8_t>(game::protocol::OpCode::PONG));
        pongPacket << "Pong Response from Server";

        NetworkData pongData(pongPacket, data.getEndpoint());

        server->sendTo(pongData.getPacket(), pongData.getEndpoint());
    }
}
