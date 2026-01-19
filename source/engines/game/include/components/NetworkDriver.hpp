/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** NetworkDriver
*/

#pragma once

#include <memory>
#include "network/handlers/ANetworkHandler.hpp"

namespace game::components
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
             * @brief Copy constructor
             *
             * @param other The other NetworkDriver to copy from
             */
            NetworkDriver(const NetworkDriver &other);

            /**
             * @brief Move constructor
             *
             * @param other The other NetworkDriver to move from
             */
            NetworkDriver(NetworkDriver &&other) noexcept;

            /**
             * @brief Destroy the Network Driver object
             */
            ~NetworkDriver() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param other The other NetworkDriver to copy from
             * @return Reference to this NetworkDriver
             */
            auto operator=(const NetworkDriver &other) -> NetworkDriver &;

            /**
             * @brief Move assignment operator
             *
             * @param other The other NetworkDriver to move from
             * @return Reference to this NetworkDriver
             */
            auto operator=(NetworkDriver &&other) noexcept -> NetworkDriver &;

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
