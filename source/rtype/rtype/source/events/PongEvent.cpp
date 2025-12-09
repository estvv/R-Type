/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PongEvent
*/

#include "events/PongEvent.hpp"

namespace rtype::events
{
    PongEvent::PongEvent(const game::network::Endpoint &sender, const std::string &message) :
        _sender(sender), _message(message)
    {
    }

    auto PongEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto PongEvent::getMessage(void) const -> std::string
    {
        return this->_message;
    }
}
