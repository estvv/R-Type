/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** NetworkPongEvent
*/

#include "events/network/NetworkPongEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const NetworkPongEvent &event) -> std::ostream &
    {
        return os << "NetworkPongEvent { sender: " << event.getSender() << ", value: " << static_cast<unsigned int>(event.getValue()) << " }";
    }

    NetworkPongEvent::NetworkPongEvent(enums::EventOrigin origin, const game::network::Endpoint &sender, uint8_t value) :
        Event(origin), _sender(sender), _value(value)
    {
    }

    auto NetworkPongEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto NetworkPongEvent::getValue(void) const -> uint8_t
    {
        return this->_value;
    }
}
