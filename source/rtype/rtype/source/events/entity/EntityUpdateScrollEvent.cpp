/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityUpdateScrollEvent
*/

#include "events/entity/EntityUpdateScrollEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const EntityUpdateScrollEvent &event) -> std::ostream &
    {
        return os << "EntityUpdateScrollEvent { networkId: " << event.getNetworkId() << ", speed: " << event.getSpeed() << ", offset: " << event.getOffset() << ", stopX: " << event.getStopX() << " }";
    }

    EntityUpdateScrollEvent::EntityUpdateScrollEvent(enums::EventOrigin origin, uint32_t networkId, float speed, float offset, float stopX) :
        Event(origin), _networkId(networkId), _speed(speed), _offset(offset), _stopX(stopX)
    {
    }

    auto EntityUpdateScrollEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto EntityUpdateScrollEvent::getSpeed(void) const -> float
    {
        return this->_speed;
    }

    auto EntityUpdateScrollEvent::getOffset(void) const -> float
    {
        return this->_offset;
    }

    auto EntityUpdateScrollEvent::getStopX(void) const -> float
    {
        return this->_stopX;
    }
}
