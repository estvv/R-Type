/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Resolver
*/

#pragma once

#include <asio.hpp>

#include "network/Context.hpp"

namespace network
{
    class Resolver
    {
        public:
            Resolver(Context &context);
            ~Resolver() = default;

            auto resolve(const asio::ip::udp &protocol, const std::string &host, const std::string &port) -> asio::ip::udp::resolver::results_type;

        private:
            asio::ip::udp::resolver _resolver;
    };
}
