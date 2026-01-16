/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** UIActionEvent.cpp
*/

#include "events/ui/UIActionEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const UIActionEvent &event) -> std::ostream &
    {
        return os << "UIActionEvent { action: " << event.getAction() << " }";
    }

    UIActionEvent::UIActionEvent(enums::EventOrigin origin, const std::string &action) :
        Event(origin), _action(action)
    {
    }

    auto UIActionEvent::getAction(void) const -> const std::string &
    {
        return this->_action;
    }
}
