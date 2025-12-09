/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PingEvent
*/

#include "events/PingEvent.hpp"

namespace rtype::events
{
    PingEvent::PingEvent(const game::network::Endpoint &sender, int ms) :
        _sender(sender), _ms(ms)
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
