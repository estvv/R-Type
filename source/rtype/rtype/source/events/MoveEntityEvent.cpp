/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MoveEntityEvent.cpp
*/

#include "events/MoveEntityEvent.hpp"

namespace rtype::events
{
    MoveEntityEvent::MoveEntityEvent(float x, float y) :
        _position({x, y})
    {
    }

    auto MoveEntityEvent::getPosition(void) const -> engine::math::Point2D
    {
        return this->_position;
    }

    auto MoveEntityEvent::setPosition(engine::math::Point2D position) -> void
    {
        this->_position = position;
    }
}
