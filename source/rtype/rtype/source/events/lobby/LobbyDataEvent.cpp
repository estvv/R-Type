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
        return os << "LobbyDataEvent { target: " << event.getTargetNetworkId() << ", lobbyId: " << event.getLobbyId() << ", name: " << event.getName() << " }";
    }

    LobbyDataEvent::LobbyDataEvent(enums::EventOrigin origin, uint32_t targetNetworkId, uint32_t lobbyId, uint32_t ownerId, const std::string &name, bool isPrivate, uint8_t currentPlayers) :
        Event(origin), _targetNetworkId(targetNetworkId), _lobbyId(lobbyId), _ownerId(ownerId), _name(name), _isPrivate(isPrivate), _currentPlayers(currentPlayers)
    {
    }

    auto LobbyDataEvent::getTargetNetworkId(void) const -> uint32_t
    {
        return _targetNetworkId;
    }

    auto LobbyDataEvent::getLobbyId(void) const -> uint32_t
    {
        return _lobbyId;
    }

    auto LobbyDataEvent::getOwnerId(void) const -> uint32_t
    {
        return _ownerId;
    }

    auto LobbyDataEvent::getName(void) const -> const std::string &
    {
        return _name;
    }

    auto LobbyDataEvent::isPrivate(void) const -> bool
    {
        return _isPrivate;
    }

    auto LobbyDataEvent::getCurrentPlayers(void) const -> uint8_t
    {
        return _currentPlayers;
    }
}
