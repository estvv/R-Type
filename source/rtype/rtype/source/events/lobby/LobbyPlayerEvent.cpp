/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyPlayerEvent
*/

#include "events/lobby/LobbyPlayerEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyPlayerEvent &event) -> std::ostream &
    {
        return os << "LobbyPlayerEvent { networkId: " << event.getNetworkId() << ", status: " << event.getStatus() << ", username: " << event.getUsername() << " }";
    }

    LobbyPlayerEvent::LobbyPlayerEvent(enums::EventOrigin origin, uint32_t networkId, enums::LobbyPlayerStatus status, const std::string &username) :
        Event(origin), _networkId(networkId), _status(status), _username(username)
    {
    }

    auto LobbyPlayerEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto LobbyPlayerEvent::getStatus(void) const -> enums::LobbyPlayerStatus
    {
        return this->_status;
    }

    auto LobbyPlayerEvent::getUsername(void) const -> const std::string &
    {
        return this->_username;
    }
}
