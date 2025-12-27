/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Event
*/

#include "events/Event.hpp"

namespace rtype::events
{
    Event::Event(enums::EventOrigin origin) :
        _origin(origin)
    {
    }

    auto Event::getOrigin(void) const -> enums::EventOrigin
    {
        return this->_origin;
    }
}
