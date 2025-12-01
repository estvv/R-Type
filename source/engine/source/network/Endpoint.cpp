/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Endpoint
*/

#include "network/Endpoint.hpp"

namespace engine::network
{
    Endpoint::Endpoint(asio::ip::udp udp, unsigned short port) :
        _endpoint(udp, port)
    {
    }

    Endpoint::Endpoint(const asio::ip::udp::endpoint &endpoint) :
        _endpoint(endpoint)
    {
    }

    Endpoint::Endpoint(const asio::ip::basic_resolver_entry<asio::ip::udp> &resolverEntry) :
        _endpoint(resolverEntry.endpoint())
    {
    }

    auto Endpoint::operator<(const Endpoint &other) const -> bool
    {
        return this->_endpoint < other._endpoint;
    }

    auto Endpoint::operator==(const Endpoint &other) const -> bool
    {
        return this->_endpoint == other._endpoint;
    }

    [[nodiscard]] auto Endpoint::getAddress(void) const -> std::string
    {
        return this->_endpoint.address().to_string();
    }

    [[nodiscard]] auto Endpoint::getPort(void) const -> unsigned short
    {
        return this->_endpoint.port();
    }

    [[nodiscard]] auto Endpoint::getInstance(void) -> asio::ip::udp::endpoint &
    {
        return this->_endpoint;
    }

    [[nodiscard]] auto Endpoint::getInstance(void) const -> const asio::ip::udp::endpoint &
    {
        return this->_endpoint;
    }
}
