/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PingEvent
*/

#include "events/PingEvent.hpp"

namespace rtype::events
{
    PingEvent::PingEvent(const game::network::Endpoint &sender, const std::string &message) :
        _sender(sender), _message(message)
    {
    }

    auto PingEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto PingEvent::getMessage(void) const -> std::string
    {
        return this->_message;
    }
}
