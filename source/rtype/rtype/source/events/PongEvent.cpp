/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PongEvent
*/

#include "events/PongEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const PongEvent &event) -> std::ostream &
    {
        return os << "PongEvent { sender: " << event.getSender() << ", ms: " << event.getMS() << " }";
    }

    PongEvent::PongEvent(EventOrigin origin, const game::network::Endpoint &sender, int ms) :
        Event(origin), _sender(sender), _ms(ms)
    {
    }

    auto PongEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto PongEvent::getMS(void) const -> int
    {
        return this->_ms;
    }
}
