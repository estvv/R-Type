/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#include "protocol/ClientProtocol.hpp"

namespace protocol
{
    auto commandSendPing(const std::shared_ptr<network::handlers::ClientHandler> &client, const network::NetworkData &data) -> void
    {
        logger::Logger::info("Sending PING");

        network::Packet pingPacket(enums::OpCode::PING);
        pingPacket << "Ping Request from Client";

        network::NetworkData pingData(pingPacket, data.getEndpoint());

        client->sendTo(pingData.getPacket(), pingData.getEndpoint());
    }

    auto commandReceivedPong(const network::NetworkData &data) -> void
    {
        const network::Packet &pongPacket = data.getPacket();

        logger::Logger::info("Received PONG command: ");

        std::size_t i = 0;

        for (const auto &byte : pongPacket.getPayload()) {
            logger::Logger::info("Payload at " + std::to_string(i) + " byte: " + std::to_string(byte));
            i++;
        }
    }
}
