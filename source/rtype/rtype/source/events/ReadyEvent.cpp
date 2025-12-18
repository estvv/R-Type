/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** ReadyEvent
*/

#include "events/ReadyEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const ReadyEvent &) -> std::ostream &
    {
        return os << "ReadyEvent {}";
    }

    ReadyEvent::ReadyEvent(enums::EventOrigin origin) :
        Event(origin)
    {
    }
}
