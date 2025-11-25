/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Endpoint
*/

#include "network/Endpoint.hpp"

namespace network
{
    Endpoint::Endpoint(asio::ip::udp udp, unsigned short port) :
        _endpoint(udp, port)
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

    auto Endpoint::getAddress(void) const -> std::string
    {
        return this->_endpoint.address().to_string();
    }

    auto Endpoint::getPort(void) const -> unsigned short
    {
        return this->_endpoint.port();
    }

    auto Endpoint::getInstance(void) -> asio::ip::udp::endpoint &
    {
        return this->_endpoint;
    }

    auto Endpoint::getInstance(void) const -> const asio::ip::udp::endpoint &
    {
        return this->_endpoint;
    }
}
