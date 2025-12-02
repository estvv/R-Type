/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Resolver
*/

#include "network/Resolver.hpp"

namespace engine::network
{
    Resolver::Resolver(Context &context) :
        _resolver(context.getInstance())
    {
    }

    auto Resolver::resolve(const asio::ip::udp &protocol, const std::string &host, const std::string &port) -> asio::ip::udp::resolver::results_type
    {
        return _resolver.resolve(protocol, host, port);
    }
}
