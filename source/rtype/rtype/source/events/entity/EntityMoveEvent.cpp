/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityMoveEvent.cpp
*/

#include "events/entity/EntityMoveEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const EntityMoveEvent &event) -> std::ostream &
    {
        return os << "EntityMoveEvent {" << " networkId: " << event.getNetworkId() << ", velocity: (" << static_cast<int>(event.getVelocity().getX()) << ", "
                  << static_cast<int>(event.getVelocity().getY()) << ") }";
    }

    EntityMoveEvent::EntityMoveEvent(enums::EventOrigin origin, uint32_t networkId, uint16_t x, uint16_t y, int8_t vx, int8_t vy) :
        Event(origin), _networkId(networkId), _position(x, y), _velocity(vx, vy)
    {
    }

    EntityMoveEvent::EntityMoveEvent(enums::EventOrigin origin, uint32_t networkId, engine::math::Point2D<uint16_t> position, engine::math::Vector2D<int8_t> velocity) :
        Event(origin), _networkId(networkId), _position(position), _velocity(velocity)
    {
    }

    auto EntityMoveEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto EntityMoveEvent::getPosition(void) const -> engine::math::Point2D<uint16_t>
    {
        return this->_position;
    }

    auto EntityMoveEvent::getVelocity(void) const -> engine::math::Vector2D<int8_t>
    {
        return this->_velocity;
    }
}
