/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyJoinEvent
*/

#include "events/lobby/LobbyJoinEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyJoinEvent &event) -> std::ostream &
    {
        return os << "LobbyJoinEvent { networkId: " << event.getNetworkId() << ", lobbyId: " << static_cast<int>(event.getLobbyId()) << ", lobbyPassword: " << event.getLobbyPassword() << " }";
    }

    LobbyJoinEvent::LobbyJoinEvent(enums::EventOrigin origin, uint32_t networkId, uint32_t lobbyId, const std::string &lobbyPassword) :
        Event(origin), _networkId(networkId), _lobbyId(lobbyId), _lobbyPassword(lobbyPassword)
    {
    }

    auto LobbyJoinEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto LobbyJoinEvent::getLobbyId(void) const -> uint8_t
    {
        return this->_lobbyId;
    }

    auto LobbyJoinEvent::getLobbyPassword(void) const -> const std::string &
    {
        return this->_lobbyPassword;
    }
}
