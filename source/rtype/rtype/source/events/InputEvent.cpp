/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** InputEvent
*/

#include "events/InputEvent.hpp"

namespace rtype::events
{
    InputEvent::InputEvent(EventOrigin origin, int networkId, rtype::enums::GameAction action) :
        Event(origin), _networkId(networkId), _action(action)
    {
    }

    auto InputEvent::getNetworkID(void) const -> int
    {
        return this->_networkId;
    }

    auto InputEvent::getAction(void) const -> rtype::enums::GameAction
    {
        return this->_action;
    }
}
