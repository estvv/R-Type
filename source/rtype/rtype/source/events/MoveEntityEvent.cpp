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
        return os << "MoveEntityEvent {" << " networkId: " << event.getNetworkId() << ", velocity: (" << event.getVelocity().getX() << ", " << event.getVelocity().getY() << ") }";
    }

    MoveEntityEvent::MoveEntityEvent(enums::EventOrigin origin, uint32_t networkId, uint16_t x, uint16_t y, int8_t vx, int8_t vy) :
        Event(origin), _networkId(networkId), _position(x, y), _velocity(vx, vy)
    {
    }

    MoveEntityEvent::MoveEntityEvent(enums::EventOrigin origin, uint32_t networkId, engine::math::Point2D<uint16_t> position, engine::math::Vector2D<int8_t> velocity) :
        Event(origin), _networkId(networkId), _position(position), _velocity(velocity)
    {
    }

    auto MoveEntityEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto MoveEntityEvent::getPosition(void) const -> engine::math::Point2D<uint16_t>
    {
        return this->_position;
    }

    auto MoveEntityEvent::getVelocity(void) const -> engine::math::Vector2D<int8_t>
    {
        return this->_velocity;
    }
}
