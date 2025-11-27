/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Context
*/

#pragma once

#include <asio.hpp>

namespace network
{
    class Context
    {
        public:
            Context(void)                       = default;
            ~Context(void)                      = default;
            Context(const Context &)            = delete;
            Context &operator=(const Context &) = delete;

            void run(void);

            void stop(void);

            auto getInstance(void) -> asio::io_context &;

        private:
            asio::io_context _io_context;
    };
}
