/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkDisconnectEvent
*/

#include "events/network/NetworkDisconnectEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const NetworkDisconnectEvent &event) -> std::ostream &
    {
        return os << "NetworkDisconnectEvent { networkId: " << event.getNetworkId() << " }";
    }

    NetworkDisconnectEvent::NetworkDisconnectEvent(enums::EventOrigin origin, const game::network::Endpoint &endpoint, uint32_t networkId) :
        Event(origin), _endpoint(endpoint), _networkId(networkId)
    {
    }

    auto NetworkDisconnectEvent::getEndpoint(void) const -> game::network::Endpoint
    {
        return this->_endpoint;
    }

    auto NetworkDisconnectEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }
}
