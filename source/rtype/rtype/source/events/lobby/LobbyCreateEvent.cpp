/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyCreateEvent
*/

#include "events/lobby/LobbyCreateEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyCreateEvent &event) -> std::ostream &
    {
        return os << "LobbyCreateEvent { networkId: " << event.getNetworkId() << ", maxPlayers: " << static_cast<int>(event.getMaxPlayers()) << ", lobbyName: " << event.getLobbyName()
                  << ", lobbyPassword: " << event.getLobbyPassword() << " }";
    }

    LobbyCreateEvent::LobbyCreateEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t maxPlayers, const std::string &lobbyName, const std::string &lobbyPassword) :
        Event(origin), _networkId(networkId), _maxPlayers(maxPlayers), _lobbyName(lobbyName), _lobbyPassword(lobbyPassword)
    {
    }

    auto LobbyCreateEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto LobbyCreateEvent::getMaxPlayers(void) const -> uint8_t
    {
        return this->_maxPlayers;
    }

    auto LobbyCreateEvent::getLobbyName(void) const -> const std::string &
    {
        return this->_lobbyName;
    }

    auto LobbyCreateEvent::getLobbyPassword(void) const -> const std::string &
    {
        return this->_lobbyPassword;
    }
}
