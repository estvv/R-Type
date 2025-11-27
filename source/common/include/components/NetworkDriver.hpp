/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkDriver
*/

#pragma once

#include <memory>
#include "network/ANetworkHandler.hpp"

namespace components
{
    template <uint16_t BufferSize>
    class NetworkDriver
    {
        public:
            NetworkDriver(std::shared_ptr<network::ANetworkHandler<BufferSize>> instance);

            ~NetworkDriver() = default;

            auto getNetworkInstance(void) const -> std::shared_ptr<network::ANetworkHandler<BufferSize>>;

            auto setNetworkInstance(std::shared_ptr<network::ANetworkHandler<BufferSize>> instance) -> void = delete;

        private:
            std::shared_ptr<network::ANetworkHandler<BufferSize>> _instance;
    };
}

#include "components/NetworkDriver.tpp"
