/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyAvailableEvent
*/

#include "events/lobby/LobbyAvailableEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyAvailableEvent &event) -> std::ostream &
    {
        return os << "LobbyAvailableEvent { lobbyCounter: " << static_cast<int>(event.getLobbyCounter()) << " }";
    }

    LobbyAvailableEvent::LobbyAvailableEvent(enums::EventOrigin origin, uint8_t lobbyCounter, std::vector<LobbyInfo> lobbies) :
        Event(origin), _lobbyCounter(lobbyCounter), _lobbies(std::move(lobbies))
    {
    }

    auto LobbyAvailableEvent::getLobbyCounter(void) const -> uint8_t
    {
        return this->_lobbyCounter;
    }

    auto LobbyAvailableEvent::getLobbies(void) const -> const std::vector<LobbyInfo> &
    {
        return this->_lobbies;
    }
}
