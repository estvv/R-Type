/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Resolver
*/

#pragma once

#include <asio.hpp>

namespace network
{
    class Resolver
    {
        public:
            Resolver();
            ~Resolver();

        private:
            asio::io_context _ioContext;
            asio::ip::udp::resolver _resolver;
    };
}
