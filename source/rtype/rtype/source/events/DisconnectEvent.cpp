/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** DisconnectEvent
*/

#include "events/DisconnectEvent.hpp"

namespace rtype::events
{
    DisconnectEvent::DisconnectEvent(const game::network::Endpoint &sender) :
        _sender(sender)
    {
    }

    auto DisconnectEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }
}
