/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** InputEvent
*/

#include "events/InputEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const InputEvent &event) -> std::ostream &
    {
        return os << "InputEvent { " << "NetworkID: " << event.getNetworkId() << ", " << "Action: " << event.getAction() << " }";
    }

    InputEvent::InputEvent(EventOrigin origin, int networkId, rtype::enums::GameAction action) :
        Event(origin), _networkId(networkId), _action(action)
    {
    }

    auto InputEvent::getNetworkId(void) const -> int
    {
        return this->_networkId;
    }

    auto InputEvent::getAction(void) const -> rtype::enums::GameAction
    {
        return this->_action;
    }
}
