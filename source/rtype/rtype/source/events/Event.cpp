/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Event
*/

#include "events/Event.hpp"

namespace rtype::events
{
    Event::Event(enums::EventOrigin origin, const game::network::Endpoint &issuer) :
        _origin(origin), _issuer(issuer)
    {
    }

    auto Event::getOrigin(void) const -> enums::EventOrigin
    {
        return this->_origin;
    }

    auto Event::getIssuer(void) const -> const game::network::Endpoint &
    {
        return this->_issuer;
    }
}
