/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AckConnectEvent
*/

#include "events/AckConnectEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const AckConnectEvent &event) -> std::ostream &
    {
        return os << "AckConnectEvent { networkId: " << event.getNetworkId() << " }";
    }

    AckConnectEvent::AckConnectEvent(enums::EventOrigin origin, uint32_t networkId) :
        Event(origin), _networkId(networkId)
    {
    }

    auto AckConnectEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }
}
