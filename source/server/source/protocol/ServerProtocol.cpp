/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#include "protocol/ServerProtocol.hpp"

namespace protocol
{
    auto commandReceivedPing(const network::NetworkData &data) -> void
    {
        const network::Packet &pingPacket = data.getPacket();

        logger::Logger::info("Received PING");

        std::size_t i = 0;

        for (const auto &byte : pingPacket.getPayload()) {
            logger::Logger::info("Payload at " + std::to_string(i) + " byte: " + std::to_string(byte));
            i++;
        }
    }

    auto commandSendPong(const std::shared_ptr<network::handlers::ServerHandler> &server, const network::NetworkData &data) -> void
    {
        logger::Logger::info("Sending PONG");

        network::Packet pongPacket(enums::OpCode::PONG);
        pongPacket << "Pong Response from Server";

        network::NetworkData pongData(pongPacket, data.getEndpoint());

        server->sendTo(pongData.getPacket(), pongData.getEndpoint());
    }
}
