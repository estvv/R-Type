/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PongEvent
*/

#include "events/PongEvent.hpp"

namespace rtype::events
{
    PongEvent::PongEvent(const game::network::Endpoint &sender, int ms) :
        _sender(sender), _ms(ms)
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
