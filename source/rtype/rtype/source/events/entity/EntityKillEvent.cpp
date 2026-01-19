/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityKillEvent
*/

#include "events/entity/EntityKillEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const EntityKillEvent &event) -> std::ostream &
    {
        return os << "EntityKillEvent { networkId: " << event.getNetworkId() << " }";
    }

    EntityKillEvent::EntityKillEvent(enums::EventOrigin origin, uint32_t networkId) :
        Event(origin), _networkId(networkId)
    {
    }

    auto EntityKillEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }
}
