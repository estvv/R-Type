/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** DevDirectConnectEvent
*/

#include "events/dev/DevDirectConnectEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const DevDirectConnectEvent &event) -> std::ostream &
    {
        return os << "DevDirectConnectEvent { mapId: " << static_cast<uint32_t>(event.getMapId()) << " }";
    }

    DevDirectConnectEvent::DevDirectConnectEvent(enums::EventOrigin origin, uint8_t mapId, const game::network::Endpoint &endpoint) :
        Event(origin), _mapId(mapId), _endpoint(endpoint)
    {
    }

    auto DevDirectConnectEvent::getMapId(void) const -> uint8_t
    {
        return this->_mapId;
    }

    auto DevDirectConnectEvent::getEndpoint(void) const -> game::network::Endpoint
    {
        return this->_endpoint;
    }
}
