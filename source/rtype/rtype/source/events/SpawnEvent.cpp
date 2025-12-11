/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SpawnEvent
*/

#include "events/SpawnEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const SpawnEvent &event) -> std::ostream &
    {
        return os << "SpawnEvent { networkID: " << event.getNetworkId() << ", id: " << event.getID() << ", position: (" << event.getPosition() << ") }";
        ;
    }

    SpawnEvent::SpawnEvent(EventOrigin origin, int networkId, int id, float x, float y) :
        Event(origin), _networkId(networkId), _id(id), _position(static_cast<double>(x), static_cast<double>(y))
    {
    }

    auto SpawnEvent::getNetworkId(void) const -> int
    {
        return this->_networkId;
    }

    auto SpawnEvent::getID(void) const -> int
    {
        return this->_id;
    }

    auto SpawnEvent::getPosition(void) const -> engine::math::Point2D
    {
        return this->_position;
    }

    auto SpawnEvent::setPosition(const engine::math::Point2D &position) -> void
    {
        this->_position = position;
    }

    auto SpawnEvent::setId(int id) -> void
    {
        this->_id = id;
    }

    auto SpawnEvent::setNetworkId(int networkId) -> void
    {
        this->_networkId = networkId;
    }
}
