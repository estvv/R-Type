/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** NetworkConnectEvent
*/

#include "events/network/NetworkConnectEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const NetworkConnectEvent &event) -> std::ostream &
    {
        return os << "NetworkConnectEvent { username: " << event.getUsername() << ", endpoint: " << event.getEndpoint().getAddress() << ":" << event.getEndpoint().getPort() << " }";
    }

    NetworkConnectEvent::NetworkConnectEvent(enums::EventOrigin origin, const std::string &username, const game::network::Endpoint &endpoint) :
        Event(origin), _username(username), _endpoint(endpoint)
    {
    }

    auto NetworkConnectEvent::getUsername(void) const -> std::string
    {
        return this->_username;
    }

    auto NetworkConnectEvent::getEndpoint(void) const -> game::network::Endpoint
    {
        return this->_endpoint;
    }
}
