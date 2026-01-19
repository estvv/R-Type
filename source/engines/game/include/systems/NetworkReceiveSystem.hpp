/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** NetworkReceiveSystem
*/

#pragma once

#include <map>
#include <optional>

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

#include "components/NetworkDriver.hpp"

#include "network/NetworkData.hpp"
#include "network/handlers/ANetworkHandler.hpp"

#include "logger/Logger.hpp"

namespace game::systems
{
    /**
     * @brief The Network Receive System
     *
     * @tparam MessageType Type of the message
     * @tparam BufferSize Size of the buffer
     */
    template <typename OpCodeType, uint16_t BufferSize>
    class NetworkReceiveSystem
    {
        public:
            /**
             * @brief Type definition for packet handler functions
             */
            using PacketHandler = std::function<void(game::network::NetworkData &)>;

            /**
             * @brief Construct a new Network Receive System object
             *
             * @param server The network handler instance
             */
            NetworkReceiveSystem(std::shared_ptr<game::network::handlers::ANetworkHandler<BufferSize>> server);

            /**
             * @brief Destroy the Network Receive System object
             */
            ~NetworkReceiveSystem() = default;

            /**
             * @brief Process incoming network packets
             *
             * @param registry The ECS registry
             * @param drivers NetworkDriver components
             */
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<game::components::NetworkDriver<BufferSize>> &handlers) -> void;

            /**
             * @brief Set a packet handler for a specific OpCode
             *
             * @param op The OpCode
             * @param handler The packet handler function
             */
            auto setHandler(OpCodeType op, PacketHandler handler) -> void;

            /**
             * @brief Set the Ack OpCode object
             *
             * @param op The OpCode to use for ACKs
             */
            auto setAckOpCode(OpCodeType op) -> void;

        private:
            /**
             * @brief The network handler instance
             */
            std::shared_ptr<game::network::handlers::ANetworkHandler<BufferSize>> _server;

            /**
             * @brief Map of OpCodes to their corresponding packet handlers
             */
            std::map<OpCodeType, PacketHandler> _handlers;

            /**
             * @brief The OpCode to use for ACKs
             */
            std::optional<OpCodeType> _ackOpCode;
    };
}

#include "systems/NetworkReceiveSystem.tpp"
