/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyDataEvent
*/

#include "events/lobby/LobbyDataEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyDataEvent &event) -> std::ostream &
    {
        return os << "LobbyDataEvent { " << "lobbyId: " << static_cast<int>(event.getLobbyId()) << ", " << "lobbyName: " << event.getLobbyName() << ", "
                  << "isPrivate: " << (event.isPrivate() ? "true" : "false") << ", " << "ownerNetworkId: " << event.getOwnerNetworkId() << ", "
                  << "currentPlayers: " << static_cast<int>(event.getCurrentPlayers()) << " }";
        ;
    }

    LobbyDataEvent::LobbyDataEvent(enums::EventOrigin origin, uint32_t lobbyId, std::string lobbyName, bool isPrivate, uint32_t ownerNetworkId, uint8_t currentPlayers) :
        Event(origin), _lobbyId(lobbyId), _lobbyName(std::move(lobbyName)), _isPrivate(isPrivate), _ownerNetworkId(ownerNetworkId), _currentPlayers(currentPlayers)
    {
    }

    auto LobbyDataEvent::getLobbyId(void) const -> uint8_t
    {
        return this->_lobbyId;
    }

    auto LobbyDataEvent::getLobbyName(void) const -> std::string
    {
        return this->_lobbyName;
    }

    auto LobbyDataEvent::isPrivate(void) const -> bool
    {
        return this->_isPrivate;
    }

    auto LobbyDataEvent::getOwnerNetworkId(void) const -> uint32_t
    {
        return this->_ownerNetworkId;
    }

    auto LobbyDataEvent::getCurrentPlayers(void) const -> uint8_t
    {
        return this->_currentPlayers;
    }
}
