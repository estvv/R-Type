/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkReceiveSystem
*/

#pragma once

#include "systems/NetworkReceiveSystem.hpp"

namespace game::systems
{
    template <typename OpCodeType, uint16_t BufferSize>
    NetworkReceiveSystem<OpCodeType, BufferSize>::NetworkReceiveSystem(std::shared_ptr<game::network::handlers::ANetworkHandler<BufferSize>> server) :
        _server(server)
    {
    }

    template <typename OpCodeType, uint16_t BufferSize>
    auto NetworkReceiveSystem<OpCodeType, BufferSize>::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<game::components::NetworkDriver<BufferSize>> &handlers) -> void
    {
        for (auto &&[i, handler] : engine::ecs::Zipper(handlers)) {
            (void)handler;

            while (this->_server->hasMessages()) {
                auto msg = this->_server->popMessage();

                game::network::Packet packet = msg.getPacket();
                game::network::Endpoint endpoint = msg.getEndpoint();
                game::network::NetworkData data(packet, endpoint);
                OpCodeType op = static_cast<OpCodeType>(packet.getOpcode());

                if (packet.isReliable() && this->_ackOpCode.has_value()) {
                    this->_server->sendTo(game::network::Packet(static_cast<uint8_t>(this->_ackOpCode.value())), endpoint);
                }

                if (this->_handlers.find(op) != this->_handlers.end()) {
                    this->_handlers[op](data);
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

    template <typename OpCodeType, uint16_t BufferSize>
    auto NetworkReceiveSystem<OpCodeType, BufferSize>::setAckOpCode(OpCodeType op) -> void
    {
        this->_ackOpCode = op;
    }
}
