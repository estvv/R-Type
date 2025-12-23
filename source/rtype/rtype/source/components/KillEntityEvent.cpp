/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** KillEntityEvent
*/

#include "events/KillEntityEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const KillEntityEvent &event) -> std::ostream &
    {
        os << "KillEntityEvent { networkId: " << event.getNetworkId() << " }";
        return os;
    }

    KillEntityEvent::KillEntityEvent(enums::EventOrigin origin, uint32_t networkId) :
        Event(origin), _networkId(networkId)
    {
    }

    auto KillEntityEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }
}
