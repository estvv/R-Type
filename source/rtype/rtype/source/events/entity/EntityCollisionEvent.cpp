/*
** EPITECH PROJECT, 2026
** r-type
** File description:
** EntityCollisionEvent
*/

#include "events/entity/EntityCollisionEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const EntityCollisionEvent &event) -> std::ostream &
    {
        return os << "EntityCollisionEvent (EntityA ID: " << event.getNetworkIdA() << ", EntityB ID: " << event.getNetworkIdB() << ")";
    }

    EntityCollisionEvent::EntityCollisionEvent(enums::EventOrigin origin, uint32_t networkIdA, uint32_t networkIdB) :
        Event(origin), _networkIdA(networkIdA), _networkIdB(networkIdB)
    {
    }

    auto EntityCollisionEvent::getNetworkIdA(void) const -> uint32_t
    {
        return this->_networkIdA;
    }

    auto EntityCollisionEvent::getNetworkIdB(void) const -> uint32_t
    {
        return this->_networkIdB;
    }
}
