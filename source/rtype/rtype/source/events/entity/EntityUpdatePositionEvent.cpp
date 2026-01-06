/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** EntityUpdatePositionEvent
*/

#include "events/entity/EntityUpdatePositionEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const EntityUpdatePositionEvent &event) -> std::ostream &
    {
        return os << "EntityUpdatePositionEvent {" << " networkId: " << event.getNetworkId() << ", position: { x: " << event.getPosition().getX() << ", y: " << event.getPosition().getY() << " }";
    }

    EntityUpdatePositionEvent::EntityUpdatePositionEvent(enums::EventOrigin origin, uint32_t networkId, uint16_t x, uint16_t y) :
        Event(origin), _networkId(networkId), _position(x, y)
    {
    }

    auto EntityUpdatePositionEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto EntityUpdatePositionEvent::getPosition(void) const -> engine::math::Point2D<uint16_t>
    {
        return this->_position;
    }
}
