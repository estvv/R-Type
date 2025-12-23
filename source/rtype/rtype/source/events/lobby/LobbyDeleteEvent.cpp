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
        return os << "LobbyDeleteEvent { networkId: " << static_cast<int>(event.getNetworkId()) << ", lobbyId: " << static_cast<int>(event.getLobbyId()) << " }";
    }

    LobbyDeleteEvent::LobbyDeleteEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t lobbyId) :
        Event(origin), _networkId(networkId), _lobbyId(lobbyId)
    {
    }

    auto LobbyDeleteEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto LobbyDeleteEvent::getLobbyId(void) const -> uint8_t
    {
        return this->_lobbyId;
    }
}
