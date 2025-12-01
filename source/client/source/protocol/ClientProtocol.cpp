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
        logger::Logger::info("Sending PING");

        Packet pingPacket(static_cast<uint8_t>(game::protocol::OpCode::PING));
        pingPacket << "Ping Request from Client";

        client->sendTo({pingPacket, data.getEndpoint()});
    }

    auto handleReceivedPong(const NetworkData &data) -> void
    {
        const Packet &pongPacket = data.getPacket();

        logger::Logger::info("Received PONG command: ");

        std::size_t i = 0;

        for (const auto &byte : pongPacket.getPayload()) {
            logger::Logger::info("Payload at " + std::to_string(i) + " byte: " + std::to_string(byte));
            i++;
        }
    }
}
