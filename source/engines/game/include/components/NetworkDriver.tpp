/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkDriver
*/

#include "components/NetworkDriver.hpp"

namespace rtype::components
{
    template <uint16_t BufferSize>
    NetworkDriver<BufferSize>::NetworkDriver(std::shared_ptr<game::network::handlers::ANetworkHandler<BufferSize>> instance) :
        _instance(instance)
    {
    }

    template <uint16_t BufferSize>
    auto NetworkDriver<BufferSize>::getNetworkInstance(void) const -> std::shared_ptr<game::network::handlers::ANetworkHandler<BufferSize>>
    {
        return this->_instance;
    }
}
