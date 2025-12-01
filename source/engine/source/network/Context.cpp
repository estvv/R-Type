/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Context
*/

#include "network/Context.hpp"

namespace engine::network
{
    auto Context::run(void) -> void
    {
        this->_ioContext.run();
    }

    auto Context::stop(void) -> void
    {
        this->_ioContext.stop();
    }

    auto Context::getInstance(void) -> asio::io_context &
    {
        return this->_ioContext;
    }
}
