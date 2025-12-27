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

    NetworkConnectAckEvent::NetworkConnectAckEvent(enums::EventOrigin origin, uint32_t networkId) :
        Event(origin), _networkId(networkId)
    {
    }

    auto NetworkConnectAckEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }
}
