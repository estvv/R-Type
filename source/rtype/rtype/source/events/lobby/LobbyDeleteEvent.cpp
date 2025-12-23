/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyDeleteEvent
*/

#include "events/lobby/LobbyDeleteEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyDeleteEvent &event) -> std::ostream &
    {
        return os << "LobbyDeleteEvent { networkId: " << static_cast<int>(event.getNetworkId()) << " }";
    }

    LobbyDeleteEvent::LobbyDeleteEvent(enums::EventOrigin origin, uint32_t networkId) :
        Event(origin), _networkId(networkId)
    {
    }

    auto LobbyDeleteEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }
}
