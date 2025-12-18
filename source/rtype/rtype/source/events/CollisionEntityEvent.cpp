/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionEntityEvent
*/

#include "events/CollisionEntityEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const CollisionEntityEvent &event) -> std::ostream &
    {
        return os << "CollisionEntityEvent(EntityA ID: " << event.getNetworkIdA() << ", EntityB ID: " << event.getNetworkIdB() << ")";
    }

    CollisionEntityEvent::CollisionEntityEvent(enums::EventOrigin origin, uint32_t networkIdA, uint32_t networkIdB) :
        Event(origin), _networkIdA(networkIdA), _networkIdB(networkIdB)
    {
    }

    auto CollisionEntityEvent::getNetworkIdA(void) const -> uint32_t
    {
        return this->_networkIdA;
    }

    auto CollisionEntityEvent::getNetworkIdB(void) const -> uint32_t
    {
        return this->_networkIdB;
    }
}
