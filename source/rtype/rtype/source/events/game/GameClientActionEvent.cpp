/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameClientActionEvent
*/

#include "events/game/GameClientActionEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const GameClientActionEvent &event) -> std::ostream &
    {
        return os << "GameClientActionEvent { " << "NetworkID: " << event.getNetworkId() << ", " << "Action: " << event.getAction() << " }";
    }

    GameClientActionEvent::GameClientActionEvent(enums::EventOrigin origin, uint32_t networkId, rtype::enums::GameAction action) :
        Event(origin), _networkId(networkId), _action(action)
    {
    }

    auto GameClientActionEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto GameClientActionEvent::getAction(void) const -> rtype::enums::GameAction
    {
        return this->_action;
    }
}
