/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityUpdatePositionEvent
*/

#include "events/entity/EntityUpdatePositionEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const EntityUpdatePositionEvent &event) -> std::ostream &
    {
        return os << "EntityUpdatePositionEvent {" << " networkId: " << event.getNetworkId() << ", position: { x: " << event.getPosition().getX() << ", y: " << event.getPosition().getY() << " }"
                  << ", lastProcessedInputId: " << event.getLastProcessedInputId() << " }";
    }

    EntityUpdatePositionEvent::EntityUpdatePositionEvent(enums::EventOrigin origin, uint32_t networkId, int16_t x, int16_t y, uint32_t lastProcessedInputId) :
        Event(origin), _networkId(networkId), _position(x, y), _lastProcessedInputId(lastProcessedInputId)
    {
    }

    auto EntityUpdatePositionEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto EntityUpdatePositionEvent::getPosition(void) const -> engine::math::Point2D<int16_t>
    {
        return this->_position;
    }

    auto EntityUpdatePositionEvent::getLastProcessedInputId(void) const -> uint32_t
    {
        return this->_lastProcessedInputId;
    }
}
