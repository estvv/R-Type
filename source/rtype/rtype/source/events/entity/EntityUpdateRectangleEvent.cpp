/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityUpdateRectangleEvent
*/

#include "events/entity/EntityUpdateRectangleEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const EntityUpdateRectangleEvent &event) -> std::ostream &
    {
        return os << "EntityUpdateRectangleEvent { " << "networkId: " << event.getNetworkId() << ", size: (" << event.getSize().getX() << ", " << event.getSize().getY() << ")" << " }";
        ;
    }

    EntityUpdateRectangleEvent::EntityUpdateRectangleEvent(enums::EventOrigin origin, uint32_t networkId, int16_t w, int16_t h) :
        Event(origin), _networkId(networkId), _size{w, h}
    {
    }

    auto EntityUpdateRectangleEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto EntityUpdateRectangleEvent::getSize(void) const -> engine::math::Point2D<int16_t>
    {
        return this->_size;
    }
}
