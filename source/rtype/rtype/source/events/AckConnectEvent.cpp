/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AckConnectEvent
*/

#include "events/AckConnectEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const AckConnectEvent &event) -> std::ostream &
    {
        return os << "AckConnectEvent { sender: " << event.getSender() << " }";
    }

    AckConnectEvent::AckConnectEvent(EventOrigin origin, const game::network::Endpoint &sender) :
        Event(origin), _sender(sender)
    {
    }

    auto AckConnectEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }
}
