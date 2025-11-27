/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkReceiveSystem
*/

#include "systems/NetworkReceiveSystem.hpp"

namespace systems
{
    template <uint16_t BufferSize>
    NetworkReceiveSystem<BufferSize>::NetworkReceiveSystem(std::shared_ptr<network::handlers::ANetworkHandler<BufferSize>> server) :
        _server(server)
    {
    }

    template <uint16_t BufferSize>
    auto NetworkReceiveSystem<BufferSize>::operator()(ecs::Registry &registry, ecs::SparseArray<components::NetworkDriver<BufferSize>> &handlers) -> void
    {
        for (auto &&[i, handler] : ecs::Zipper(handlers)) {
            (void)handler;

            while (this->_server->hasMessages()) {
                auto msg = this->_server->popMessage();
                logger::Logger::info("Processing message from: " + std::to_string(static_cast<int>(msg.getPacket().getOpcode())));
                network::Packet      packet   = msg.getPacket();
                network::Endpoint    endpoint = msg.getEndpoint();
                network::NetworkData data(packet, endpoint);
                enums::OpCode        op = packet.getOpcode();

                if (this->_handlers.find(op) != this->_handlers.end()) {
                    this->_handlers[op](registry, this->_server, data);
                } else {
                    logger::Logger::warn("Unknown OpCode received: " + std::to_string(static_cast<int>(op)));
                }
            }
        }
    }

    template <uint16_t BufferSize>
    auto NetworkReceiveSystem<BufferSize>::setHandler(enums::OpCode op, PacketHandler handler) -> void
    {
        this->_handlers[op] = handler;
    }
}
