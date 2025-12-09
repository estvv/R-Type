/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConnectEvent
*/

#include "events/ConnectEvent.hpp"

namespace rtype::events
{
    ConnectEvent::ConnectEvent(const game::network::Endpoint &sender, std::string playerUsername) :
        _sender(sender), _playerUsername(std::move(playerUsername))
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
