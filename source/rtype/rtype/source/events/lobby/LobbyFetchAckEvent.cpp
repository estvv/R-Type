/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyFetchAckEvent
*/

#include "events/lobby/LobbyFetchAckEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyFetchAckEvent &event) -> std::ostream &
    {
        return os << "LobbyFetchAckEvent { lobbyCounter: " << static_cast<int>(event.getLobbyCounter()) << " }";
    }

    LobbyFetchAckEvent::LobbyFetchAckEvent(enums::EventOrigin origin, uint8_t lobbyCounter, std::vector<LobbyInfo> lobbies) :
        Event(origin), _lobbyCounter(lobbyCounter), _lobbies(std::move(lobbies))
    {
    }

    auto LobbyFetchAckEvent::getLobbyCounter(void) const -> uint8_t
    {
        return this->_lobbyCounter;
    }

    auto LobbyFetchAckEvent::getLobbies(void) const -> const std::vector<LobbyInfo> &
    {
        return this->_lobbies;
    }
}
