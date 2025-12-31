/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkConnectEvent
*/

#include "events/network/NetworkConnectEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const NetworkConnectEvent &event) -> std::ostream &
    {
        return os << "NetworkConnectEvent { username: " << event.getUsername() << " }";
    }

    NetworkConnectEvent::NetworkConnectEvent(enums::EventOrigin origin, const std::string &username) :
        Event(origin), _username(std::move(username))
    {
    }

    auto NetworkConnectEvent::getUsername(void) const -> std::string
    {
        return this->_username;
    }
}
