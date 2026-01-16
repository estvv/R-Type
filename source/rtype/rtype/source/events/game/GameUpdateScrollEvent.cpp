/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** GameUpdateScrollEvent
*/

#include "events/game/GameUpdateScrollEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const GameUpdateScrollEvent &event) -> std::ostream &
    {
        return os << "GameUpdateScrollEvent: (speed: " << event.getSpeed() << ", offset: " << event.getOffset() << ")";
    }

    GameUpdateScrollEvent::GameUpdateScrollEvent(enums::EventOrigin origin, float speed, float offset) :
        Event(origin), _speed(speed), _offset(offset)
    {
    }

    auto GameUpdateScrollEvent::getSpeed(void) const -> float
    {
        return this->_speed;
    }

    auto GameUpdateScrollEvent::getOffset(void) const -> float
    {
        return this->_offset;
    }
}
