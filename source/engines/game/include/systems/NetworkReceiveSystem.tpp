/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkReceiveSystem
*/

#include "systems/NetworkReceiveSystem.hpp"

namespace game::systems
{
    template <typename OpCodeType, uint16_t BufferSize>
    NetworkReceiveSystem<OpCodeType, BufferSize>::NetworkReceiveSystem(std::shared_ptr<game::network::handlers::ANetworkHandler<BufferSize>> server) :
        _server(server)
    {
    }

    template <typename OpCodeType, uint16_t BufferSize>
    auto NetworkReceiveSystem<OpCodeType, BufferSize>::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<rtype::components::NetworkDriver<BufferSize>> &handlers) -> void
    {
        for (auto &&[i, handler] : engine::ecs::Zipper(handlers)) {
            (void)handler;

            while (this->_server->hasMessages()) {
                auto msg = this->_server->popMessage();

                game::network::Packet      packet   = msg.getPacket();
                game::network::Endpoint    endpoint = msg.getEndpoint();
                game::network::NetworkData data(packet, endpoint);
                OpCodeType                 op = static_cast<OpCodeType>(packet.getOpcode());

                if (this->_handlers.find(op) != this->_handlers.end()) {
                    this->_handlers[op](registry, this->_server, data);
                } else {
                    engine::logger::Logger::warn("Unknown OpCode received: " + std::to_string(static_cast<int>(op)));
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
