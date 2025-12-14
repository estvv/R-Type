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
        return os << "CollisionEvent(EntityA ID: " << event.getEntityA().getID() << ", EntityB ID: " << event.getEntityB().getID() << ")";
    }

    CollisionEvent::CollisionEvent(EventOrigin origin, int networkId, const EntityId &entityA, const EntityId &entityB) :
        Event(origin), _networkId(networkId), _entityA(entityA), _entityB(entityB)
    {
    }

    auto CollisionEvent::getNetworkId(void) const -> int
    {
        return this->_networkId;
    }

    auto CollisionEvent::setNetworkId(int networkId) -> void
    {
        this->_networkId = networkId;
    }

    auto CollisionEvent::getData(void) const -> NetworkData
    {
        return this->_data;
    }

    auto CollisionEvent::setData(const NetworkData &data) -> void
    {
        this->_data = data;
    }

    auto CollisionEvent::getEntityA() const -> EntityId
    {
        return this->_entityA;
    }

    auto CollisionEvent::getEntityB() const -> EntityId
    {
        return this->_entityB;
    }
}
