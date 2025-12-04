/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkDriver
*/

#pragma once

#include <memory>
#include "network/handlers/ANetworkHandler.hpp"

namespace rtype::components
{
    template <uint16_t BufferSize>
    class NetworkDriver
    {
        public:
            /**
             * @brief Construct a new Network Driver object
             *
             * @param instance Shared pointer to the network handler instance
             */
            NetworkDriver(std::shared_ptr<game::network::handlers::ANetworkHandler<BufferSize>> instance);

            /**
             * @brief Destroy the Network Driver object
             */
            ~NetworkDriver() = default;

            /**
             * @brief Get the Network Instance object
             *
             * @return The network handler instance
             */
            auto getNetworkInstance(void) const -> std::shared_ptr<game::network::handlers::ANetworkHandler<BufferSize>>;

            /**
             * @brief Set the Network Instance object
             *
             * @param instance Shared pointer to the network handler instance
             */
            auto setNetworkInstance(std::shared_ptr<game::network::handlers::ANetworkHandler<BufferSize>> instance) -> void = delete;

        private:
            /**
             * @brief Shared pointer to the network handler instance
             */
            std::shared_ptr<game::network::handlers::ANetworkHandler<BufferSize>> _instance;
    };
}

#include "components/NetworkDriver.tpp"
