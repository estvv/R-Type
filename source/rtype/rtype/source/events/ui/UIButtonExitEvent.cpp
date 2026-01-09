/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** UIButtonExitEvent.cpp
*/

#include "events/ui/UIButtonExitEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const UIButtonExitEvent &) -> std::ostream &
    {
        return os << "UIButtonExitEvent { }";
    }

    UIButtonExitEvent::UIButtonExitEvent() :
        Event(enums::EventOrigin::LOCAL)
    {
    }
}
