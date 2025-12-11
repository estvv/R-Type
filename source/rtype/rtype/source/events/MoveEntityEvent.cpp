/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MoveEntityEvent.cpp
*/

#include "events/MoveEntityEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const MoveEntityEvent &event) -> std::ostream &
    {
        return os << "MoveEntityEvent {" << " networkId: " << event.getNetworkId() << ", position: (" << event.getPosition().getX() << ", " << event.getPosition().getY() << ") }";
        ;
    }

    MoveEntityEvent::MoveEntityEvent(EventOrigin origin, int networkId, float x, float y) :
        Event(origin), _networkId(networkId), _position({x, y})
    {
    }

    auto MoveEntityEvent::getNetworkId(void) const -> int
    {
        return this->_networkId;
    }

    auto MoveEntityEvent::getPosition(void) const -> engine::math::Point2D
    {
        return this->_position;
    }
}
