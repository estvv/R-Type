/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkDriver
*/

#pragma once

#include "components/NetworkDriver.hpp"

namespace game::components
{
    template <uint16_t BufferSize>
    NetworkDriver<BufferSize>::NetworkDriver(std::shared_ptr<game::network::handlers::ANetworkHandler<BufferSize>> instance) :
        _instance(instance)
    {
    }

    template <uint16_t BufferSize>
    NetworkDriver<BufferSize>::NetworkDriver(const NetworkDriver &other) :
        _instance(other._instance)
    {
    }

    template <uint16_t BufferSize>
    NetworkDriver<BufferSize>::NetworkDriver(NetworkDriver &&other) noexcept :
        _instance(std::move(other._instance))
    {
    }

    template <uint16_t BufferSize>
    auto NetworkDriver<BufferSize>::operator=(const NetworkDriver &other) -> NetworkDriver &
    {
        if (this != &other) {
            this->_instance = other._instance;
        }
        return *this;
    }

    template <uint16_t BufferSize>
    auto NetworkDriver<BufferSize>::operator=(NetworkDriver &&other) noexcept -> NetworkDriver &
    {
        if (this != &other) {
            this->_instance = std::move(other._instance);
        }
        return *this;
    }

    template <uint16_t BufferSize>
    auto NetworkDriver<BufferSize>::getNetworkInstance(void) const -> std::shared_ptr<game::network::handlers::ANetworkHandler<BufferSize>>
    {
        return this->_instance;
    }
}
