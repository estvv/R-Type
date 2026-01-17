/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameFinishedEvent
*/

#include "events/game/GameFinishedEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const GameFinishedEvent &) -> std::ostream &
    {
        return os << "GameFinishedEvent { }";
    }

    GameFinishedEvent::GameFinishedEvent(enums::EventOrigin origin) :
        Event(origin)
    {
    }
}
