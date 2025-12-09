/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionEvent
*/

#include "events/CollisionEvent.hpp"

namespace rtype::events
{
    CollisionEvent::CollisionEvent(const EntityId &entityA, const EntityId &entityB) :
        _entityA(entityA), _entityB(entityB)
    {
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
