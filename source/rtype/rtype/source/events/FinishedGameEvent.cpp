/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** FinishedGameEvent
*/

#include "events/FinishedGameEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const FinishedGameEvent &) -> std::ostream &
    {
        return os << "FinishedGameEvent {}";
    }

    FinishedGameEvent::FinishedGameEvent(enums::EventOrigin origin) :
        Event(origin)
    {
    }
}
