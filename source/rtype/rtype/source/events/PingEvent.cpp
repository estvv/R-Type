/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PingEvent
*/

#include "events/PingEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const PingEvent &event) -> std::ostream &
    {
        return os << "PingEvent { sender: " << event.getSender() << ", ms: " << event.getMS() << " }";
    }

    PingEvent::PingEvent(EventOrigin origin, const game::network::Endpoint &sender, int ms) :
        Event(origin), _sender(sender), _ms(ms)
    {
    }

    auto PingEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto PingEvent::getMS(void) const -> int
    {
        return this->_ms;
    }
}
