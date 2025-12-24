/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyFetchEvent
*/

#include "events/lobby/LobbyFetchEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyFetchEvent &event) -> std::ostream &
    {
        return os << "LobbyFetchEvent { networkId: " << static_cast<int>(event.getNetworkId()) << " }";
    }

    LobbyFetchEvent::LobbyFetchEvent(enums::EventOrigin origin, uint32_t networkId) :
        Event(origin), _networkId(networkId)
    {
    }

    auto LobbyFetchEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }
}
