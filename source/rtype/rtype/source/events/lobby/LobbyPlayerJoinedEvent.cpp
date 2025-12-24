/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyPlayerJoinedEvent
*/

#include "events/lobby/LobbyPlayerJoinedEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyPlayerJoinedEvent &event) -> std::ostream &
    {
        return os << "LobbyPlayerJoinedEvent { networkId: " << event.getNetworkId() << ", username: " << event.getUsername() << " }";
    }

    LobbyPlayerJoinedEvent::LobbyPlayerJoinedEvent(enums::EventOrigin origin, uint32_t networkId, const std::string &username) :
        Event(origin), _networkId(networkId), _username(username)
    {
    }

    auto LobbyPlayerJoinedEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto LobbyPlayerJoinedEvent::getUsername(void) const -> const std::string &
    {
        return this->_username;
    }
}
