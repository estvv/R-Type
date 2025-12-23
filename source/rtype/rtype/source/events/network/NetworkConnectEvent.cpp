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
        return os << "NetworkConnectEvent { sender: " << event.getSender() << ", playerUsername: " << event.getPlayerUsername() << " }";
    }

    NetworkConnectEvent::NetworkConnectEvent(enums::EventOrigin origin, const game::network::Endpoint &sender, const std::string &playerUsername) :
        Event(origin), _sender(sender), _playerUsername(playerUsername)
    {
    }

    auto NetworkConnectEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto NetworkConnectEvent::getPlayerUsername(void) const -> std::string
    {
        return this->_playerUsername;
    }
}
