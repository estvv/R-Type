/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AckConnectEvent
*/

#include "events/AckConnectEvent.hpp"

namespace rtype::events
{
    AckConnectEvent::AckConnectEvent(const game::network::Endpoint &sender) :
        _sender(sender)
    {
    }

    auto AckConnectEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }
}
