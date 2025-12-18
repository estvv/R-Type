/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SpawnEntityEvent
*/

#include "events/SpawnEntityEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const SpawnEntityEvent &event) -> std::ostream &
    {
        return os << "SpawnEntityEvent { networkID: " << event.getNetworkId() << ", ref: " << event.getRef() << ", position: (" << event.getPosition() << ") }";
    }

    SpawnEntityEvent::SpawnEntityEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t ref, uint16_t x, uint16_t y) :
        Event(origin), _networkId(networkId), _ref(ref), _position(x, y)
    {
    }

    auto SpawnEntityEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto SpawnEntityEvent::getRef(void) const -> uint8_t
    {
        return this->_ref;
    }

    auto SpawnEntityEvent::getPosition(void) const -> engine::math::Point2D<uint16_t>
    {
        return this->_position;
    }
}
