/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientActionEvent
*/

#include "events/ClientActionEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const ClientActionEvent &event) -> std::ostream &
    {
        return os << "ClientActionEvent { " << "NetworkID: " << event.getNetworkId() << ", " << "Action: " << event.getAction() << " }";
    }

    ClientActionEvent::ClientActionEvent(enums::EventOrigin origin, uint32_t networkId, rtype::enums::GameAction action) :
        Event(origin), _networkId(networkId), _action(action)
    {
    }

    auto ClientActionEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto ClientActionEvent::getAction(void) const -> rtype::enums::GameAction
    {
        return this->_action;
    }
}
