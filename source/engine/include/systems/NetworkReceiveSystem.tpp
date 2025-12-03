/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkReceiveSystem
*/

#include "systems/NetworkReceiveSystem.hpp"

namespace engine::systems
{
    template <typename OpCodeType, uint16_t BufferSize>
    NetworkReceiveSystem<OpCodeType, BufferSize>::NetworkReceiveSystem(std::shared_ptr<network::handlers::ANetworkHandler<BufferSize>> server) :
        _server(server)
    {
    }

    template <typename OpCodeType, uint16_t BufferSize>
    auto NetworkReceiveSystem<OpCodeType, BufferSize>::operator()(engine::ecs::Registry &registry, ecs::SparseArray<components::NetworkDriver<BufferSize>> &handlers) -> void
    {
        for (auto &&[i, handler] : ecs::Zipper(handlers)) {
            (void)handler;

            while (this->_server->hasMessages()) {
                auto msg = this->_server->popMessage();

                network::Packet      packet   = msg.getPacket();
                network::Endpoint    endpoint = msg.getEndpoint();
                network::NetworkData data(packet, endpoint);
                OpCodeType           op = static_cast<OpCodeType>(packet.getOpcode());

                if (this->_handlers.find(op) != this->_handlers.end()) {
                    this->_handlers[op](registry, this->_server, data);
                } else {
                    logger::Logger::warn("Unknown OpCode received: " + std::to_string(static_cast<int>(op)));
                }
            }
        }
    }

    template <typename OpCodeType, uint16_t BufferSize>
    auto NetworkReceiveSystem<OpCodeType, BufferSize>::setHandler(OpCodeType op, PacketHandler handler) -> void
    {
        this->_handlers[op] = handler;
    }
}
