/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkConnectAckEvent
*/

#include "events/network/NetworkConnectAckEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const NetworkConnectAckEvent &event) -> std::ostream &
    {
        return os << "NetworkConnectAckEvent { networkId: " << event.getNetworkId() << " }";
    }

    NetworkConnectAckEvent::NetworkConnectAckEvent(enums::EventOrigin origin, uint32_t networkId, const game::network::Endpoint &endpoint) :
        Event(origin), _networkId(networkId), _endpoint(endpoint)
    {
    }

    auto NetworkConnectAckEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto NetworkConnectAckEvent::getEndpoint(void) const -> game::network::Endpoint
    {
        return this->_endpoint;
    }
}
