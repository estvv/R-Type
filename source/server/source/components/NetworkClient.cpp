/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkClient
*/

#include "components/NetworkClient.hpp"

namespace server::components
{
    NetworkClient::NetworkClient(const engine::network::Endpoint &endpoint, uint32_t id) :
        _endpoint(endpoint), _id(id)
    {
    }

    auto NetworkClient::getEndpoint(void) const -> const engine::network::Endpoint &
    {
        return this->_endpoint;
    }

    auto NetworkClient::getId(void) const -> uint32_t
    {
        return this->_id;
    }

    auto NetworkClient::setEndpoint(const engine::network::Endpoint &endpoint) -> void
    {
        this->_endpoint = endpoint;
    }

    auto NetworkClient::setId(uint32_t id) -> void
    {
        this->_id = id;
    }
}
