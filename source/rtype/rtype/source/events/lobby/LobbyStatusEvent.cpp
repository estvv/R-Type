/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyStatusEvent
*/

#include "events/lobby/LobbyStatusEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyStatusEvent &event) -> std::ostream &
    {
        return os << "LobbyStatusEvent { " << "lobbyId: " << static_cast<int>(event.getLobbyId()) << ", " << "lobbyName: " << event.getLobbyName() << ", "
                  << "isPrivate: " << (event.isPrivate() ? "true" : "false") << ", " << "ownerNetworkId: " << event.getOwnerNetworkId() << ", "
                  << "currentPlayers: " << static_cast<int>(event.getCurrentPlayers()) << " }";
        ;
    }

    LobbyStatusEvent::LobbyStatusEvent(enums::EventOrigin origin, uint32_t lobbyId, std::string lobbyName, bool isPrivate, uint32_t ownerNetworkId, uint8_t currentPlayers) :
        Event(origin), _lobbyId(lobbyId), _lobbyName(std::move(lobbyName)), _isPrivate(isPrivate), _ownerNetworkId(ownerNetworkId), _currentPlayers(currentPlayers)
    {
    }

    auto LobbyStatusEvent::getLobbyId(void) const -> uint8_t
    {
        return this->_lobbyId;
    }

    auto LobbyStatusEvent::getLobbyName(void) const -> std::string
    {
        return this->_lobbyName;
    }

    auto LobbyStatusEvent::isPrivate(void) const -> bool
    {
        return this->_isPrivate;
    }

    auto LobbyStatusEvent::getOwnerNetworkId(void) const -> uint32_t
    {
        return this->_ownerNetworkId;
    }

    auto LobbyStatusEvent::getCurrentPlayers(void) const -> uint8_t
    {
        return this->_currentPlayers;
    }
}
