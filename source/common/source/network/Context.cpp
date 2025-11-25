/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Context
*/

#include "network/Context.hpp"

namespace network
{
    auto Context::run(void) -> void
    {
        this->_io_context.run();
    }

    auto Context::stop(void) -> void
    {
        this->_io_context.stop();
    }

    auto Context::getInstance(void) -> asio::io_context &
    {
        return this->_io_context;
    }
}
