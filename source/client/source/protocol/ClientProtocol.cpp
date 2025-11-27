/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#include "protocol/ClientProtocol.hpp"

namespace protocol
{
    auto commandPing(ecs::Registry &, const std::shared_ptr<network::handlers::ClientHandler> &server, network::NetworkData &data) -> void
    {
        const network::Packet &pingPacket = data.getPacket();

        logger::Logger::info("Received PING command: ");

        std::size_t i = 0;

        for (const auto &byte : pingPacket.getPayload()) {
            logger::Logger::info("Payload at " + std::to_string(i) + " byte: " + std::to_string(byte));
            i++;
        }

        const network::Packet &pongPacket = data.getPacket();

        pongPacket << "PONG response";

        server->sendTo(pongPacket, data.getEndpoint());
    }

    auto commandPong(ecs::Registry &, const std::shared_ptr<network::handlers::ClientHandler> &, network::NetworkData &data) -> void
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
