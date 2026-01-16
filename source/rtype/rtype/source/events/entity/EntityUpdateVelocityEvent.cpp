/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityUpdateVelocityEvent
*/

#include "events/entity/EntityUpdateVelocityEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const EntityUpdateVelocityEvent &event) -> std::ostream &
    {
        return os << "EntityUpdateVelocityEvent {" << " networkId: " << event.getNetworkId() << ", velocity: { x: " << static_cast<int>(event.getVelocity().getX())
                  << ", y: " << static_cast<int>(event.getVelocity().getY()) << " }" << " }";
    }

    EntityUpdateVelocityEvent::EntityUpdateVelocityEvent(enums::EventOrigin origin, uint32_t networkId, int16_t vx, int16_t vy) :
        Event(origin), _networkId(networkId), _velocity(vx, vy)
    {
    }

    auto EntityUpdateVelocityEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto EntityUpdateVelocityEvent::getVelocity(void) const -> engine::math::Vector2D<int16_t>
    {
        return this->_velocity;
    }
}
