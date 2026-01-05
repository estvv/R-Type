/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntitySpawnEvent
*/

#include "events/entity/EntitySpawnEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const EntitySpawnEvent &event) -> std::ostream &
    {
        return os << "EntitySpawnEvent { networkID: " << event.getNetworkId() << ", ref: " << static_cast<unsigned int>(event.getRef()) << ", position: (" << event.getPosition() << ") }";
    }

    EntitySpawnEvent::EntitySpawnEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t ref, uint16_t x, uint16_t y, int8_t vx, int8_t vy) :
        Event(origin), _networkId(networkId), _ref(ref), _position(x, y), _velocity(vx, vy)
    {
    }

    auto EntitySpawnEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto EntitySpawnEvent::getRef(void) const -> uint8_t
    {
        return this->_ref;
    }

    auto EntitySpawnEvent::getPosition(void) const -> engine::math::Point2D<uint16_t>
    {
        return this->_position;
    }

    auto EntitySpawnEvent::getVelocity(void) const -> engine::math::Point2D<int8_t>
    {
        return this->_velocity;
    }
}
