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
        return os << "PongEvent { sender: " << event.getSender() << ", value: " << event.getValue() << " }";
    }

    PongEvent::PongEvent(enums::EventOrigin origin, const game::network::Endpoint &sender, uint8_t value) :
        Event(origin), _sender(sender), _value(value)
    {
    }

    auto PongEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto PongEvent::getValue(void) const -> uint8_t
    {
        return this->_value;
    }
}
