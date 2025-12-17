/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionEvent
*/

#include "events/CollisionEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const CollisionEvent &event) -> std::ostream &
    {
        return os << "CollisionEvent(EntityA ID: " << event.getNetworkIdA() << ", EntityB ID: " << event.getNetworkIdB() << ")";
    }

    CollisionEvent::CollisionEvent(EventOrigin origin, int networkIdA, int networkIdB) :
        Event(origin), _networkIdA(networkIdA), _networkIdB(networkIdB)
    {
    }

    auto CollisionEvent::getNetworkIdA(void) const -> int
    {
        return this->_networkIdA;
    }

    auto CollisionEvent::getNetworkIdB(void) const -> int
    {
        return this->_networkIdB;
    }
}
