/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyPlayerLeft
*/

#include "events/lobby/LobbyPlayerLeftEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyPlayerLeftEvent &event) -> std::ostream &
    {
        return os << "LobbyPlayerLeftEvent { networkId: " << event.getNetworkId() << " }";
    }

    LobbyPlayerLeftEvent::LobbyPlayerLeftEvent(enums::EventOrigin origin, uint32_t networkId) :
        Event(origin), _networkId(networkId)
    {
    }

    auto LobbyPlayerLeftEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }
}
