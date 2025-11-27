/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkReceiveSystem
*/

#pragma once

#include <map>

#include "components/NetworkDriver.hpp"
#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"
#include "enums/OpCode.hpp"
#include "network/handlers/ANetworkHandler.hpp"
#include "network/NetworkData.hpp"

namespace systems
{
    /**
     * @brief The Network Receive System
     *
     * @tparam MessageType Type of the message
     * @tparam BufferSize Size of the buffer
     */
    template <uint16_t BufferSize>
    class NetworkReceiveSystem
    {
        public:
            using PacketHandler = std::function<void(ecs::Registry &, std::shared_ptr<network::handlers::ANetworkHandler<BufferSize>>, network::NetworkData &)>;

            NetworkReceiveSystem(std::shared_ptr<network::handlers::ANetworkHandler<BufferSize>> server);

            ~NetworkReceiveSystem() = default;

            auto operator()(ecs::Registry &registry, ecs::SparseArray<components::NetworkDriver<BufferSize>> &drivers) -> void;

            auto setHandler(enums::OpCode op, PacketHandler handler) -> void;

        private:
            std::shared_ptr<network::handlers::ANetworkHandler<BufferSize>> _server;

            std::map<enums::OpCode, PacketHandler> _handlers;
    };
}

#include "systems/NetworkReceiveSystem.tpp"
