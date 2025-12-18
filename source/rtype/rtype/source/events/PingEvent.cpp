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
        return os << "PingEvent { sender: " << event.getSender() << ", value: " << event.getValue() << " }";
    }

    PingEvent::PingEvent(enums::EventOrigin origin, const game::network::Endpoint &sender, uint8_t value) :
        Event(origin), _sender(sender), _value(value)
    {
    }

    auto PingEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto PingEvent::getValue(void) const -> uint8_t
    {
        return this->_value;
    }
}
