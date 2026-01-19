/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** NetworkPingEvent
*/

#include "events/network/NetworkPingEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const NetworkPingEvent &event) -> std::ostream &
    {
        return os << "NetworkPingEvent { sender: " << event.getSender() << ", value: " << static_cast<unsigned int>(event.getValue()) << " }";
    }

    NetworkPingEvent::NetworkPingEvent(enums::EventOrigin origin, const game::network::Endpoint &sender, uint8_t value) :
        Event(origin), _sender(sender), _value(value)
    {
    }

    auto NetworkPingEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto NetworkPingEvent::getValue(void) const -> uint8_t
    {
        return this->_value;
    }
}
