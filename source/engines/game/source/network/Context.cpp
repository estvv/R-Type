/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Context
*/

#include "network/Context.hpp"

namespace game::network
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
