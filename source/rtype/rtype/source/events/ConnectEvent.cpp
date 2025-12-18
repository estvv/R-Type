/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConnectEvent
*/

#include "events/ConnectEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const ConnectEvent &event) -> std::ostream &
    {
        return os << "ConnectEvent { sender: " << event.getSender() << ", playerUsername: " << event.getPlayerUsername() << " }";
    }

    ConnectEvent::ConnectEvent(enums::EventOrigin origin, const game::network::Endpoint &sender, const std::string &playerUsername) :
        Event(origin), _sender(sender), _playerUsername(playerUsername)
    {
    }

    auto ConnectEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto ConnectEvent::getPlayerUsername(void) const -> std::string
    {
        return this->_playerUsername;
    }
}
